//! exam-trainer — app web d'entraînement à l'Exam Rank 02 (42)
//!
//! Sert les sujets de data/exam_rank02, compile et teste le code C soumis
//! par l'utilisateur (flags de l'examen : -Wall -Wextra -Werror).

use axum::{
    extract::{Path, State},
    http::StatusCode,
    response::Json,
    routing::{get, post},
    Router,
};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{
    collections::{HashMap, HashSet},
    path::{Path as FsPath, PathBuf},
    process::Stdio,
    sync::{Arc, Mutex},
    time::Duration,
};
use tower_http::services::ServeDir;

const COMPILE_TIMEOUT: Duration = Duration::from_secs(20);
const RUN_TIMEOUT: Duration = Duration::from_secs(3);
const MAX_CAPTURE: usize = 128 * 1024;

// ---------------------------------------------------------------------------
// État

#[derive(Clone, Copy, PartialEq, Eq, Serialize)]
#[serde(rename_all = "lowercase")]
enum Kind {
    Prog, // programme complet (argc/argv) validé par les exemples du sujet
    Func, // fonction validée par main_test.c
}

struct Exercise {
    level: String,
    name: String,
    kind: Kind,
    dir: PathBuf,
    headers: Vec<String>,
    starter: String,
}

struct AppState {
    data_dir: PathBuf,
    // (level, name) -> exercice
    exercises: HashMap<(String, String), Exercise>,
    tests: TestData,
    /// sha256 hex du mot de passe (env EXAM_PASS_HASH). None = pas d'auth (dev).
    pass_hash: Option<String>,
    /// tokens de session en mémoire (vidés au redémarrage du service)
    sessions: Mutex<HashSet<String>>,
}

#[derive(Clone, Deserialize)]
struct TestCase {
    args: Vec<String>,
    expected: String,
}

/// Corpus de validation : cas d'usage des programmes (extraits des sujets)
/// et sorties de référence des harness des fonctions (golden masters).
#[derive(Default, Deserialize)]
struct TestData {
    prog: HashMap<String, HashMap<String, Vec<TestCase>>>,
    func: HashMap<String, HashMap<String, String>>,
}

// ---------------------------------------------------------------------------
// Authentification (mot de passe unique, sessions en mémoire)

const LOGIN_HTML: &str = include_str!("../static/login.html");
const SESSION_COOKIE: &str = "et_session";

#[derive(Deserialize)]
struct LoginRequest {
    password: String,
}

fn sha256_hex(s: &str) -> String {
    let mut h = Sha256::new();
    h.update(s.as_bytes());
    h.finalize().iter().map(|b| format!("{b:02x}")).collect()
}

/// Comparaison en temps constant (évite les attaques par timing).
fn const_eq(a: &str, b: &str) -> bool {
    let (a, b) = (a.as_bytes(), b.as_bytes());
    if a.len() != b.len() {
        return false;
    }
    a.iter().zip(b).fold(0u8, |acc, (x, y)| acc | (x ^ y)) == 0
}

fn random_token() -> String {
    let mut buf = [0u8; 32];
    if std::fs::File::open("/dev/urandom")
        .and_then(|mut f| std::io::Read::read_exact(&mut f, &mut buf))
        .is_err()
    {
        // improbable ; repli sur l'horodatage
        return format!("{:x}", rand_suffix());
    }
    buf.iter().map(|b| format!("{b:02x}")).collect()
}

async fn login(
    State(st): State<Arc<AppState>>,
    Json(req): Json<LoginRequest>,
) -> Result<impl axum::response::IntoResponse, StatusCode> {
    let Some(expected) = &st.pass_hash else {
        return Ok(axum::response::Response::builder()
            .status(StatusCode::OK)
            .body(axum::body::Body::from("{\"ok\":true}"))
            .unwrap());
    };
    if !const_eq(&sha256_hex(&req.password), expected) {
        // petite pause anti force-brute (Tor rend déjà le bruteforce pénible)
        tokio::time::sleep(Duration::from_millis(800)).await;
        return Err(StatusCode::UNAUTHORIZED);
    }
    let token = random_token();
    st.sessions.lock().unwrap().insert(token.clone());
    let cookie = format!(
        "{SESSION_COOKIE}={token}; HttpOnly; SameSite=Strict; Path=/"
    );
    Ok(axum::response::Response::builder()
        .status(StatusCode::OK)
        .header(axum::http::header::SET_COOKIE, cookie)
        .body(axum::body::Body::from("{\"ok\":true}"))
        .unwrap())
}

fn has_valid_session(st: &AppState, headers: &axum::http::HeaderMap) -> bool {
    let Some(cookie) = headers.get(axum::http::header::COOKIE) else {
        return false;
    };
    let Ok(cookie) = cookie.to_str() else {
        return false;
    };
    cookie.split(';').any(|part| {
        let mut kv = part.trim().splitn(2, '=');
        if kv.next() == Some(SESSION_COOKIE) {
            if let Some(tok) = kv.next() {
                return st.sessions.lock().unwrap().contains(tok);
            }
        }
        false
    })
}

use axum::{middleware::Next, response::Response};

/// Gate : tout le site et l'API exigent une session si EXAM_PASS_HASH est posé.
async fn auth_gate(
    State(st): State<Arc<AppState>>,
    req: axum::extract::Request,
    next: Next,
) -> Response {
    if st.pass_hash.is_none()
        || req.uri().path() == "/api/login"
        || has_valid_session(&st, req.headers())
    {
        return next.run(req).await;
    }
    if req.uri().path().starts_with("/api/") {
        return StatusCode::UNAUTHORIZED.into_response();
    }
    axum::response::Html(LOGIN_HTML).into_response()
}

use axum::response::IntoResponse as _;

// ---------------------------------------------------------------------------
// Handlers

#[derive(Serialize)]
struct ExerciseSummary {
    name: String,
    kind: Kind,
}

#[derive(Serialize)]
struct LevelSummary {
    level: String,
    exercises: Vec<ExerciseSummary>,
}

async fn list_exercises(State(st): State<Arc<AppState>>) -> Json<Vec<LevelSummary>> {
    let mut levels: Vec<LevelSummary> = ["level_1", "level_2", "level_3", "level_4"]
        .iter()
        .map(|l| LevelSummary {
            level: l.to_string(),
            exercises: Vec::new(),
        })
        .collect();
    for lvl in &mut levels {
        let mut exs: Vec<_> = st
            .exercises
            .values()
            .filter(|e| e.level == lvl.level)
            .map(|e| ExerciseSummary {
                name: e.name.clone(),
                kind: e.kind,
            })
            .collect();
        exs.sort_by(|a, b| a.name.cmp(&b.name));
        lvl.exercises = exs;
    }
    Json(levels)
}

#[derive(Serialize)]
struct ExerciseDetail {
    name: String,
    level: String,
    kind: Kind,
    subject: String,
    starter: String,
    main_test: Option<String>, // harness de test (fonctions uniquement)
    headers: Vec<String>,
    n_tests: usize, // nombre de cas extraits du sujet (programmes)
}

async fn get_exercise(
    State(st): State<Arc<AppState>>,
    Path((level, name)): Path<(String, String)>,
) -> Result<Json<ExerciseDetail>, StatusCode> {
    let key = (level.clone(), name.clone());
    let ex = st.exercises.get(&key).ok_or(StatusCode::NOT_FOUND)?;
    let subject = std::fs::read_to_string(ex.dir.join("subject.txt"))
        .map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?;
    let main_test = if ex.kind == Kind::Func {
        std::fs::read(ex.dir.join("main_test.c"))
            .ok()
            .and_then(|b| String::from_utf8(b).ok())
    } else {
        None
    };
    let n_tests = st
        .tests
        .prog
        .get(&level)
        .and_then(|m| m.get(&name))
        .map_or(0, |c| c.len());
    Ok(Json(ExerciseDetail {
        name,
        level,
        kind: ex.kind,
        subject,
        starter: ex.starter.clone(),
        main_test,
        headers: ex.headers.clone(),
        n_tests,
    }))
}

/// Révélation explicite de la solution de référence (bouton "Voir la solution").
async fn get_solution(
    State(st): State<Arc<AppState>>,
    Path((level, name)): Path<(String, String)>,
) -> Result<Json<serde_json::Value>, StatusCode> {
    let key = (level, name.clone());
    let ex = st.exercises.get(&key).ok_or(StatusCode::NOT_FOUND)?;
    let solution = std::fs::read_to_string(ex.dir.join(format!("{name}.c")))
        .map_err(|_| StatusCode::NOT_FOUND)?;
    Ok(Json(serde_json::json!({ "solution": solution })))
}

// ---------------------------------------------------------------------------
// Vérification du code soumis

#[derive(Deserialize)]
struct CheckRequest {
    level: String,
    name: String,
    code: String,
}

#[derive(Serialize)]
struct CaseResult {
    args: Vec<String>,
    expected: String,
    got: String,
    ok: bool,
}

#[derive(Serialize)]
#[serde(tag = "status", rename_all = "snake_case")]
enum CheckResponse {
    CompileError { stderr: String },
    Done { ok: bool, cases: Vec<CaseResult>, func_output: Option<String> },
}


#[axum::debug_handler]
async fn check(
    State(st): State<Arc<AppState>>,
    Json(req): Json<CheckRequest>,
) -> Result<Json<CheckResponse>, StatusCode> {
    let key = (req.level.clone(), req.name.clone());
    let ex = st.exercises.get(&key).ok_or(StatusCode::NOT_FOUND)?;

    let tmp = std::env::temp_dir().join(format!(
        "et-{}-{}",
        std::process::id(),
        rand_suffix()
    ));
    let _guard = TmpDir(tmp.clone());
    std::fs::create_dir_all(&tmp).map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?;

    let src = tmp.join(format!("{}.c", ex.name));
    std::fs::write(&src, &req.code).map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?;

    match ex.kind {
        Kind::Prog => check_prog(&st, ex, &tmp).await.map(Json),
        Kind::Func => check_func(&st, ex, &tmp).await.map(Json),
    }
}

async fn compile_c(ex: &Exercise, tmp: &FsPath, extra: &[&FsPath], out: &FsPath) -> Result<String, String> {
    let mut cmd = std::process::Command::new("cc");
    cmd.arg("-Wall")
        .arg("-Wextra")
        .arg("-Werror")
        .arg(format!("-I{}", ex.dir.display()))
        .arg(tmp.join(format!("{}.c", ex.name)))
        .args(extra.iter().map(|p| p.as_os_str()))
        .arg("-o")
        .arg(out)
        .stdout(Stdio::null())
        .stderr(Stdio::piped());
    set_compile_limits(&mut cmd);
    run_capped(cmd, COMPILE_TIMEOUT, None, &[])
        .await
        .map_err(|e| format!("Échec lancement cc : {e}"))
        .and_then(|(code, _stdout, stderr)| {
            if code == Some(0) {
                Ok(stderr)
            } else {
                Err(stderr)
            }
        })
}

async fn check_prog(
    st: &AppState,
    ex: &Exercise,
    tmp: &FsPath,
) -> Result<CheckResponse, StatusCode> {
    let bin = tmp.join("prog");
    if let Err(stderr) = compile_c(ex, tmp, &[], &bin).await {
        return Ok(CheckResponse::CompileError { stderr });
    }
    let cases = st
        .tests
        .prog
        .get(&ex.level)
        .and_then(|m| m.get(&ex.name))
        .cloned()
        .unwrap_or_default();
    let mut results = Vec::new();
    for c in &cases {
        let mut cmd = std::process::Command::new(&bin);
        cmd.args(&c.args)
            .stdout(Stdio::piped())
            .stderr(Stdio::null())
            .env_clear()
            .current_dir(tmp);
        set_limits(&mut cmd);
        let got = match run_capped(cmd, RUN_TIMEOUT, Some(MAX_CAPTURE), &[]).await {
            Ok((_, stdout, _)) => stdout,
            Err(_) => "<timeout ou crash>".to_string(),
        };
        results.push(CaseResult {
            args: c.args.clone(),
            expected: c.expected.clone(),
            ok: got == c.expected,
            got,
        });
    }
    let ok = !results.is_empty() && results.iter().all(|r| r.ok);
    Ok(CheckResponse::Done {
        ok,
        cases: results,
        func_output: None,
    })
}

async fn check_func(
    st: &AppState,
    ex: &Exercise,
    tmp: &FsPath,
) -> Result<CheckResponse, StatusCode> {
    let harness = ex.dir.join("main_test.c");
    let bin = tmp.join("tester");
    if let Err(stderr) = compile_c(ex, tmp, &[&harness], &bin).await {
        return Ok(CheckResponse::CompileError { stderr });
    }
    let mut cmd = std::process::Command::new(&bin);
    cmd.stdout(Stdio::piped())
        .stderr(Stdio::null())
        .env_clear()
        .current_dir(tmp);
    set_limits(&mut cmd);
    let got = run_capped(cmd, RUN_TIMEOUT, Some(MAX_CAPTURE), &[])
        .await
        .map(|(_, s, _)| s)
        .unwrap_or_else(|_| "<timeout ou crash>".to_string());
    // Comparaison à la sortie de référence (golden master du harness).
    match st
        .tests
        .func
        .get(&ex.level)
        .and_then(|m| m.get(&ex.name))
    {
        Some(expected) => {
            let ok = got == *expected;
            Ok(CheckResponse::Done {
                ok,
                cases: vec![CaseResult {
                    args: vec!["— sortie du harness —".into()],
                    expected: if ok { String::new() } else { expected.clone() },
                    got: if ok { String::new() } else { got },
                    ok,
                }],
                func_output: None,
            })
        }
        None => Ok(CheckResponse::Done {
            ok: false,
            cases: Vec::new(),
            func_output: Some(got),
        }),
    }
}

// ---------------------------------------------------------------------------
// Utilitaires process

/// Limites souples pour la compilation (cc fork cc1/as/ld : pas de NPROC,
/// AS généreux). Protection contre les pathologies : CPU 20s, AS 2 Gio.
fn set_compile_limits(cmd: &mut std::process::Command) {
    set_rlimits(cmd, &[
        (libc::RLIMIT_CPU, 25),
        (libc::RLIMIT_AS, 2 * 1024 * 1024 * 1024),
        (libc::RLIMIT_FSIZE, 8 * 1024 * 1024),
    ]);
}

/// Limites anti-abus pour le code compilé/exécuté : CPU, mémoire, taille
/// fichier, pas de fork bomb.
fn set_limits(cmd: &mut std::process::Command) {
    // CPU 5s, AS 512 MiB, FSIZE 1 MiB, NOFILE 64, NPROC 32
    set_rlimits(cmd, &[
        (libc::RLIMIT_CPU, 5),
        (libc::RLIMIT_AS, 512 * 1024 * 1024),
        (libc::RLIMIT_FSIZE, 1024 * 1024),
        (libc::RLIMIT_NOFILE, 64),
        (libc::RLIMIT_NPROC, 32),
    ]);
}

/// Pose les rlimits dans l'enfant via pre_exec.
fn set_rlimits(cmd: &mut std::process::Command, limits: &'static [(libc::c_uint, libc::rlim_t)]) {
    use std::os::unix::process::CommandExt;
    unsafe {
        cmd.pre_exec(move || {
            for &(res, val) in limits {
                let rl = libc::rlimit {
                    rlim_cur: val,
                    rlim_max: val,
                };
                libc::setrlimit(res as _, &rl);
            }
            Ok(())
        });
    }
}

/// Exécute avec timeout et capture bornée de stdout/stderr.
/// Le process tourne dans un thread bloquant du pool tokio ; en cas de
/// timeout, le handle est abandonné et le process fini est tué par les
/// rlimits (CPU 5s) posés dans set_limits.
async fn run_capped(
    mut cmd: std::process::Command,
    timeout: Duration,
    cap: Option<usize>,
    _stdin_input: &[u8],
) -> std::io::Result<(Option<i32>, String, String)> {
    let handle = tokio::task::spawn_blocking(move || {
        cmd.output().map(|o| (o.status.code(), o.stdout, o.stderr))
    });
    match tokio::time::timeout(timeout, handle).await {
        Ok(Ok(Ok((code, stdout, stderr)))) => {
            let trunc = |mut v: Vec<u8>| -> String {
                if let Some(c) = cap {
                    v.truncate(c);
                }
                String::from_utf8_lossy(&v).into_owned()
            };
            Ok((code, trunc(stdout), trunc(stderr)))
        }
        Ok(Ok(Err(e))) => Err(e),
        Ok(Err(e)) => Err(std::io::Error::new(std::io::ErrorKind::Other, e)),
        Err(_) => Ok((None, "<timeout>".into(), "<timeout>".into())),
    }
}

struct TmpDir(PathBuf);
impl Drop for TmpDir {
    fn drop(&mut self) {
        let _ = std::fs::remove_dir_all(&self.0);
    }
}

fn rand_suffix() -> u64 {
    use std::time::{SystemTime, UNIX_EPOCH};
    let t = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_nanos() as u64)
        .unwrap_or(0);
    t ^ (std::process::id() as u64) << 32 ^ t.rotate_left(17)
}

// ---------------------------------------------------------------------------
// Démarrage : scan des exercices

fn starter_code(name: &str, kind: Kind, headers: &[String]) -> String {
    match kind {
        Kind::Prog => format!(
            "/* {name}.c — écris le programme demandé (affichage via write). */\n\
             #include <unistd.h>\n\n\
             int\tmain(int argc, char **argv)\n{{\n\t(void)argc;\n\t(void)argv;\n\treturn (0);\n}}\n"
        ),
        Kind::Func => {
            let inc = headers
                .iter()
                .map(|h| format!("#include \"{h}\"\n"))
                .collect::<String>();
            format!(
                "/* {name}.c — implémente la fonction du sujet.\n\
                 \x20* NE PAS METTRE de main() : le test fournit le sien. */\n\
                 {inc}"
            )
        }
    }
}

fn scan_exercises(data_dir: &FsPath, root: &FsPath) -> HashMap<(String, String), Exercise> {
    let mut map = HashMap::new();
    for level in ["level_1", "level_2", "level_3", "level_4"] {
        let lvl_dir = root.join(level);
        let Ok(entries) = std::fs::read_dir(&lvl_dir) else {
            continue;
        };
        for entry in entries.flatten() {
            let dir = entry.path();
            if !dir.is_dir() {
                continue;
            }
            let name = entry.file_name().to_string_lossy().into_owned();
            if !dir.join("subject.txt").exists() {
                continue;
            }
            let kind = if dir.join("main_test.c").exists() {
                Kind::Func
            } else {
                Kind::Prog
            };
            let headers = std::fs::read_dir(&dir)
                .map(|rd| {
                    rd.flatten()
                        .filter_map(|e| {
                            let n = e.file_name().to_string_lossy().into_owned();
                            n.ends_with(".h").then_some(n)
                        })
                        .collect::<Vec<_>>()
                })
                .unwrap_or_default();
            let ex = Exercise {
                level: level.to_string(),
                name: name.clone(),
                kind,
                dir: dir.clone(),
                starter: starter_code(&name, kind, &headers),
                headers,
            };
            map.insert((level.to_string(), name), ex);
        }
    }
    let _ = data_dir;
    map
}

#[tokio::main]
async fn main() {
    let data_dir = std::env::var("EXAM_DATA_DIR")
        .map(PathBuf::from)
        .unwrap_or_else(|_| PathBuf::from("./data"));
    let exercises_root = data_dir.join("exam_rank02");
    let tests: TestData = std::fs::read_to_string(data_dir.join("tests.json"))
            .ok()
            .and_then(|s| serde_json::from_str(&s).ok())
            .unwrap_or_default();
    let exercises = scan_exercises(&data_dir, &exercises_root);
    eprintln!("exam-trainer : {} exercices chargés", exercises.len());

    let pass_hash = std::env::var("EXAM_PASS_HASH").ok().filter(|h| !h.is_empty());
    if pass_hash.is_none() {
        eprintln!("⚠️  EXAM_PASS_HASH non défini — l'app est OUVERTE (mode dev)");
    }
    let state = Arc::new(AppState {
        data_dir: data_dir.clone(),
        exercises,
        tests,
        pass_hash,
        sessions: Mutex::new(HashSet::new()),
    });

    let api = Router::<Arc<AppState>>::new()
        .route("/exercises", get(list_exercises))
        .route("/exercise/{level}/{name}", get(get_exercise))
        .route("/solution/{level}/{name}", get(get_solution))
        .route("/check", post(check))
        .route("/login", post(login));

    let app = Router::new()
        .nest("/api", api)
        .fallback_service(ServeDir::new(data_dir.join("../static")))
        .layer(axum::middleware::from_fn_with_state(state.clone(), auth_gate))
        .with_state(state);

    let port = std::env::var("EXAM_PORT").unwrap_or_else(|_| "8080".into());
    let addr = format!("127.0.0.1:{port}");
    let listener = tokio::net::TcpListener::bind(&addr)
        .await
        .expect("bind a échoué");
    eprintln!("exam-trainer en écoute sur http://{addr}");
    axum::serve(listener, app).await.unwrap();
}

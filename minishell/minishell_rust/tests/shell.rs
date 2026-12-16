use std::io::Write;
use std::path::Path;
use std::process::{Command, Stdio};

struct Resultat {
    code: i32,
    sortie: String,
    erreur: String,
    _repertoire: tempfile::TempDir,
}

fn executer(script: &str) -> Resultat {
    let repertoire = tempfile::tempdir().unwrap();
    let mut processus = Command::new(env!("CARGO_BIN_EXE_minishell"))
        .current_dir(repertoire.path())
        .env_clear()
        .env("PATH", "/usr/local/bin:/usr/bin:/bin")
        .env("HOME", repertoire.path())
        .env("PWD", "/chemin/herite/incorrect")
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()
        .unwrap();
    processus
        .stdin
        .take()
        .unwrap()
        .write_all(script.as_bytes())
        .unwrap();
    let resultat = processus.wait_with_output().unwrap();
    Resultat {
        code: resultat.status.code().unwrap(),
        sortie: String::from_utf8_lossy(&resultat.stdout).into_owned(),
        erreur: String::from_utf8_lossy(&resultat.stderr).into_owned(),
        _repertoire: repertoire,
    }
}

fn avec_fichiers(script: &str, fichiers: &[(&str, &str)]) -> Resultat {
    let repertoire = tempfile::tempdir().unwrap();
    for (nom, contenu) in fichiers {
        std::fs::write(repertoire.path().join(nom), contenu).unwrap();
    }
    let mut processus = Command::new(env!("CARGO_BIN_EXE_minishell"))
        .current_dir(repertoire.path())
        .env_clear()
        .env("PATH", "/usr/local/bin:/usr/bin:/bin")
        .env("HOME", repertoire.path())
        .env("PWD", "/chemin/herite/incorrect")
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()
        .unwrap();
    processus
        .stdin
        .take()
        .unwrap()
        .write_all(script.as_bytes())
        .unwrap();
    let resultat = processus.wait_with_output().unwrap();
    Resultat {
        code: resultat.status.code().unwrap(),
        sortie: String::from_utf8_lossy(&resultat.stdout).into_owned(),
        erreur: String::from_utf8_lossy(&resultat.stderr).into_owned(),
        _repertoire: repertoire,
    }
}

fn normaliser_chemins(texte: &str, racine: &Path) -> String {
    texte.replace(&racine.to_string_lossy().into_owned(), "<RÉPERTOIRE>")
}

#[test]
fn citations_variables_et_code_de_retour() {
    let r = executer("export NOM=monde\necho '$NOM' \"$NOM\" $?\nfalse\necho $?\n");
    assert_eq!(r.sortie, "$NOM monde 0\n1\n", "{}", r.erreur);
}

#[test]
fn echo_supporte_loption_n() {
    let r = executer("echo -nnn bonjour\necho ' !'\n");
    assert_eq!(r.sortie, "bonjour !\n");
}

#[test]
fn pipelines_externes_et_integres() {
    let r = executer("echo bonjour | cat | wc -c\nexport A=42\nenv | grep '^A='\n");
    assert_eq!(r.sortie, "8\nA=42\n", "{}", r.erreur);
}

#[test]
fn un_long_pipeline_ne_bloque_pas() {
    let r = executer("seq 1 10000 | cat | wc -l\n");
    assert_eq!(r.sortie, "10000\n", "{}", r.erreur);
}

#[test]
fn cd_et_pwd_conservent_leur_etat() {
    let r = executer("mkdir sous-dossier\ncd sous-dossier\npwd\ncd ..\npwd\n");
    let texte = normaliser_chemins(&r.sortie, r._repertoire.path());
    assert_eq!(texte, "<RÉPERTOIRE>/sous-dossier\n<RÉPERTOIRE>\n");
}

#[test]
fn export_et_unset_sont_visibles_par_les_processus() {
    let r = executer(
        "export MINISHELL_TEST=42\nsh -c 'printf \"%s\\n\" \"$MINISHELL_TEST\"'\nunset MINISHELL_TEST\nsh -c 'printf \"vide:%s\\n\" \"$MINISHELL_TEST\"'\n",
    );
    assert_eq!(r.sortie, "42\nvide:\n", "{}", r.erreur);
}

#[test]
fn redirections_entree_sortie_et_ajout() {
    let r = executer("echo un > fichier\necho deux >> fichier\ncat < fichier\n");
    assert_eq!(r.sortie, "un\ndeux\n", "{}", r.erreur);
}

#[test]
fn heredoc_developpe_selon_la_citation_du_delimiteur() {
    let r = executer("export A=monde\ncat <<EOF\nbonjour $A\nEOF\ncat <<'EOF'\n$A\nEOF\n");
    assert_eq!(r.sortie, "bonjour monde\n$A\n", "{}", r.erreur);
}

#[test]
fn operateurs_logiques_et_parentheses() {
    let r = executer("false && echo non || echo oui\n(false || echo dedans) && echo après\n");
    assert_eq!(r.sortie, "oui\ndedans\naprès\n", "{}", r.erreur);
}

#[test]
fn un_groupe_ne_modifie_pas_le_repertoire_du_parent() {
    let r = executer("mkdir sous-dossier\npwd\n(cd sous-dossier && pwd)\npwd\n");
    let texte = normaliser_chemins(&r.sortie, r._repertoire.path());
    assert_eq!(
        texte,
        "<RÉPERTOIRE>\n<RÉPERTOIRE>/sous-dossier\n<RÉPERTOIRE>\n"
    );
}

#[test]
fn jokers_tries_citations_et_absence_de_correspondance() {
    let r = avec_fichiers(
        "echo *.rs\necho '*.rs'\necho *.absent\n",
        &[("b.rs", ""), ("a.rs", ""), ("c.txt", ""), (".cache", "")],
    );
    assert_eq!(r.sortie, "a.rs b.rs\n*.rs\n*.absent\n");
}

#[test]
fn erreur_execution_puis_interrogation() {
    let r = executer("commande_qui_n_existe_pas\necho $?\n");
    assert_eq!(r.sortie, "127\n");
    assert!(r.erreur.contains("commande introuvable"), "{}", r.erreur);
}

#[test]
fn erreurs_de_syntaxe_donnent_le_code_deux() {
    let r = executer("echo 'non fermé\necho $?\necho a |\necho $?\n");
    assert_eq!(r.sortie, "2\n2\n");
    assert!(r.erreur.contains("guillemet non fermé"));
}

#[test]
fn exit_calcule_le_code_du_shell() {
    assert_eq!(executer("exit 42\n").code, 42);
    assert_eq!(executer("exit 258\n").code, 2);
    assert_eq!(executer("exit abc\n").code, 2);
}

#[test]
fn exit_avec_trop_arguments_ne_quitte_pas() {
    let r = executer("exit 1 2\necho encore\nexit 7\n");
    assert_eq!(r.sortie, "encore\n");
    assert_eq!(r.code, 7);
}

#[test]
fn mots_vides_et_variables_absentes() {
    let r = executer("echo a \"\" b\n$ABSENT\necho $?\n");
    assert_eq!(r.sortie, "a  b\n0\n");
}

#[test]
fn une_redirection_seule_cree_le_fichier() {
    let r = executer("> créé\ntest -f créé\necho $?\n");
    assert_eq!(r.sortie, "0\n");
    assert!(r._repertoire.path().join("créé").exists());
}

#[test]
fn redirection_ambigue_est_refusee() {
    let r = avec_fichiers(
        "export FICHIER='*'\necho texte > $FICHIER\necho $?\n",
        &[("a", ""), ("b", "")],
    );
    assert_eq!(r.sortie, "1\n");
    assert!(r.erreur.contains("redirection ambiguë"));
}

#[test]
fn pipeline_continue_apres_une_commande_introuvable() {
    let r = executer("echo texte | commande_absente | cat\necho $?\n");
    assert_eq!(r.sortie, "0\n");
}

#[test]
fn une_redirection_defaillante_ne_stoppe_pas_le_pipeline() {
    let r = executer("touch marqueur | cat < absent | echo oui\necho status:$?\n");
    assert_eq!(r.sortie, "oui\nstatus:0\n", "{}", r.erreur);
    assert!(r._repertoire.path().join("marqueur").exists());
}

#[test]
fn decoupage_en_champs_apres_expansion() {
    let r = executer(
        "export X='a b'\nprintf '<%s>\\n' $X\nprintf '<%s>\\n' \"$X\"\necho texte > $X\necho $?\n",
    );
    assert_eq!(r.sortie, "<a>\n<b>\n<a b>\n1\n");
    assert!(r.erreur.contains("redirection ambiguë"));
}

#[test]
fn pwd_herite_est_corrige_pour_les_processus_fils() {
    let r = executer("pwd\nenv | grep '^PWD='\n");
    let attendu = r._repertoire.path().to_string_lossy();
    assert_eq!(r.sortie, format!("{attendu}\nPWD={attendu}\n"));
}

#[test]
fn path_ignore_un_fichier_non_executable_par_lutilisateur() {
    use std::os::unix::fs::PermissionsExt;

    if unsafe { libc::geteuid() } == 0 {
        return;
    }
    let repertoire = tempfile::tempdir().unwrap();
    let un = repertoire.path().join("un");
    let deux = repertoire.path().join("deux");
    std::fs::create_dir(&un).unwrap();
    std::fs::create_dir(&deux).unwrap();
    let premier = un.join("cmd_test");
    let second = deux.join("cmd_test");
    std::fs::write(&premier, "#!/bin/sh\necho mauvais\n").unwrap();
    std::fs::write(&second, "#!/bin/sh\necho bon\n").unwrap();
    std::fs::set_permissions(&premier, std::fs::Permissions::from_mode(0o001)).unwrap();
    std::fs::set_permissions(&second, std::fs::Permissions::from_mode(0o755)).unwrap();

    let script = format!(
        "export PATH={}/un:{}/deux:/usr/bin\ncmd_test\necho status:$?\n",
        repertoire.path().display(),
        repertoire.path().display()
    );
    let mut processus = Command::new(env!("CARGO_BIN_EXE_minishell"))
        .current_dir(repertoire.path())
        .env_clear()
        .env("HOME", repertoire.path())
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()
        .unwrap();
    processus
        .stdin
        .take()
        .unwrap()
        .write_all(script.as_bytes())
        .unwrap();
    let resultat = processus.wait_with_output().unwrap();
    assert_eq!(String::from_utf8_lossy(&resultat.stdout), "bon\nstatus:0\n");
}

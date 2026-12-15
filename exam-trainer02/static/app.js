/* exam_trainer — frontend SPA */
"use strict";

const $ = (s) => document.querySelector(s);
const editor = CodeMirror.fromTextArea($("#code"), {
  mode: "text/x-csrc",
  theme: "monokai",
  lineNumbers: true,
  indentUnit: 4,
  tabSize: 4,
  indentWithTabs: false,
});

// --- état persistant (localStorage, rien côté serveur) ---
const store = {
  get progress() { return JSON.parse(localStorage.getItem("et_progress") || "{}"); },
  set progress(v) { localStorage.setItem("et_progress", JSON.stringify(v)); },
  get exam() { return JSON.parse(localStorage.getItem("et_exam") || "null"); },
  set exam(v) { v ? localStorage.setItem("et_exam", JSON.stringify(v))
                   : localStorage.removeItem("et_exam"); },
};

let catalog = [];          // niveaux + exercices
let current = null;        // { level, name, kind, ... }

// --- API ---
async function api(path, opts) {
  const r = await fetch("/api" + path, opts);
  if (!r.ok) throw new Error("HTTP " + r.status);
  return r.json();
}

// --- rendu du sujet : extrait le bloc ```BASH ... ``` ---
function renderSubject(txt) {
  const m = txt.match(/```[A-Za-z]*\n([\s\S]*?)```/);
  const body = (m ? m[1] : txt).replace(/</g, "&lt;");
  return `<pre>${body}</pre>`;
}

// --- sidebar ---
function renderSidebar() {
  const nav = $("#levels");
  nav.innerHTML = "";
  const prog = store.progress;
  for (const lvl of catalog) {
    const det = document.createElement("details");
    det.open = true;
    const done = lvl.exercises.filter(e => prog[`${lvl.level}/${e.name}`] === "ok").length;
    det.innerHTML = `<summary>${lvl.level.replace("_", " ")} (${done}/${lvl.exercises.length})</summary>`;
    const ul = document.createElement("ul");
    for (const ex of lvl.exercises) {
      const li = document.createElement("li");
      const key = `${lvl.level}/${ex.name}`;
      li.innerHTML = `<span>${ex.name}</span><span class="dot ${prog[key] === "ok" ? "ok" : ""}">${prog[key] === "ok" ? "✓" : ""}</span>`;
      if (current && current.level === lvl.level && current.name === ex.name) li.classList.add("active");
      li.onclick = () => selectExercise(lvl.level, ex.name);
      ul.appendChild(li);
    }
    det.appendChild(ul);
    nav.appendChild(det);
  }
}

// --- mode examen ---
function renderExamStatus() {
  const box = $("#exam-status");
  const exam = store.exam;
  $("#btn-exam").classList.toggle("active", !!exam);
  if (!exam) { box.hidden = true; return; }
  box.hidden = false;
  const marks = exam.passed.map(p => p ? "✅" : "⬜").join(" ");
  box.innerHTML = `Session d'examen<br>${marks}<br><button onclick="quitExam()">Quitter le mode examen</button>`;
}
window.quitExam = () => { store.exam = null; renderExamStatus(); };

function startExam() {
  const exam = { passed: [false, false, false, false] };
  store.exam = exam;
  renderExamStatus();
  drawExamExercise();
}

function drawExamExercise() {
  const exam = store.exam;
  const lvlIdx = exam.passed.findIndex(p => !p);
  if (lvlIdx === -1) {
    $("#results").innerHTML =
      `<div class="verdict ok">🏆 EXAMEN RÉUSSI — les 4 niveaux sont validés !</div>`;
    store.exam = null;
    renderExamStatus();
    return;
  }
  const lvl = catalog[lvlIdx];
  const pick = lvl.exercises[Math.floor(Math.random() * lvl.exercises.length)];
  selectExercise(lvl.level, pick.name);
  $("#exam-status").innerHTML += "";
}

$("#btn-exam").onclick = () => store.exam ? quitExam() : startExam();

// --- sélection d'un exercice ---
async function selectExercise(level, name) {
  current = { level, name };
  renderSidebar();
  const d = await api(`/exercise/${level}/${name}`);
  current.kind = d.kind;
  $("#crumb").textContent = `${d.level}/${d.name}`;
  $("#kind-badge").textContent = d.kind === "prog"
    ? `programme — ${d.n_tests} cas de test`
    : "fonction — testée par main_test.c (ne pas mettre de main)";
  $("#subject-pane").innerHTML = renderSubject(d.subject) +
    (d.main_test ? `<details><summary>🧪 Harness de test (main_test.c)</summary><pre>${d.main_test.replace(/</g, "&lt;")}</pre></details>` : "");
  editor.setValue(d.starter);
  $("#btn-check").disabled = false;
  $("#btn-solution").disabled = false;
  $("#results").innerHTML = `<p class="placeholder">Écris ton code puis lance les tests.</p>`;
}

// --- vérification ---
$("#btn-check").onclick = async () => {
  if (!current) return;
  $("#results").innerHTML = `<p class="placeholder">⏳ Compilation en cours…</p>`;
  let r;
  try {
    r = await api("/check", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ level: current.level, name: current.name, code: editor.getValue() }),
    });
  } catch (e) {
    $("#results").innerHTML = `<div class="verdict ko">Erreur serveur : ${e.message}</div>`;
    return;
  }
  const esc = (s) => s.replace(/</g, "&lt;");
  if (r.status === "compile_error") {
    $("#results").innerHTML = `<div class="verdict ko">✗ Erreur de compilation</div><pre>${esc(r.stderr)}</pre>`;
    return;
  }
  let html = `<div class="verdict ${r.ok ? "ok" : "ko"}">${r.ok ? "✓ RÉUSSI" : "✗ ÉCHEC"}</div>`;
  if (r.cases && r.cases.length) {
    const okN = r.cases.filter(c => c.ok).length;
    html += `<p>${okN}/${r.cases.length} cas passés</p>`;
    for (const c of r.cases) {
      const args = c.args.map(a => `"${a}"`).join(" ") || "(sans argument)";
      html += `<div class="case"><span class="${c.ok ? "ok" : "ko"}">${c.ok ? "✓" : "✗"}</span> args: ${esc(args)}`;
      if (!c.ok) {
        html += `<div class="diff"><div><h5>attendu</h5><pre>${esc(c.expected)}</pre></div>` +
                `<div><h5>obtenu</h5><pre>${esc(c.got)}</pre></div></div>`;
      }
      html += `</div>`;
    }
  } else if (r.func_output != null) {
    html += `<pre>${esc(r.func_output)}</pre>`;
  }
  $("#results").innerHTML = html;

  // progression persistée
  const prog = store.progress;
  prog[`${current.level}/${current.name}`] = r.ok ? "ok" : "fail";
  store.progress = prog;
  renderSidebar();

  // mode examen : succès → niveau suivant
  if (store.exam && r.ok) {
    const exam = store.exam;
    const idx = parseInt(current.level.slice(-1), 10) - 1;
    exam.passed[idx] = true;
    store.exam = exam;
    renderExamStatus();
    setTimeout(drawExamExercise, 1200);
  }
};

// --- solution de référence ---
$("#btn-solution").onclick = async () => {
  if (!current) return;
  if (!confirm("Afficher la solution de référence ? Mieux vaut réessayer avant de la regarder !")) return;
  const r = await api(`/solution/${current.level}/${current.name}`);
  editor.setValue(r.solution);
};

// --- init ---
(async () => {
  catalog = await api("/exercises");
  renderSidebar();
  renderExamStatus();
})();

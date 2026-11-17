# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Qu'est-ce que ce repo

Dépôt privé regroupant les **projets du cursus 42** de John (C, norme 42) —
chaque projet est autonome (propre README + Makefile le cas échéant) — plus
une **app web Rust** (`exam-trainer02/`) qui consomme `exam_rank02/`.

Il n'y a **aucun build à la racine** : toujours `cd` dans le sous-projet.

## Contraintes 42 (code C — valables partout sauf `exam-trainer02/`)

- Compilation stricte : `cc -Wall -Wextra -Werror` (aucun avertissement toléré).
- Style vérifié par **norminette** (échec = rendu refusé) : ≤ 25 lignes/fonction,
  ≤ 5 fonctions/fichier, ≤ 80 colonnes, indentation en tabs, déclarations en
  tête de fonction, header 42 obligatoire. Si norminette n'est pas installé,
  respecter ces règles à la main avant de proposer du code.
- Chaque sujet fixe la liste des **fonctions externes autorisées** (souvent
  seulement `write`, parfois `malloc`/`free`/`read`) — ne jamais en introduire
  d'autres ; réimplémenter les helpers localement.
- `get_next_line/` a son propre CLAUDE.md détaillé — s'y référer pour ce projet.

## Commandes par sous-projet

- `exam_rank02/` — `make` (compile les 57 exercices), `make test` (exécute les
  harness `main_test.c` des exercices-fonctions), `make clean`.
- `libft/`, `ft_printf/`, `push_swap/` — `make` / `make bonus` / `make clean` /
  `make fclean` / `make re`.
- `exam-trainer02/` — voir section dédiée ci-dessous.

## exam_rank02 — structure (important pour les deux projets liés)

57 exercices en 4 niveaux, deux natures distinctes **déterminées par la
présence de `main_test.c`** :

- **Programme** (29 exos, pas de `main_test.c`) : le `.c` contient un `main`,
  attendu en exécutable autonome. Les cas de test sont les exemples `$>` du
  `subject.txt` (format `| cat -e` : `$` = fin de ligne).
- **Fonction seule** (28 exos, avec `main_test.c`) : le `.c` ne contient **pas
  de `main`** (le harness le fournit) ; certains ont un `.h` commun (listes
  chaînées : `ft_list.h`, `flood_fill.h`…).

Les `.c` de ce dossier sont les **solutions de référence** (elles doivent
toujours compiler et passer `make test`).

## exam-trainer02 — app web d'entraînement (Rust/axum)

Lier les deux dossiers est le point central de l'architecture :

- `scripts/extract_tests.py data/exam_rank02` **régénère `data/tests.json`** :
  cas de test des programmes (parsés des sujets) + **golden masters** des
  fonctions (sortie de la solution de référence compilée avec son harness).
  ⚠️ Relancer ce script après TOUTE modification d'`exam_rank02/` — c'est lui
  qui synchronise la logique de validation.
- Backend monofichier (`src/main.rs`) : au `/api/check`, le code soumis est
  compilé avec les flags de l'examen puis exécuté sous **rlimits strictes**
  (CPU 5 s, AS 512 Mio, FSIZE 1 Mio, NPROC 32). La compilation n'a qu'un
  rlimit souple : `cc` forke `cc1`/`as`/`ld`, et NPROC est compté par
  utilisateur — ne pas « durcir » la compilation sans casser ce constat.
- Auth optionnelle : si `EXAM_PASS_HASH` (sha256 hex) est défini, tout est
  derrière un cookie de session en mémoire (middleware `auth_gate`) ; sinon
  mode dev ouvert. Hash stocké dans `/etc/exam-trainer/env` en prod (root 600).
- Frontend statique **sans CDN** : CodeMirror 5 vendored dans
  `static/vendor/` ; progression en localStorage, serveur sans état.

### Commandes

```sh
cd exam-trainer02
cargo build --release
python3 scripts/extract_tests.py          # régénère data/tests.json depuis data/exam_rank02
EXAM_DATA_DIR=./data EXAM_PORT=8080 ./target/release/exam-trainer   # dev local
```

Note : `extract_tests.py` prend un chemin d'exercices en argument optionnel,
mais écrit toujours `tests.json` dans le dossier **parent** de ce chemin —
ne pas lui passer `../exam_rank02` depuis le repo (cela écrirait à la racine).

Le corpus est auto-validé : les 57 solutions de référence doivent toutes passer
`/api/check` (119 cas prog + 28 goldens fonction).

## Déploiement (prod sur le VPS)

`~/exam-trainer/` est la copie de déploiement (binaire + `data/exam_rank02`
copié), servie par `exam-trainer.service` (systemd) derrière un **hidden
service Tor**. Après une modification ici : rsync vers `~/exam-trainer/`,
`cargo build --release`, `sudo systemctl restart exam-trainer` (⚠️ le restart
invalide les sessions).

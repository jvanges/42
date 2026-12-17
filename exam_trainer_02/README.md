# exam-trainer

App web d'entraînement à l'**Exam Rank 02** de 42, à partir des exercices
de `milestone_2/exam_rank02/` (même repo).

- Backend **Rust/axum** (binaire unique), frontend statique (CodeMirror 5
  vendored, zéro CDN, rien en localStorage côté serveur)
- Compile le code soumis avec les flags de l'examen (`cc -Wall -Wextra -Werror`)
- 29 exercices-programmes validés par les **exemples extraits des sujets**
  (119 cas), 28 exercices-fonctions validés par comparaison à la **sortie de
  référence** des harness `main_test.c`
- Mode examen : tirage aléatoire par niveau, 4 niveaux à valider
- Pensée pour être servie via un **service caché Tor** ; mot de passe optionnel
  (cookie de session en mémoire)

## Arborescence

```
src/main.rs            backend (routes API, compilation sandboxée, auth)
static/                frontend SPA + CodeMirror vendorisé
scripts/extract_tests.py   régénère data/tests.json depuis exam_rank02/
data/exam_rank02/      copie des exercices (sujets, solutions, harness)
data/tests.json        corpus de test généré (à régénérer, voir ci-dessous)
```

## Après une modification d'exam_rank02/

```sh
rsync -a --delete ../milestone_2/exam_rank02/ data/exam_rank02/
python3 scripts/extract_tests.py
systemctl restart exam-trainer
```

## Déploiement (VPS, Tor)

```sh
cargo build --release
# /etc/exam-trainer/env (root 600) : EXAM_PASS_HASH=$(printf '<mdp>' | sha256sum)
# systemd : exam-trainer.service (User=<utilisateur>, EXAM_DATA_DIR, EXAM_PORT=8080)
# torrc : HiddenServicePort 80 127.0.0.1:8080
```

Sans `EXAM_PASS_HASH`, l'app tourne en mode dev **sans authentification**.

## Sécurité

- Exécution du code soumis sous rlimits (CPU 5 s, AS 512 Mio, FSIZE 1 Mio,
  NPROC 32), timeout, env vidé, capture bornée
- La compilation n'a qu'un rlimit souple (cc forke cc1/as/ld)
- Le mot de passe n'est stocké qu'en sha256 ; comparaison en temps constant ;
  délai anti force-brute au login

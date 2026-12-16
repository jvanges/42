*Ce projet a été créé dans le cadre du cursus 42 par jvan-ges.*

# Minishell en Rust

> **Remarque :** le sujet officiel de Minishell impose le langage C. Ce dépôt est une adaptation expérimentale en Rust, avec une interface et une documentation en français ; il ne constitue donc pas un livrable conforme aux contraintes de langage du sujet original.

## Description

Minishell est un interpréteur de commandes inspiré de Bash. Il affiche une invite, conserve l’historique de la session, recherche les exécutables dans `PATH` et exécute les commandes dans des processus fils. Le projet met en pratique la création de processus, la duplication de descripteurs, les tubes, les redirections et la gestion des signaux.

Le shell prend en charge :

- les guillemets simples et doubles ;
- les variables d’environnement et `$?` ;
- les redirections `<`, `>`, `>>` et les documents en ligne `<<` ;
- les pipelines composés de plusieurs commandes ;
- les commandes intégrées `echo`, `cd`, `pwd`, `export`, `unset`, `env` et `exit` ;
- `ctrl-C`, `ctrl-D` et `ctrl-\` en mode interactif ;
- les opérateurs bonus `&&` et `||`, les parenthèses et le joker `*` du répertoire courant.

Les parenthèses sont exécutées dans un processus fils : leurs modifications de répertoire ou d’environnement n’affectent donc pas le shell parent. Les documents en ligne dont le délimiteur est cité ne développent pas les variables. Leur contenu n’est pas ajouté à l’historique.

## Instructions

### Prérequis

- un système Unix (Linux recommandé) ;
- Rust et Cargo, avec Rust 1.88 ou une version plus récente ;
- les outils de compilation requis par les dépendances Rust.

Les dépendances principales sont `rustyline` pour l’édition et l’historique, `libc` pour les appels système et `tempfile` pour les documents en ligne.

### Compilation

```sh
make
```

Le binaire optimisé est alors disponible sous `./minishell`. Il est également possible d’utiliser Cargo directement :

```sh
cargo build --release
./target/release/minishell
```

### Exécution

```sh
./minishell
minishell> echo "Bonjour $USER"
minishell> export REP=/tmp
minishell> cd "$REP"
minishell> pwd
/tmp
minishell> echo 'une ligne' > exemple.txt
minishell> cat < exemple.txt | wc -c
10
minishell> exit
```

`ctrl-D` ou la commande `exit` quitte le shell. `ctrl-C` abandonne la saisie ou interrompt le pipeline au premier plan, puis affiche une nouvelle invite. `ctrl-\` est ignoré par le shell interactif.

Le shell accepte aussi un script sur son entrée standard, sans afficher d’invite :

```sh
printf 'echo bonjour\nfalse || echo reprise\n' | ./minishell
```

Exemples utilisant les bonus :

```sh
minishell> false && echo non || echo oui
minishell> (cd /tmp && pwd) && pwd
minishell> echo *.rs
```

### Tests et vérifications

```sh
make test       # tests unitaires et tests de bout en bout
make check      # rustfmt et Clippy, avec les avertissements traités comme des erreurs
```

Les tests de bout en bout lancent le véritable binaire dans des répertoires temporaires. Ils couvrent notamment les citations, les expansions, les commandes intégrées, les redirections, les documents en ligne, les longs pipelines, les groupes, les jokers et les codes de sortie.

Autres règles du Makefile :

```sh
make clean      # supprime les artefacts Cargo
make fclean     # supprime aussi le binaire copié à la racine
make re         # recompile entièrement
make bonus      # les bonus sont déjà inclus dans la cible principale
```

## Organisation du code

| Fichier | Responsabilité |
| --- | --- |
| `src/lexer.rs` | Découpage en jetons et suivi du contexte de citation |
| `src/parser.rs` | Construction de l’arbre des pipelines et opérateurs logiques |
| `src/expansion.rs` | Variables, `$?`, découpage en champs et jokers |
| `src/environment.rs` | Variables exportées, avec ou sans valeur |
| `src/builtins.rs` | Commandes intégrées |
| `src/executor.rs` | Processus, tubes, redirections et documents en ligne |
| `src/shell.rs` | Invite, historique et boucles interactive et non interactive |
| `src/signals.rs` | Réception et restauration des signaux |

Les mots conservent l’origine de chaque caractère (sans citation, guillemets simples ou doubles). L’expansion ne relance donc pas l’analyse syntaxique sur le contenu d’une variable. Les documents en ligne utilisent un fichier temporaire anonyme, ce qui évite le blocage lié à l’écriture préalable dans un tube.

## Limites volontaires

Le projet se limite aux fonctionnalités demandées et à leurs bonus. Il n’implémente pas le contrôle de tâches, les substitutions de commandes, les expansions arithmétiques, les accolades, le tilde, les tableaux ou les opérateurs `;` et `&`. Le joker porte uniquement sur le répertoire courant, conformément au sujet.

## Ressources

- [Manuel de Bash](https://www.gnu.org/software/bash/manual/bash.html) — comportement de référence du shell.
- [Manuel POSIX de `fork`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/fork.html) et [`pipe`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/pipe.html) — création des processus et communication.
- [Documentation de `std::process`](https://doc.rust-lang.org/std/process/) — lancement et attente des processus en Rust.
- [Documentation de Rustyline](https://docs.rs/rustyline/) — édition de ligne et historique.
- [The Rust Programming Language](https://doc.rust-lang.org/book/) — propriété, emprunts et gestion des erreurs.

### Utilisation de l’IA

Claude Code a été utilisé pour proposer l’architecture, rédiger l’implémentation Rust, créer les tests automatisés et relire les interactions entre processus, signaux et descripteurs. Les résultats ont été compilés et testés pendant le développement. Comme pour tout contenu produit avec une IA, une revue humaine et des essais complémentaires restent nécessaires avant de présenter ou de réutiliser ce code.

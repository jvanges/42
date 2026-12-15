# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Qu'est-ce que ce repo

Dépôt privé regroupant les **projets du cursus 42** de John (C, norme 42) —
chaque projet est autonome (propre README + Makefile le cas échéant).

Il n'y a **aucun build à la racine** : toujours `cd` dans le sous-projet.

## Arborescence

- `milestone_0/` : `libft/` et `piscine_reloaded/`
- `milestone_1/` : `ft_printf/`, `get_next_line/` et `push_swap/` — ce dernier
  contient `push_swap_bonus/`, `push_swap_mandatory/`,
  `push_swap_mandatory_linked_list/` et `push_swap_rust/`
- `milestone_2/` : les autres projets du cursus, dont `exam_rank02/`
- `rushes/libunit/` : projet de rush, séparé des milestones

## Contraintes 42 (code C)

- Compilation stricte : `cc -Wall -Wextra -Werror` (aucun avertissement toléré).
- Style vérifié par **norminette** (échec = rendu refusé) : ≤ 25 lignes/fonction,
  ≤ 5 fonctions/fichier, ≤ 80 colonnes, indentation en tabs, déclarations en
  tête de fonction, header 42 obligatoire. Si norminette n'est pas installé,
  respecter ces règles à la main avant de proposer du code.
- Chaque sujet fixe la liste des **fonctions externes autorisées** (souvent
  seulement `write`, parfois `malloc`/`free`/`read`) — ne jamais en introduire
  d'autres ; réimplémenter les helpers localement.
- `milestone_1/get_next_line/` a son propre CLAUDE.md détaillé — s'y référer
  pour ce projet.

## Commandes par sous-projet

- `milestone_2/exam_rank02/` — `make` (compile les 57 exercices), `make test`
  (exécute les harness `main_test.c` des exercices-fonctions), `make clean`.
- `milestone_0/libft/`, `milestone_1/ft_printf/`,
  `milestone_1/push_swap/push_swap_bonus/` — `make` / `make bonus` /
  `make clean` / `make fclean` / `make re`.

## exam_rank02 — structure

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

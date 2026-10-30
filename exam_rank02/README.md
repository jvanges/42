# Exam Rank 02 — Entraînement 42

Préparation complète à l'examen Rank 02 du tronc commun 42 : les **57 exercices**
possibles, résolus et commentés en français, organisés par niveau de difficulté.

> ⚠️ Le vrai examen se déroule en environnement fermé et est corrigé par la
> Moulinette. Ce dépôt sert à **comprendre les mécanismes**, pas à recopier.

## Structure

```
exam_rank02/
├── README.md
├── Makefile            # make / make test / make clean
├── level_1/            # 12 exercices — bases
├── level_2/            # 20 exercices — chaînes et bits
├── level_3/            # 15 exercices — algorithmique
└── level_4/            # 10 exercices — avancé (listes, split, itoa…)
    └── <exercice>/
        ├── <exercice>.c    # solution à rendre telle quelle à l'examen
        ├── subject.txt     # sujet officiel (anglais)
        └── main_test.c     # UNIQUEMENT pour les exercices "fonction seule"
```

Deux types d'exercices :

- **Programme** : le sujet attend un exécutable — le `.c` contient un `main`.
- **Fonction seule** : le sujet attend une fonction — le `.c` ne contient
  **pas** de `main`. Un `main_test.c` (marqué « NE PAS RENDRE ») permet de la
  tester localement.

## Utilisation

```bash
# Compiler tous les exercices avec les flags de l'examen
make

# Compiler + exécuter les tests des fonctions
make test

# Compiler un exercice précis comme à l'examen
cc -Wall -Wextra -Werror level_1/first_word/first_word.c
```

## Table des exercices

| Level 1             | Level 2           | Level 3            | Level 4            |
|---------------------|-------------------|--------------------|--------------------|
| first_word          | alpha_mirror      | add_prime_sum      | flood_fill         |
| fizzbuzz            | camel_to_snake    | epur_str           | fprime             |
| ft_putstr           | do_op             | expand_str         | ft_itoa            |
| ft_strcpy           | ft_atoi           | ft_atoi_base       | ft_list_foreach    |
| ft_strlen           | ft_strcmp         | ft_list_size       | ft_list_remove_if  |
| ft_swap             | ft_strcspn        | ft_range           | ft_split           |
| repeat_alpha        | ft_strdup         | ft_rrange          | rev_wstr           |
| rev_print           | ft_strpbrk        | hidenp             | rostring           |
| rot_13              | ft_strrev         | lcm                | sort_int_tab       |
| rotone              | ft_strspn         | paramsum           | sort_list          |
| search_and_replace  | inter             | pgcd               |                    |
| ulstr               | is_power_of_2     | print_hex          |                    |
|                     | last_word         | rstr_capitalizer   |                    |
|                     | max               | str_capitalizer    |                    |
|                     | print_bits        | tab_mult           |                    |
|                     | reverse_bits      |                    |                    |
|                     | snake_to_camel    |                    |                    |
|                     | swap_bits         |                    |                    |
|                     | union             |                    |                    |
|                     | wdmatch           |                    |                    |

## Méthode d'entraînement

1. Lire `subject.txt`, **coder sa propre version** dans un autre fichier.
2. Compiler avec `cc -Wall -Wextra -Werror` (flags de l'examen).
3. Comparer avec la solution fournie et comprendre les différences.
4. Refaire l'exercice de mémoire le lendemain — c'est comme ça qu'on retient.

Sujets inspirés du dépôt de référence
[alexhiguera/Exam_Rank_02_42_School](https://github.com/alexhiguera/Exam_Rank_02_42_School)
(licence MIT), solutions réécrites et recommentées par **jvan-ges**.

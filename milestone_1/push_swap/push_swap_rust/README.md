*This project has been created as part of the 42 curriculum by jvan-ges, <login2>.*

# Push_swap en Rust

> **Important :** le sujet 42 fourni impose un projet écrit en C. Cette variante
> répond à une demande explicite de réalisation en Rust ; elle ne doit pas être
> présentée comme un rendu C conforme à cette contrainte.

## Description

Push_swap consiste à trier des entiers avec deux piles et seulement onze
opérations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`,
`rrr`). L'objectif est de produire une suite courte d'instructions, et non de
trier directement un tableau avec la bibliothèque standard.

Cette implémentation embarque les quatre stratégies demandées :

| Sélecteur | Méthode | Complexité en opérations Push_swap |
|---|---|---|
| `--simple` | tri par sélection | `O(n²)` |
| `--medium` | tri par paquets de rangs | `O(n√n)` |
| `--complex` | radix LSD binaire sur les rangs | `O(n log n)` |
| `--adaptive` | insertion, paquets ou radix selon le désordre | classe propre à chaque régime |

Le programme calcule le **désordre avant tout déplacement**, sous forme de la
fraction des paires inversées. Le mode `--bench` écrit les métriques sur
**stderr**, tandis que le programme de tri reste seul sur **stdout**.

Le bonus `checker` lit les instructions sur stdin, les applique et répond `OK`
uniquement si `a` est triée par ordre croissant et `b` est vide.

## Instructions

### Prérequis

- Rust 1.75 ou plus récent, avec Cargo ;
- `make` pour utiliser le Makefile ;
- Python 3 uniquement pour le script de benchmark facultatif.

Installation locale possible avec [rustup](https://rustup.rs/) :

```sh
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
```

Le Makefile utilise par défaut `$(HOME)/.cargo/bin/cargo`. Si Cargo est déjà
dans le `PATH`, on peut aussi faire `make CARGO=cargo`.

### Compilation

```sh
make              # compile ./push_swap
make bonus        # compile ./checker
make test         # tests unitaires et d'intégration
make clean        # supprime les artefacts Cargo
make fclean       # supprime aussi les deux exécutables copiés à la racine
make re           # recompile la partie obligatoire
```

Les cibles racine dépendent de tous les fichiers Rust et de Cargo : un second
`make` sans modification ne recopie ni ne relie inutilement les exécutables.

### Utilisation

```sh
./push_swap 3 2 1
./push_swap "3 2 1"                 # liste entre guillemets acceptée
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23 | ./checker 4 67 3 87 23
./push_swap --bench --adaptive 4 67 3 87 23
```

Sans sélecteur, `--adaptive` est le comportement par défaut. Sans aucun
argument, les deux programmes sont silencieux et rendent le prompt. Les
instructions sont séparées par `\n`, sans texte supplémentaire sur stdout.

Exemple de métriques envoyées à stderr :

```text
[bench] Désordre : 40.00 %
[bench] Sélecteur : --adaptive
[bench] Stratégie : medium — tri par paquets
[bench] Complexité : O(n√n)
[bench] Total : 9 opérations
[bench] sa : 0
...
```

Pour enregistrer les métriques tout en vérifiant les opérations :

```sh
ARG="4 67 3 87 23"
./push_swap --bench $ARG 2>bench.txt | ./checker $ARG
```

### Gestion des erreurs

Sont refusés : entier mal formé, dépassement de l'intervalle `i32`, doublon
(y compris `1` et `01`), argument vide, drapeau inconnu, sélecteurs multiples
et `--bench` répété. La sortie est alors exactement `Error\n` sur stderr, avec
un statut de sortie non nul.

Le checker refuse en outre toute instruction inconnue, ligne vide, instruction
avec espace ou retour chariot, et dernière ligne non terminée par `\n`. Une
suite syntaxiquement valide qui ne trie pas donne `KO\n`, pas une erreur.

## Algorithmes et complexité

Toutes les complexités ci-dessous comptent les **opérations Push_swap
générées**, comme l'exige le sujet. Les recherches de minima ou de
prédécesseurs en Rust ne sont donc pas comptées comme des instructions du
programme produit. Les deux piles sont des `VecDeque<i32>` dont l'avant est le
sommet ; leur espace cumulé est `O(n)`.

### Compression en rangs

Les valeurs sont remplacées par leur rang dans `0..n-1`. Par exemple,
`-2147483648, 100, 7` devient `0, 2, 1`. Cette transformation conserve
l'ordre, évite tout problème de signe dans le radix et ne change pas le nombre
d'instructions nécessaires. Elle utilise `O(n)` mémoire supplémentaire.

### Désordre obligatoire

Pour chaque paire `i < j`, une inversion est comptée si `a[i] > a[j]` :

```text
désordre = inversions / (n × (n - 1) / 2)
```

Le résultat vaut 0 pour une pile triée et 1 pour l'ordre inverse. Pour moins de
deux éléments, il vaut 0. Le calcul est effectué avant la compression et avant
toute opération.

### Simple : sélection du minimum, `O(n²)`

Tant que plus de trois éléments restent dans `a`, le minimum est amené au
sommet par la direction de rotation la plus courte, puis envoyé dans `b`. Les
trois derniers éléments sont triés par un arbre de décision, puis `b` est
vidée avec `pa`.

À l'itération `k`, au plus `k / 2` rotations sont nécessaires. La somme des
rotations et des `pb`/`pa` est donc majorée par `O(n²)`. L'espace est `O(n)`.

### Medium : paquets de taille racine, `O(n√n)`

Les rangs sont divisés en au plus `√n` paquets contenant chacun environ `√n`
valeurs.

1. Les valeurs du paquet courant sont envoyées vers `b`, tandis que les autres
   tournent dans `a`. Une recherche complète par paquet donne au plus
   `n × √n` rotations, auxquelles s'ajoutent `n` fois `pb`.
2. Dans chaque paquet, la moitié inférieure est envoyée au fond de `b` avec
   `rb`. Les deux moitiés d'un paquet restent des segments circulaires de
   longueur `O(√n)`.
3. Le maximum courant appartient toujours à l'une de ces deux moitiés. Il est
   donc à distance circulaire `O(√n)` du sommet. L'extraction de tous les
   maxima coûte `n × O(√n)` rotations et `n` fois `pa`.

Le total est majoré par `O(n√n)` opérations et l'espace par `O(n)`.

### Complex : radix LSD binaire, `O(n log n)`

Pour chaque bit, du plus faible au plus fort, les rangs dont le bit vaut 1
restent dans `a` avec `ra` ; les autres partent dans `b` avec `pb`, puis
reviennent avec `pa`. Ce partitionnement stable reproduit un radix LSD.

Il y a `⌈log₂ n⌉` passages. Chaque passage effectue exactement `n` décisions
`ra`/`pb`, puis au plus `n` instructions `pa`. La borne est donc
`2n⌈log₂ n⌉ = O(n log n)` opérations, avec `O(n)` espace.

### Adaptive : sélection par le désordre

| Désordre mesuré | Méthode interne | Borne demandée |
|---|---|---|
| `d < 0.2` | insertion circulaire dans `b` | `O(n²)` |
| `0.2 ≤ d < 0.5` | tri par paquets | `O(n√n)` |
| `d ≥ 0.5` | radix LSD | `O(n log n)` |

L'insertion maintient `b` circulairement triée par ordre décroissant. Le
prédécesseur de chaque nouvelle valeur est amené au sommet avec au plus
`|b| / 2` rotations avant `pb`. La somme est `O(n²)` dans le pire cas. Sur une
entrée presque triée, le prédécesseur est généralement déjà au sommet : le coût
se rapproche alors de `2n` opérations.

Les seuils suivent exactement le sujet. Sous 0.2, l'insertion exploite les
longues séquences déjà ordonnées et évite les passages fixes du radix. Entre
0.2 et 0.5, les paquets limitent les rotations tout en acceptant davantage de
désordre. À partir de 0.5, la permutation est suffisamment mélangée pour
privilégier la garantie `O(n log n)` du radix. Une permutation aléatoire
uniforme a un désordre attendu de 0.5.

Les entrées déjà triées ne produisent rien. Les tailles `n ≤ 5` utilisent un
tri à taille constante commun aux quatre sélecteurs : ce cas est `O(1)` et ne
modifie donc aucune classe asymptotique.

## Performances mesurées

Mesure reproductible avec le mode adaptatif, la graine 42 et 100 permutations
par taille. Chaque suite a été validée avec le `checker` de ce dépôt.

| Taille | Minimum | Moyenne | Médiane | Maximum | Niveau atteint |
|---:|---:|---:|---:|---:|---|
| 100 | 735 | 935,8 | 1 084 | 1 084 | **bon** |
| 500 | 6 784 | 7 075,9 | 6 784 | 7 553 | **bon** |

Les minima obligatoires (2 000 et 12 000) et les seuils « bon » (1 500 et
8 000) sont respectés sur cette campagne. Les seuils « excellent » (700 et
5 500) ne sont **pas** atteints en moyenne ; cette implémentation ne prétend
pas à ce niveau.

Pour refaire la mesure :

```sh
python3 -I scripts/benchmark.py --taille 100 --essais 100
python3 -I scripts/benchmark.py --taille 500 --essais 100
python3 -I scripts/benchmark.py --taille 500 --strategie complex
```

## Tests et organisation

```sh
make test
cargo clippy --all-targets -- -D warnings
```

La suite comprend :

- toutes les permutations de zéro à cinq éléments pour les quatre sélecteurs ;
- des permutations déterministes de 6, 7, 31, 100 et 500 éléments ;
- les valeurs `i32::MIN` et `i32::MAX`, les entrées triées et le régime de
  faible désordre ;
- les erreurs de parsing et les instructions invalides ;
- des tests de bout en bout des deux exécutables, de `--bench`, `OK` et `KO`.

Organisation principale :

```text
src/model.rs           opérations, piles et compteurs
src/parse.rs           arguments, entiers et doublons
src/sort.rs            quatre stratégies et petites entrées
src/checker.rs         exécution et validation d'un programme
src/bin/push_swap.rs   interface du tri
src/bin/checker.rs     interface du bonus
tests/                 tests de validité et tests CLI
scripts/benchmark.py   campagne de mesure reproductible
```

## Ressources

- Sujet 42 *Push_swap*, version 1.2 : règles, désordre et stratégies.
- Cormen, Leiserson, Rivest et Stein, *Introduction to Algorithms* :
  complexité, insertion, sélection et radix sort.
- [Documentation Rust de `VecDeque`](https://doc.rust-lang.org/std/collections/struct.VecDeque.html) :
  piles doublement terminées et rotations.
- [Rust Book](https://doc.rust-lang.org/book/) : propriété, emprunts et
  organisation d'un projet Cargo.

### Utilisation de l'IA

Claude Code a été utilisé pour concevoir l'architecture Rust, écrire les
quatre algorithmes et les interfaces, créer les tests et le benchmark, corriger
les défauts détectés et rédiger cette documentation. L'installation locale de
la chaîne Rust a également été automatisée. Les résultats ont été compilés et
testés ; comme pour tout code produit avec une IA, les deux apprenants doivent
relire, comprendre et pouvoir expliquer chaque partie avant une soutenance.

## Contributions

- **jvan-ges** — développement et validation de la variante Rust avec
  l'assistance déclarée ci-dessus.
- **\<login2\>** — contribution à renseigner par le second apprenant.

Le second login et la répartition finale des contributions sont les seules
informations personnelles à compléter avant un dépôt de groupe.

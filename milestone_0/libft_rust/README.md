*Ce projet a été réalisé dans le cadre du cursus 42 par jvan-ges.*

# Libft Rust

## Description

**Libft Rust** est une réimplémentation de la libft de 42 en Rust. Elle conserve
les noms `ft_*` du projet original afin de faciliter la comparaison, tout en
remplaçant les pointeurs et allocations manuelles par des abstractions sûres.

La crate comprend les **43 fonctions** du projet C : caractères, mémoire,
chaînes, conversions, écriture et listes chaînées. Elle n'a aucune dépendance
externe et interdit le code `unsafe` au niveau de la crate.

### Contenu

| Module | Fonctions |
|---|---|
| `caracteres` | `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`, `ft_toupper`, `ft_tolower` |
| `memoire` | `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`, `ft_calloc` |
| `chaines` | `ft_strlen`, `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strncmp`, `ft_strnstr`, `ft_strdup`, `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_strmapi`, `ft_striteri` |
| `conversion` | `ft_atoi`, `ft_itoa` |
| `ecriture` | `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd` |
| `liste` | `ft_lstnew`, `ft_lstadd_front`, `ft_lstsize`, `ft_lstlast`, `ft_lstadd_back`, `ft_lstdelone`, `ft_lstclear`, `ft_lstiter`, `ft_lstmap` |

### Choix techniques

- **Rust sûr uniquement** : la crate utilise `#![forbid(unsafe_code)]`.
- **Slices** : `&[u8]` et `&mut [u8]` remplacent les pointeurs mémoire bruts.
- **Chaînes UTF-8** : `&str` et `String` remplacent `char *` et les allocations
  manuelles. Les index de chaînes sont exprimés en octets lorsque cela est
  précisé dans la documentation.
- **Résultats explicites** : `Option` représente une recherche sans résultat ;
  `Result` signale une taille invalide, une conversion impossible ou une erreur
  d'écriture.
- **Listes génériques** : `Noeud<T>` et `Liste<T>` utilisent `Box` et `Option`.
  La libération de la mémoire est automatique grâce à la possession et à `Drop`.
- **Sorties génériques** : les fonctions `ft_put*_fd` acceptent tout type qui
  implémente `std::io::Write`, plutôt qu'un descripteur de fichier brut.

Certaines adaptations sont volontaires :

- `ft_atoi` retourne `Result<i32, ErreurConversion>` : absence de chiffres et
  dépassement d'un `i32` ne sont plus des comportements indéfinis.
- `ft_substr` retourne `None` si les limites demandées coupent un caractère
  UTF-8. Un départ au-delà de la chaîne retourne toujours une chaîne vide.
- `ft_memmove` travaille sur une plage d'un même tampon afin d'autoriser le
  chevauchement sans contourner les règles d'emprunt de Rust.
- `ft_lstdelone` supprime le premier nœud et conserve le suivant comme nouvelle
  tête. Cela évite de perdre l'unique référence possédée vers le reste de la
  liste.
- `ft_lstmap` n'a pas besoin du callback `del` du C : en cas de panique, les
  valeurs déjà construites sont automatiquement détruites.

## Instructions

### Prérequis

Installer [Rust et Cargo](https://www.rust-lang.org/tools/install). Le projet
utilise l'édition Rust 2021. Si Cargo est installé via `rustup` mais absent du
`PATH`, ajouter son dossier à la session courante :

```sh
export PATH="$HOME/.cargo/bin:$PATH"
```

### Compilation et tests

```sh
cargo build                 # compile la bibliothèque
cargo test                  # exécute les tests unitaires et les exemples de documentation
cargo run --example demo    # lance le programme d'exemple
cargo doc --open            # génère et ouvre la documentation
```

Vérifications supplémentaires :

```sh
cargo fmt -- --check
cargo clippy --all-targets -- -D warnings
```

### Utilisation

Ajouter la crate comme dépendance de chemin dans le `Cargo.toml` d'un autre
projet :

```toml
[dependencies]
libft_rust = { path = "../libft_rust" }
```

Puis importer les fonctions souhaitées :

```rust
use libft_rust::{ft_atoi, ft_itoa, ft_split, ft_strjoin};

fn main() {
    let phrase = ft_strjoin("Bonjour, ", "Rust !");
    let mots = ft_split("un,deux,,trois", ',');
    let nombre = ft_atoi("  -42abc").unwrap();

    assert_eq!(phrase, "Bonjour, Rust !");
    assert_eq!(mots, ["un", "deux", "trois"]);
    assert_eq!(nombre, -42);
    assert_eq!(ft_itoa(nombre), "-42");
}
```

Exemple d'écriture dans la sortie standard :

```rust
use std::io;
use libft_rust::ft_putendl_fd;

fn main() -> io::Result<()> {
    let stdout = io::stdout();
    let mut sortie = stdout.lock();
    ft_putendl_fd("Bonjour depuis la libft Rust !", &mut sortie)
}
```

Exemple de liste chaînée :

```rust
use libft_rust::{ft_lstadd_back, ft_lstmap, ft_lstnew, ft_lstsize};

let mut nombres = None;
ft_lstadd_back(&mut nombres, ft_lstnew(1));
ft_lstadd_back(&mut nombres, ft_lstnew(2));
let chaines = ft_lstmap(&nombres, |n| n.to_string());

assert_eq!(ft_lstsize(&chaines), 2);
```

## Ressources

- [Le livre Rust](https://doc.rust-lang.org/book/) ;
- [La documentation de la bibliothèque standard](https://doc.rust-lang.org/std/) ;
- [Rust by Example](https://doc.rust-lang.org/rust-by-example/) ;
- les pages de manuel des fonctions C d'origine (`strlen`, `memmove`,
  `strlcpy`, `strlcat`, `calloc`, etc.) ;
- le sujet **libft v19.3**, utilisé comme référence fonctionnelle.

### Utilisation de l'IA

Cette réimplémentation Rust, sa documentation et ses tests ont été produits avec
l'aide de Claude Code. Le projet C original reste la référence pour la liste des
fonctions et leurs cas limites.

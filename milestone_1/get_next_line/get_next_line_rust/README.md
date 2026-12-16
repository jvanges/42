*This project has been created as part of the 42 curriculum by jvan-ges.*

# Get Next Line Rust

## Description

Cette crate est une réimplémentation en Rust du projet **Get Next Line** de 42.
Elle lit une source ligne par ligne et conserve entre les appels les octets déjà
lus après le prochain `\n`.

Le comportement principal reprend celui du projet C :

- chaque appel renvoie au maximum une ligne ;
- le `\n` final est conservé, sauf si la source se termine sans retour à la
  ligne ;
- une source vide ou entièrement consommée ne produit plus de ligne ;
- la lecture s'arrête dès qu'une ligne complète est disponible ;
- plusieurs sources peuvent être lues en alternance sans mélanger leurs états.

Il s'agit d'une **adaptation Rust**, et non des fichiers C attendus pour le
rendu officiel du sujet. L'interface utilise les mécanismes propres à Rust :

```rust,ignore
pub fn get_next_line(&mut self) -> std::io::Result<Option<String>>
```

- `Ok(Some(ligne))` fournit la ligne suivante ;
- `Ok(None)` indique la fin de la source ;
- `Err(erreur)` signale une erreur de lecture ou un texte non UTF-8.

L'état appartient à une instance de `GetNextLine<R>` plutôt qu'à une variable
statique globale. Cette solution reste sûre, ne ferme pas de descripteur
appartenant à l'appelant et évite les accès globaux partagés entre threads.

## Instructions

### Prérequis et vérification

Installer Rust avec [rustup](https://rustup.rs/), puis exécuter à la racine de
cette crate :

```sh
cargo build
cargo test
```

Vérifications complémentaires :

```sh
cargo fmt --check
cargo clippy --all-targets -- -D warnings
cargo doc --no-deps
```

La crate utilise l'édition Rust 2021, n'a aucune dépendance externe et interdit
le code `unsafe`.

### Lire un fichier

```rust
use get_next_line_rust::GetNextLine;
use std::fs::File;
use std::io;

fn main() -> io::Result<()> {
    let file = File::open("texte.txt")?;
    let mut lines = GetNextLine::new(file);

    while let Some(line) = lines.get_next_line()? {
        print!("{line}");
    }
    Ok(())
}
```

### Choisir la taille du tampon

La valeur par défaut est de **42 octets**. Elle peut être remplacée lors de la
construction, avec une valeur strictement positive :

```rust
use get_next_line_rust::GetNextLine;
use std::{fs::File, io};

fn main() -> io::Result<()> {
    let file = File::open("texte.txt")?;
    let mut lines = GetNextLine::with_buffer_size(file, 1)?;
    Ok(())
}
```

Une valeur nulle produit une erreur `InvalidInput`. Des tailles très différentes
sont acceptées, notamment 1, 42 ou 9 999 octets. La taille est exprimée en
octets, comme pour `read()` en C : un caractère UTF-8 peut donc être reconstitué
à partir de plusieurs lectures.

### Lire l'entrée standard

```rust
use get_next_line_rust::GetNextLine;
use std::io;

fn main() -> io::Result<()> {
    let stdin = io::stdin();
    let mut lines = GetNextLine::new(stdin.lock());

    while let Some(line) = lines.get_next_line()? {
        print!("{line}");
    }
    Ok(())
}
```

### Alterner plusieurs sources

Chaque source possède sa propre instance et donc son propre `stash`. Il est
possible d'alterner les appels sans perdre de données :

```rust
use get_next_line_rust::GetNextLine;
use std::{fs::File, io};

fn main() -> io::Result<()> {
    let mut first = GetNextLine::new(File::open("premier.txt")?);
    let mut second = GetNextLine::new(File::open("second.txt")?);

    println!("{}", first.get_next_line()?.unwrap_or_default());
    println!("{}", second.get_next_line()?.unwrap_or_default());
    println!("{}", first.get_next_line()?.unwrap_or_default());
    Ok(())
}
```

`GetNextLine` implémente aussi `Iterator<Item = io::Result<String>>`, ce qui
permet notamment d'utiliser une boucle `for`.

## Algorithme

### État conservé

Chaque instance contient quatre éléments :

- `reader`, la source qui implémente le trait `Read` ;
- `stash`, un `Vec<u8>` contenant les octets lus mais pas encore renvoyés ;
- `buffer_size`, la taille maximale d'un bloc de lecture ;
- `eof`, l'indicateur de fin de source.

### Déroulement d'un appel

1. **Chercher un retour à la ligne dans `stash`.** S'il existe, aucune nouvelle
   lecture n'est nécessaire : la ligne est extraite immédiatement, `\n` inclus.
2. **Lire par blocs si aucune ligne complète n'est disponible.** Chaque appel à
   `read()` remplit au maximum `buffer_size` octets, qui sont ajoutés à `stash`.
   La boucle s'interrompt dès qu'un `\n` apparaît. Une interruption
   (`ErrorKind::Interrupted`) entraîne une nouvelle tentative.
3. **Traiter la fin de source.** Si `read()` renvoie zéro et que `stash` est
   vide, le résultat est `Ok(None)`. Sinon, le reste constitue la dernière
   ligne, sans ajouter de `\n`.
4. **Extraire sans perdre le surplus.** `split_off()` sépare les octets situés
   après la ligne. `take_line()` convertit la ligne en `String` et laisse le
   surplus dans `stash` pour l'appel suivant.
5. **Signaler les erreurs.** Une erreur de lecture est renvoyée à l'appelant et
   l'état est réinitialisé. Un texte non UTF-8 produit une erreur `InvalidData`.

### Justification des choix

- **Un `Vec<u8>` dynamique** permet de lire des lignes plus grandes que le
  tampon, sans limite arbitraire de longueur.
- **Une recherche de `\n` avant chaque lecture** évite de consommer la source
  alors que le surplus contient déjà une ligne complète.
- **Un état par instance** remplace naturellement la variable statique du C.
  Plusieurs instances fournissent l'équivalent du bonus multi-descripteurs,
  sans tableau indexé par des descripteurs ni variable globale.
- **Le trait `Read`** accepte aussi bien les fichiers, l'entrée standard, les
  sockets que les `Cursor` utilisés dans les tests.
- **`Result<Option<String>>`** distingue explicitement une fin de lecture d'une
  erreur, au lieu de réunir les deux cas sous `NULL`.
- **La gestion automatique de la mémoire de Rust** libère les tampons et les
  chaînes dès qu'ils ne sont plus utilisés ; aucun `free()` manuel n'est requis.

## Tests

Les tests unitaires couvrent notamment :

- les sources vides et les lignes vides ;
- la présence ou l'absence du `\n` final ;
- les lignes de 5 000 octets avec un tampon de 7 octets ;
- les tampons de 1 et 9 999 octets ;
- les caractères UTF-8 divisés entre plusieurs lectures ;
- la conservation du surplus et l'arrêt des lectures dès qu'une ligne est prête ;
- l'alternance de deux sources ;
- les erreurs de lecture, les interruptions et les données non UTF-8 ;
- l'utilisation de l'itérateur.

## Ressources

- [Trait `std::io::Read`](https://doc.rust-lang.org/std/io/trait.Read.html) :
  lecture par blocs et gestion des erreurs.
- [Type `String`](https://doc.rust-lang.org/std/string/struct.String.html) :
  représentation et validation de l'UTF-8.
- [Méthode `Vec::split_off`](https://doc.rust-lang.org/std/vec/struct.Vec.html#method.split_off) :
  séparation d'une ligne et du surplus.
- [The Rust Programming Language](https://doc.rust-lang.org/book/) : propriété,
  emprunts, traits et itérateurs.
- Sujet Get Next Line, version 14.3 : comportement des lignes et conservation de
  l'état entre les appels.

### Utilisation de l'IA

Claude Code a été utilisé pour concevoir l'adaptation de l'interface C vers une
API Rust sûre, rédiger l'implémentation et les tests de cette crate, ainsi que
cette documentation. Le sujet et la version C existante ont servi de références.

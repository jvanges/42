# Fiche de compréhension — Libft Rust

Cette fiche sert à expliquer les choix de la réimplémentation, pas à reproduire
les prototypes C à l'identique. Les signatures Rust sont détaillées dans la
documentation générée par `cargo doc`.

## 1. Pourquoi les signatures changent-elles ?

Le C utilise des pointeurs, une taille séparée et parfois `NULL` pour signaler
une erreur. Rust peut intégrer ces informations dans ses types :

| C | Rust | Intérêt |
|---|---|---|
| `void *` + `size_t` | `&[u8]` ou `&mut [u8]` | La longueur accompagne le bloc mémoire. |
| `char *` alloué | `String` | La mémoire appartient à une valeur et est libérée automatiquement. |
| pointeur ou `NULL` | `Option<T>` | L'absence de valeur doit être traitée explicitement. |
| `NULL` en cas d'erreur | `Result<T, E>` | L'erreur possède une cause précise. |
| `void *content` | `Noeud<T>` | Le contenu reste générique sans conversion de pointeur. |
| descripteur `int` | `&mut impl Write` | Fichiers, sockets et tampons utilisent la même interface. |

La crate contient `#![forbid(unsafe_code)]` : aucun bloc `unsafe` ne peut être
introduit accidentellement.

## 2. Caractères

Les fonctions de classification testent **l'ASCII**, pas les catégories Unicode.
Ainsi, `ft_isalpha('é')` est faux même si `é` est une lettre. `ft_toupper` et
`ft_tolower` ne changent que `A-Z` et `a-z`.

Le type `bool` remplace les entiers `0` et `1`, car il exprime directement le
résultat d'un prédicat.

## 3. Mémoire

### `ft_memcpy`

La destination doit avoir au moins la longueur de la source. Sinon, la fonction
retourne `ErreurMemoire::TailleInsuffisante` sans copier. Deux slices mutables et
immutables ne peuvent pas représenter un chevauchement valide en Rust sûr.

### `ft_memmove`

La source est une plage (`Range<usize>`) dans le même tampon que la destination.
La méthode standard `copy_within` garantit le résultat attendu lorsque les plages
se chevauchent, comme si la copie passait par un tampon temporaire.

### `ft_calloc`

La multiplication `nmemb * taille` utilise `checked_mul`. Un dépassement devient
une erreur au lieu de produire une allocation trop petite. `try_reserve_exact`
permet également de rapporter un échec de réservation. Le `Vec<u8>` retourné
libère sa mémoire à la fin de sa portée.

### `ft_memcmp`

Les octets sont comparés comme des valeurs **non signées**. La fonction retourne
la différence entre les deux premiers octets distincts, ou zéro si les `n`
octets sont égaux.

## 4. Chaînes

### Longueurs et UTF-8

`ft_strlen` mesure des octets : `ft_strlen("é") == 2`. `ft_strchr`,
`ft_strrchr`, `ft_strnstr`, `ft_strmapi` et `ft_striteri` utilisent aussi des
index en octets. Cela correspond à la représentation mémoire de `str`.

`ft_substr` retourne `None` plutôt que de produire une `String` invalide si une
limite tombe au milieu d'un caractère UTF-8.

### `ft_strlcpy` et `ft_strlcat`

Ces deux fonctions restent proches du C car leur destination est un tampon
`&mut [u8]` contenant un terminateur nul. Leur valeur de retour décrit la
longueur non tronquée, ce qui permet à l'appelant de détecter une troncature en
la comparant à la capacité disponible.

### `ft_split`

Le `Vec<String>` possède toutes ses sous-chaînes. Il n'y a ni tableau terminé
par `NULL`, ni libération manuelle de chaque élément. Comme dans la libft, les
séparateurs consécutifs ne produisent pas de champs vides.

### `ft_strmapi` et `ft_striteri`

Les callbacks reçoivent des `char`. La version Rust accepte une transformation
qui modifie le nombre d'octets UTF-8, par exemple `'b'` vers `'é'`.
`ft_striteri` construit un résultat puis remplace la chaîne d'origine.

## 5. Conversions

`ft_atoi` ignore les espaces ASCII initiaux, accepte un seul signe, puis lit les
chiffres jusqu'au premier caractère incompatible. Les différences avec le C sont
volontaires :

- aucun chiffre : `Err(ErreurConversion::AucunChiffre)` ;
- valeur hors `i32` : `Err(ErreurConversion::Depassement)` ;
- suffixe non numérique : ignoré après les chiffres déjà lus.

`ft_itoa` utilise `i32::unsigned_abs`. Cette opération représente correctement
la valeur absolue de `i32::MIN`, qui ne tiendrait pas dans un `i32` positif.

## 6. Écriture

`write_all` garantit que tout le tampon est écrit ou qu'une erreur est retournée.
Les fonctions propagent `io::Result<()>` avec `?` au lieu d'ignorer l'échec de
`write`. Un `Vec<u8>` sert de sortie dans les tests, ce qui évite de modifier le
terminal ou un fichier réel.

## 7. Listes chaînées

```rust
pub struct Noeud<T> {
    pub contenu: T,
    pub suivant: Liste<T>,
}

pub type Liste<T> = Option<Box<Noeud<T>>>;
```

- `Box` possède un nœud alloué sur le tas ;
- `Option` distingue un lien valide d'une fin de liste ;
- `liste.take()` remplace temporairement un lien par `None` et permet de déplacer
  le nœud sans le copier ;
- `ft_lstclear` consomme les nœuds un par un et remet la tête à `None` ;
- `ft_lstmap` ne modifie pas la source et possède entièrement son résultat.

Les callbacks `del` de `ft_lstdelone` et `ft_lstclear` restent disponibles pour
effectuer une action sur chaque contenu. La mémoire du nœud elle-même est gérée
par Rust.

## 8. Questions à savoir expliquer

1. **Pourquoi une slice est-elle plus sûre qu'un pointeur ?**
   Elle associe une adresse et une longueur, et son emprunt est vérifié par le
   compilateur.
2. **Pourquoi `Option` plutôt que `NULL` ?**
   Le type impose de considérer l'absence de résultat et évite le déréférencement
   d'un pointeur nul.
3. **Pourquoi `i32::MIN` est-il un cas particulier ?**
   Son opposé positif dépasse `i32::MAX` ; `unsigned_abs` évite ce dépassement.
4. **Pourquoi `memmove` accepte-t-il le chevauchement, mais pas `memcpy` ?**
   `memmove` définit un ordre de copie logique qui préserve les octets sources ;
   `memcpy` exige des zones indépendantes.
5. **Pourquoi n'y a-t-il pas de `free` ?**
   La possession détermine la durée de vie ; le compilateur insère les appels de
   destruction nécessaires.
6. **Pourquoi les index UTF-8 sont-ils en octets ?**
   Une `str` est stockée comme une séquence d'octets UTF-8. Une tranche doit
   commencer et finir sur des limites de caractères valides.

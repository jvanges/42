#![forbid(unsafe_code)]
#![warn(missing_docs)]

//! Une réimplémentation de la **libft** en Rust sûr.
//!
//! Les noms d'origine sont conservés pour faciliter la comparaison avec le
//! projet C. Les signatures utilisent toutefois les types propres à Rust :
//! slices, `String`, `Option`, `Result` et listes génériques.
//!
//! ```
//! use libft_rust::{ft_itoa, ft_split, ft_strjoin};
//!
//! assert_eq!(ft_strjoin("Bonjour, ", "Rust !"), "Bonjour, Rust !");
//! assert_eq!(ft_split("un,deux,,trois", ','), ["un", "deux", "trois"]);
//! assert_eq!(ft_itoa(-42), "-42");
//! ```

pub mod caracteres;
pub mod chaines;
pub mod conversion;
pub mod ecriture;
pub mod liste;
pub mod memoire;

pub use caracteres::*;
pub use chaines::*;
pub use conversion::*;
pub use ecriture::*;
pub use liste::*;
pub use memoire::*;

//! Opérations sur des blocs d'octets.
//!
//! Les slices remplacent les pointeurs bruts. Les tailles invalides sont
//! signalées par [`ErreurMemoire`] au lieu de provoquer un accès hors limites.

use std::error::Error;
use std::fmt;
use std::ops::Range;

/// Erreur produite par une opération mémoire impossible.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum ErreurMemoire {
    /// La destination ou l'une des slices est trop petite.
    TailleInsuffisante {
        /// Nombre d'octets nécessaires.
        requise: usize,
        /// Nombre d'octets réellement disponibles.
        disponible: usize,
    },
    /// Une plage source ou destination sort du tampon.
    PlageInvalide,
    /// La multiplication des dimensions dépasse `usize::MAX`.
    DepassementTaille,
    /// L'allocateur n'a pas pu réserver la mémoire demandée.
    AllocationEchouee,
}

impl fmt::Display for ErreurMemoire {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::TailleInsuffisante {
                requise,
                disponible,
            } => write!(
                f,
                "taille insuffisante : {requise} octets requis, {disponible} disponibles"
            ),
            Self::PlageInvalide => write!(f, "la plage demandée sort du tampon"),
            Self::DepassementTaille => write!(f, "la taille demandée dépasse usize::MAX"),
            Self::AllocationEchouee => write!(f, "l'allocation mémoire a échoué"),
        }
    }
}

impl Error for ErreurMemoire {}

/// Remplit tout `tampon` avec `valeur`.
pub fn ft_memset(tampon: &mut [u8], valeur: u8) {
    tampon.fill(valeur);
}

/// Met tous les octets de `tampon` à zéro.
pub fn ft_bzero(tampon: &mut [u8]) {
    ft_memset(tampon, 0);
}

/// Copie toute `source` au début de `destination`.
///
/// Les deux slices ne peuvent pas se chevaucher en Rust sûr. Pour une copie
/// avec chevauchement, utiliser [`ft_memmove`].
pub fn ft_memcpy(destination: &mut [u8], source: &[u8]) -> Result<(), ErreurMemoire> {
    if destination.len() < source.len() {
        return Err(ErreurMemoire::TailleInsuffisante {
            requise: source.len(),
            disponible: destination.len(),
        });
    }
    destination[..source.len()].copy_from_slice(source);
    Ok(())
}

/// Copie une plage à l'intérieur d'un même tampon, même en cas de chevauchement.
///
/// `source` désigne les octets à copier et `destination` leur nouvel index de
/// départ. La sémantique est celle de `memmove`, sans pointeur brut.
pub fn ft_memmove(
    tampon: &mut [u8],
    source: Range<usize>,
    destination: usize,
) -> Result<(), ErreurMemoire> {
    if source.start > source.end || source.end > tampon.len() {
        return Err(ErreurMemoire::PlageInvalide);
    }
    let fin_destination = destination
        .checked_add(source.end - source.start)
        .ok_or(ErreurMemoire::PlageInvalide)?;
    if fin_destination > tampon.len() {
        return Err(ErreurMemoire::PlageInvalide);
    }
    tampon.copy_within(source, destination);
    Ok(())
}

/// Recherche `valeur` et retourne l'index de sa première occurrence.
pub fn ft_memchr(tampon: &[u8], valeur: u8) -> Option<usize> {
    tampon.iter().position(|&octet| octet == valeur)
}

/// Compare les `n` premiers octets de deux slices.
///
/// Retourne une valeur négative, nulle ou positive comme `memcmp`. Une erreur
/// est retournée si `n` dépasse la longueur de l'une des slices.
pub fn ft_memcmp(premier: &[u8], second: &[u8], n: usize) -> Result<i32, ErreurMemoire> {
    let disponible = premier.len().min(second.len());
    if n > disponible {
        return Err(ErreurMemoire::TailleInsuffisante {
            requise: n,
            disponible,
        });
    }
    for (&a, &b) in premier[..n].iter().zip(&second[..n]) {
        if a != b {
            return Ok(i32::from(a) - i32::from(b));
        }
    }
    Ok(0)
}

/// Alloue `nmemb * taille` octets initialisés à zéro.
///
/// Le dépassement de capacité et l'échec de réservation sont détectés. Un
/// résultat de taille nulle est simplement représenté par un `Vec` vide.
pub fn ft_calloc(nmemb: usize, taille: usize) -> Result<Vec<u8>, ErreurMemoire> {
    let total = nmemb
        .checked_mul(taille)
        .ok_or(ErreurMemoire::DepassementTaille)?;
    let mut tampon = Vec::new();
    tampon
        .try_reserve_exact(total)
        .map_err(|_| ErreurMemoire::AllocationEchouee)?;
    tampon.resize(total, 0);
    Ok(tampon)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn remplit_et_remise_a_zero() {
        let mut tampon = [1, 2, 3, 4];
        ft_memset(&mut tampon, 0xff);
        assert_eq!(tampon, [0xff; 4]);
        ft_bzero(&mut tampon);
        assert_eq!(tampon, [0; 4]);
    }

    #[test]
    fn copie_sans_chevauchement() {
        let mut destination = [0; 6];
        ft_memcpy(&mut destination, b"Rust").unwrap();
        assert_eq!(&destination, b"Rust\0\0");
        assert_eq!(
            ft_memcpy(&mut [0; 2], b"abc"),
            Err(ErreurMemoire::TailleInsuffisante {
                requise: 3,
                disponible: 2,
            })
        );
    }

    #[test]
    fn deplace_vers_la_droite_et_la_gauche() {
        let mut tampon = *b"abcdef";
        ft_memmove(&mut tampon, 0..4, 2).unwrap();
        assert_eq!(&tampon, b"ababcd");
        ft_memmove(&mut tampon, 2..6, 0).unwrap();
        assert_eq!(&tampon, b"abcdcd");
        assert_eq!(
            ft_memmove(&mut tampon, 0..4, 4),
            Err(ErreurMemoire::PlageInvalide)
        );
    }

    #[test]
    fn recherche_et_compare_des_octets() {
        assert_eq!(ft_memchr(b"bonjour", b'j'), Some(3));
        assert_eq!(ft_memchr(b"bonjour", b'z'), None);
        assert_eq!(ft_memcmp(b"abc", b"abc", 3), Ok(0));
        assert!(ft_memcmp(b"abd", b"abc", 3).unwrap() > 0);
        assert!(ft_memcmp(b"abc", b"abd", 3).unwrap() < 0);
        assert!(ft_memcmp(b"a", b"a", 2).is_err());
    }

    #[test]
    fn alloue_des_octets_nuls() {
        assert_eq!(ft_calloc(3, 2).unwrap(), vec![0; 6]);
        assert!(ft_calloc(0, 10).unwrap().is_empty());
        assert_eq!(
            ft_calloc(usize::MAX, 2),
            Err(ErreurMemoire::DepassementTaille)
        );
    }
}

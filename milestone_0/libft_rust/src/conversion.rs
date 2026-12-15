//! Conversion entre chaînes et entiers signés sur 32 bits.

use std::error::Error;
use std::fmt;

/// Erreur de conversion d'une chaîne en `i32`.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ErreurConversion {
    /// Aucun chiffre ne suit les espaces et le signe éventuel.
    AucunChiffre,
    /// La valeur ne peut pas être représentée par un `i32`.
    Depassement,
}

impl fmt::Display for ErreurConversion {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::AucunChiffre => write!(f, "la chaîne ne commence par aucun nombre"),
            Self::Depassement => write!(f, "le nombre dépasse les limites d'un i32"),
        }
    }
}

impl Error for ErreurConversion {}

/// Convertit le préfixe numérique de `texte` en `i32`.
///
/// Les espaces ASCII initiaux (`' '` et `'\t'` à `'\r'`) et un signe sont
/// acceptés. La lecture s'arrête au premier caractère non numérique. À la
/// différence du `atoi` C, une absence de chiffres ou un dépassement est
/// signalé explicitement au lieu de produire un comportement indéfini.
pub fn ft_atoi(texte: &str) -> Result<i32, ErreurConversion> {
    let octets = texte.as_bytes();
    let mut index = 0;
    while index < octets.len()
        && (octets[index] == b' ' || (b'\t'..=b'\r').contains(&octets[index]))
    {
        index += 1;
    }

    let negatif = match octets.get(index) {
        Some(b'-') => {
            index += 1;
            true
        }
        Some(b'+') => {
            index += 1;
            false
        }
        _ => false,
    };

    let debut_chiffres = index;
    let limite = if negatif {
        i64::from(i32::MAX) + 1
    } else {
        i64::from(i32::MAX)
    };
    let mut valeur = 0_i64;
    while let Some(&octet) = octets.get(index) {
        if !octet.is_ascii_digit() {
            break;
        }
        let chiffre = i64::from(octet - b'0');
        if valeur > (limite - chiffre) / 10 {
            return Err(ErreurConversion::Depassement);
        }
        valeur = valeur * 10 + chiffre;
        index += 1;
    }

    if index == debut_chiffres {
        return Err(ErreurConversion::AucunChiffre);
    }
    if negatif {
        if valeur == i64::from(i32::MAX) + 1 {
            Ok(i32::MIN)
        } else {
            Ok(-(valeur as i32))
        }
    } else {
        Ok(valeur as i32)
    }
}

/// Convertit un `i32` en sa représentation décimale.
///
/// L'algorithme utilise la valeur absolue non signée afin de traiter
/// `i32::MIN` sans dépassement.
pub fn ft_itoa(n: i32) -> String {
    if n == 0 {
        return String::from("0");
    }

    let negatif = n < 0;
    let mut reste = n.unsigned_abs();
    let mut octets = Vec::with_capacity(11);
    while reste != 0 {
        octets.push(b'0' + (reste % 10) as u8);
        reste /= 10;
    }
    if negatif {
        octets.push(b'-');
    }
    octets.reverse();
    String::from_utf8(octets).expect("les chiffres et le signe sont toujours de l'UTF-8 valide")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn analyse_les_prefixes_numeriques() {
        assert_eq!(ft_atoi("42"), Ok(42));
        assert_eq!(ft_atoi(" \t\r\n-42abc"), Ok(-42));
        assert_eq!(ft_atoi("+0"), Ok(0));
        assert_eq!(ft_atoi("  +7"), Ok(7));
        assert_eq!(ft_atoi("abc"), Err(ErreurConversion::AucunChiffre));
        assert_eq!(ft_atoi("-"), Err(ErreurConversion::AucunChiffre));
        assert_eq!(ft_atoi(""), Err(ErreurConversion::AucunChiffre));
    }

    #[test]
    fn detecte_les_limites_de_i32() {
        assert_eq!(ft_atoi("2147483647"), Ok(i32::MAX));
        assert_eq!(ft_atoi("-2147483648"), Ok(i32::MIN));
        assert_eq!(ft_atoi("2147483648"), Err(ErreurConversion::Depassement));
        assert_eq!(ft_atoi("-2147483649"), Err(ErreurConversion::Depassement));
        assert_eq!(
            ft_atoi("999999999999999999999999"),
            Err(ErreurConversion::Depassement)
        );
    }

    #[test]
    fn convertit_tous_les_cas_en_decimal() {
        assert_eq!(ft_itoa(0), "0");
        assert_eq!(ft_itoa(42), "42");
        assert_eq!(ft_itoa(-42), "-42");
        assert_eq!(ft_itoa(i32::MAX), "2147483647");
        assert_eq!(ft_itoa(i32::MIN), "-2147483648");
    }
}

//! Classification et conversion des caractères ASCII.
//!
//! Contrairement aux méthodes Unicode de `char`, ces fonctions reproduisent
//! volontairement le comportement ASCII de la libft.

/// Indique si `c` est une lettre ASCII.
pub fn ft_isalpha(c: char) -> bool {
    c.is_ascii_alphabetic()
}

/// Indique si `c` est un chiffre décimal ASCII.
pub fn ft_isdigit(c: char) -> bool {
    c.is_ascii_digit()
}

/// Indique si `c` est une lettre ou un chiffre ASCII.
pub fn ft_isalnum(c: char) -> bool {
    c.is_ascii_alphanumeric()
}

/// Indique si `c` appartient à la table ASCII (`U+0000` à `U+007F`).
pub fn ft_isascii(c: char) -> bool {
    c.is_ascii()
}

/// Indique si `c` est un caractère ASCII affichable, espace compris.
pub fn ft_isprint(c: char) -> bool {
    matches!(c, ' '..='~')
}

/// Convertit une lettre ASCII minuscule en majuscule.
///
/// Tout autre caractère est retourné sans modification.
pub fn ft_toupper(c: char) -> char {
    c.to_ascii_uppercase()
}

/// Convertit une lettre ASCII majuscule en minuscule.
///
/// Tout autre caractère est retourné sans modification.
pub fn ft_tolower(c: char) -> char {
    c.to_ascii_lowercase()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn classe_les_caracteres_ascii() {
        assert!(ft_isalpha('a'));
        assert!(ft_isalpha('Z'));
        assert!(!ft_isalpha('é'));
        assert!(ft_isdigit('0'));
        assert!(!ft_isdigit('²'));
        assert!(ft_isalnum('7'));
        assert!(!ft_isalnum('-'));
        assert!(ft_isascii('\0'));
        assert!(!ft_isascii('ç'));
    }

    #[test]
    fn verifie_les_caracteres_affichables() {
        assert!(ft_isprint(' '));
        assert!(ft_isprint('~'));
        assert!(!ft_isprint('\n'));
        assert!(!ft_isprint('\u{7f}'));
    }

    #[test]
    fn change_uniquement_la_casse_ascii() {
        assert_eq!(ft_toupper('a'), 'A');
        assert_eq!(ft_toupper('é'), 'é');
        assert_eq!(ft_tolower('Z'), 'z');
        assert_eq!(ft_tolower('É'), 'É');
    }
}

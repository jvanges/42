//! Écriture de caractères, chaînes et nombres.
//!
//! Le paramètre `fd` est un [`Write`] : fichier, sortie standard, socket ou
//! simple `Vec<u8>`. Les erreurs d'entrée-sortie sont retournées à l'appelant.

use std::io::{self, Write};

use crate::ft_itoa;

/// Écrit un caractère Unicode dans `fd`.
pub fn ft_putchar_fd<W>(c: char, fd: &mut W) -> io::Result<()>
where
    W: Write + ?Sized,
{
    let mut tampon = [0; 4];
    fd.write_all(c.encode_utf8(&mut tampon).as_bytes())
}

/// Écrit une chaîne complète dans `fd`.
pub fn ft_putstr_fd<W>(s: &str, fd: &mut W) -> io::Result<()>
where
    W: Write + ?Sized,
{
    fd.write_all(s.as_bytes())
}

/// Écrit une chaîne suivie d'un saut de ligne dans `fd`.
pub fn ft_putendl_fd<W>(s: &str, fd: &mut W) -> io::Result<()>
where
    W: Write + ?Sized,
{
    ft_putstr_fd(s, fd)?;
    fd.write_all(b"\n")
}

/// Écrit la représentation décimale d'un `i32` dans `fd`.
pub fn ft_putnbr_fd<W>(n: i32, fd: &mut W) -> io::Result<()>
where
    W: Write + ?Sized,
{
    ft_putstr_fd(&ft_itoa(n), fd)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn ecrit_dans_un_tampon() {
        let mut sortie = Vec::new();
        ft_putchar_fd('é', &mut sortie).unwrap();
        ft_putstr_fd(" Rust", &mut sortie).unwrap();
        ft_putendl_fd(" !", &mut sortie).unwrap();
        ft_putnbr_fd(i32::MIN, &mut sortie).unwrap();
        assert_eq!(String::from_utf8(sortie).unwrap(), "é Rust !\n-2147483648");
    }

    #[test]
    fn transmet_les_erreurs_decriture() {
        struct SortieEnPanne;

        impl Write for SortieEnPanne {
            fn write(&mut self, _buf: &[u8]) -> io::Result<usize> {
                Err(io::Error::other("panne simulée"))
            }

            fn flush(&mut self) -> io::Result<()> {
                Ok(())
            }
        }

        assert!(ft_putstr_fd("test", &mut SortieEnPanne).is_err());
    }
}

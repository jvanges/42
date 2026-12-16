#![forbid(unsafe_code)]
//! Réimplémentation Rust du projet Get Next Line de 42.
//!
//! [`GetNextLine`] lit une source ligne par ligne sans perdre les octets déjà
//! lus après un retour à la ligne. Chaque instance possède son propre état :
//! plusieurs fichiers peuvent donc être lus en alternance.

use std::io::{self, Read};

/// Taille de lecture utilisée par [`GetNextLine::new`].
pub const DEFAULT_BUFFER_SIZE: usize = 42;

/// Lecteur de lignes conservant les données excédentaires entre les appels.
///
/// Les lignes renvoyées contiennent leur `\n` final, sauf la dernière ligne
/// d'une source qui ne se termine pas par ce caractère. La source doit contenir
/// du texte UTF-8 valide.
#[derive(Debug)]
pub struct GetNextLine<R> {
    reader: R,
    stash: Vec<u8>,
    buffer_size: usize,
    eof: bool,
}

impl<R: Read> GetNextLine<R> {
    /// Crée un lecteur avec une taille de bloc de 42 octets.
    pub fn new(reader: R) -> Self {
        Self {
            reader,
            stash: Vec::new(),
            buffer_size: DEFAULT_BUFFER_SIZE,
            eof: false,
        }
    }

    /// Crée un lecteur avec une taille de bloc personnalisée.
    ///
    /// Renvoie une erreur si `buffer_size` vaut zéro.
    pub fn with_buffer_size(reader: R, buffer_size: usize) -> io::Result<Self> {
        if buffer_size == 0 {
            return Err(io::Error::new(
                io::ErrorKind::InvalidInput,
                "la taille du tampon doit être supérieure à zéro",
            ));
        }
        Ok(Self {
            reader,
            stash: Vec::new(),
            buffer_size,
            eof: false,
        })
    }

    /// Renvoie la ligne suivante, ou `None` lorsqu'il ne reste rien à lire.
    ///
    /// Les erreurs de lecture et les textes qui ne sont pas en UTF-8 sont
    /// signalés par `Err`. Après une erreur de lecture, l'état est réinitialisé
    /// et les appels suivants renvoient `None`.
    pub fn get_next_line(&mut self) -> io::Result<Option<String>> {
        let mut buffer = Vec::new();

        loop {
            if let Some(index) = self.stash.iter().position(|byte| *byte == b'\n') {
                return self.take_line(index + 1).map(Some);
            }

            if self.eof {
                if self.stash.is_empty() {
                    return Ok(None);
                }
                let line_length = self.stash.len();
                return self.take_line(line_length).map(Some);
            }

            // Une seule allocation de tampon, même si la ligne exige plusieurs
            // appels à read(). Le tampon n'est créé que si une lecture est utile.
            if buffer.is_empty() {
                buffer.resize(self.buffer_size, 0);
            }

            match self.reader.read(&mut buffer) {
                Ok(0) => self.eof = true,
                Ok(bytes_read) => self.stash.extend_from_slice(&buffer[..bytes_read]),
                Err(error) if error.kind() == io::ErrorKind::Interrupted => continue,
                Err(error) => {
                    self.stash.clear();
                    self.eof = true;
                    return Err(error);
                }
            }
        }
    }

    /// Reprend possession de la source encapsulée.
    pub fn into_inner(self) -> R {
        self.reader
    }

    /// Extrait une ligne tout en conservant les octets suivants dans `stash`.
    fn take_line(&mut self, line_length: usize) -> io::Result<String> {
        let remainder = self.stash.split_off(line_length);
        let line = std::mem::replace(&mut self.stash, remainder);
        String::from_utf8(line).map_err(|error| io::Error::new(io::ErrorKind::InvalidData, error))
    }
}

impl<R: Read> Iterator for GetNextLine<R> {
    type Item = io::Result<String>;

    fn next(&mut self) -> Option<Self::Item> {
        self.get_next_line().transpose()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    #[test]
    fn renvoie_none_pour_une_source_vide() -> io::Result<()> {
        let mut lines = GetNextLine::new(Cursor::new(""));
        assert_eq!(lines.get_next_line()?, None);
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn conserve_le_retour_a_la_ligne() -> io::Result<()> {
        let mut lines = GetNextLine::new(Cursor::new("première\ndeuxième\n"));
        assert_eq!(lines.get_next_line()?, Some("première\n".into()));
        assert_eq!(lines.get_next_line()?, Some("deuxième\n".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn renvoie_la_derniere_ligne_sans_retour() -> io::Result<()> {
        let mut lines = GetNextLine::new(Cursor::new("avec\nsans"));
        assert_eq!(lines.get_next_line()?, Some("avec\n".into()));
        assert_eq!(lines.get_next_line()?, Some("sans".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn accepte_les_lignes_vides() -> io::Result<()> {
        let mut lines = GetNextLine::new(Cursor::new("\n\n"));
        assert_eq!(lines.get_next_line()?, Some("\n".into()));
        assert_eq!(lines.get_next_line()?, Some("\n".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn lit_une_ligne_plus_longue_que_le_tampon() -> io::Result<()> {
        let long_line = "a".repeat(5_000);
        let input = format!("{long_line}\nfin");
        let mut lines = GetNextLine::with_buffer_size(Cursor::new(input), 7)?;
        assert_eq!(lines.get_next_line()?, Some(format!("{long_line}\n")));
        assert_eq!(lines.get_next_line()?, Some("fin".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn accepte_un_tampon_d_un_octet_et_l_utf8() -> io::Result<()> {
        let mut lines = GetNextLine::with_buffer_size(Cursor::new("é\n🦀"), 1)?;
        assert_eq!(lines.get_next_line()?, Some("é\n".into()));
        assert_eq!(lines.get_next_line()?, Some("🦀".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn accepte_un_tampon_plus_grand_que_la_source() -> io::Result<()> {
        let mut lines = GetNextLine::with_buffer_size(Cursor::new("court\n"), 9_999)?;
        assert_eq!(lines.get_next_line()?, Some("court\n".into()));
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    #[test]
    fn refuse_un_tampon_nul() {
        let result = GetNextLine::with_buffer_size(Cursor::new("texte"), 0);
        assert_eq!(result.unwrap_err().kind(), io::ErrorKind::InvalidInput);
    }

    #[test]
    fn ne_lit_pas_au_dela_du_premier_bloc_utile() -> io::Result<()> {
        let cursor = Cursor::new("un\ndeux\ntrois\n");
        let mut lines = GetNextLine::with_buffer_size(cursor, 4)?;
        assert_eq!(lines.get_next_line()?, Some("un\n".into()));
        assert_eq!(lines.into_inner().position(), 4);
        Ok(())
    }

    #[test]
    fn conserve_les_donnees_lues_en_trop() -> io::Result<()> {
        let mut lines = GetNextLine::with_buffer_size(Cursor::new("un\ndeux\ntrois"), 20)?;
        assert_eq!(lines.get_next_line()?, Some("un\n".into()));
        assert_eq!(lines.get_next_line()?, Some("deux\n".into()));
        assert_eq!(lines.get_next_line()?, Some("trois".into()));
        Ok(())
    }

    #[test]
    fn alterne_plusieurs_sources_sans_melanger_leurs_etats() -> io::Result<()> {
        let mut first = GetNextLine::new(Cursor::new("A1\nA2\n"));
        let mut second = GetNextLine::new(Cursor::new("B1\nB2\n"));
        assert_eq!(first.get_next_line()?, Some("A1\n".into()));
        assert_eq!(second.get_next_line()?, Some("B1\n".into()));
        assert_eq!(first.get_next_line()?, Some("A2\n".into()));
        assert_eq!(second.get_next_line()?, Some("B2\n".into()));
        Ok(())
    }

    #[test]
    fn fonctionne_aussi_comme_iterateur() {
        let lines: Vec<String> = GetNextLine::new(Cursor::new("un\ndeux"))
            .collect::<io::Result<_>>()
            .unwrap();
        assert_eq!(lines, ["un\n", "deux"]);
    }

    #[test]
    fn signale_un_texte_non_utf8() -> io::Result<()> {
        let mut lines = GetNextLine::new(Cursor::new(vec![0xff, b'\n']));
        let error = lines.get_next_line().unwrap_err();
        assert_eq!(error.kind(), io::ErrorKind::InvalidData);
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    struct FailingReader;

    impl Read for FailingReader {
        fn read(&mut self, _buffer: &mut [u8]) -> io::Result<usize> {
            Err(io::Error::other("erreur de lecture volontaire"))
        }
    }

    #[test]
    fn propage_une_erreur_de_lecture() -> io::Result<()> {
        let mut lines = GetNextLine::new(FailingReader);
        let error = lines.get_next_line().unwrap_err();
        assert_eq!(error.kind(), io::ErrorKind::Other);
        assert_eq!(lines.get_next_line()?, None);
        Ok(())
    }

    struct InterruptedReader {
        input: Cursor<&'static str>,
        interrupted: bool,
    }

    impl Read for InterruptedReader {
        fn read(&mut self, buffer: &mut [u8]) -> io::Result<usize> {
            if !self.interrupted {
                self.interrupted = true;
                return Err(io::Error::new(
                    io::ErrorKind::Interrupted,
                    "interruption volontaire",
                ));
            }
            self.input.read(buffer)
        }
    }

    #[test]
    fn reessaie_apres_une_interruption() -> io::Result<()> {
        let reader = InterruptedReader {
            input: Cursor::new("ligne\n"),
            interrupted: false,
        };
        let mut lines = GetNextLine::new(reader);
        assert_eq!(lines.get_next_line()?, Some("ligne\n".into()));
        Ok(())
    }
}

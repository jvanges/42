use crate::environment::Environnement;
use crate::{executor, lexer, parser, signals};
use rustyline::error::ReadlineError;
use rustyline::{Cmd, DefaultEditor, KeyEvent};
use std::io::Write;

pub enum Lecture {
    Ligne(String),
    FinFichier,
    Interrompu,
    Erreur(String),
}

pub struct Shell {
    pub env: Environnement,
    pub dernier_code: i32,
    pub sortie_demandee: Option<i32>,
    pub interactif: bool,
    editeur: Option<DefaultEditor>,
}

impl Shell {
    pub fn new(interactif: bool) -> Result<Self, String> {
        let editeur = if interactif {
            let mut editeur = DefaultEditor::new().map_err(|e| e.to_string())?;
            // Rustyline associe sinon VQUIT à une interruption, comme ctrl-C.
            editeur.bind_sequence(KeyEvent::ctrl('\\'), Cmd::Noop);
            Some(editeur)
        } else {
            None
        };
        let mut env = Environnement::depuis_processus();
        // Un PWD hérité peut être obsolète ou volontairement incorrect.
        if let Ok(chemin) = std::env::current_dir() {
            env.definir("PWD".into(), chemin.to_string_lossy().into_owned());
        }
        Ok(Self {
            env,
            dernier_code: 0,
            sortie_demandee: None,
            interactif,
            editeur,
        })
    }

    pub fn executer(&mut self) -> i32 {
        let code = if self.interactif {
            self.boucle_interactive()
        } else {
            self.boucle_flux()
        };
        code.clamp(0, 255)
    }

    fn boucle_interactive(&mut self) -> i32 {
        loop {
            match self.lire_depuis_terminal("minishell> ") {
                Lecture::Ligne(ligne) => {
                    if !ligne.trim().is_empty() {
                        if let Some(editeur) = self.editeur.as_mut() {
                            let _ = editeur.add_history_entry(ligne.as_str());
                        }
                        self.executer_ligne(&ligne);
                    }
                    if let Some(code) = self.sortie_demandee {
                        println!("exit");
                        let _ = std::io::stdout().flush();
                        return code;
                    }
                }
                Lecture::Interrompu => {
                    // Rustyline a déjà placé le curseur sur une nouvelle ligne.
                    self.dernier_code = 130;
                }
                Lecture::FinFichier => {
                    println!("exit");
                    return self.dernier_code;
                }
                Lecture::Erreur(erreur) => {
                    eprintln!("minishell : erreur de lecture : {erreur}");
                    return 1;
                }
            }
        }
    }

    fn boucle_flux(&mut self) -> i32 {
        loop {
            match lire_ligne_descripteur() {
                Lecture::Ligne(ligne) => {
                    self.executer_ligne(&ligne);
                    if let Some(code) = self.sortie_demandee {
                        return code;
                    }
                }
                Lecture::FinFichier => return self.dernier_code,
                Lecture::Interrompu => self.dernier_code = 130,
                Lecture::Erreur(erreur) => {
                    eprintln!("minishell : erreur de lecture : {erreur}");
                    return 1;
                }
            }
        }
    }

    fn executer_ligne(&mut self, ligne: &str) {
        if ligne.trim().is_empty() {
            return;
        }
        match lexer::analyser(ligne)
            .and_then(parser::analyser)
            .map_err(|erreur| format!("erreur de syntaxe : {erreur}"))
        {
            Ok(expression) => self.dernier_code = executor::executer_expression(self, &expression),
            Err(erreur) => {
                eprintln!("minishell : {erreur}");
                self.dernier_code = 2;
            }
        }
    }

    pub fn lire_ligne_heredoc(&mut self) -> Lecture {
        if self.interactif {
            self.lire_depuis_terminal("> ")
        } else {
            lire_ligne_descripteur()
        }
    }

    fn lire_depuis_terminal(&mut self, invite: &str) -> Lecture {
        let resultat = self
            .editeur
            .as_mut()
            .expect("l’éditeur interactif existe")
            .readline(invite);
        match resultat {
            Ok(ligne) => Lecture::Ligne(ligne),
            Err(ReadlineError::Interrupted) => {
                signals::prendre();
                Lecture::Interrompu
            }
            Err(ReadlineError::Eof) => Lecture::FinFichier,
            Err(erreur) => {
                if signals::prendre() == libc::SIGINT {
                    Lecture::Interrompu
                } else {
                    Lecture::Erreur(erreur.to_string())
                }
            }
        }
    }
}

/// Lit exactement une ligne sur l’entrée standard, sans lecture anticipée qui
/// pourrait voler des données à une commande fille.
fn lire_ligne_descripteur() -> Lecture {
    let mut octets = Vec::new();
    let mut tampon = [0_u8; 1];
    loop {
        let lu =
            unsafe { libc::read(libc::STDIN_FILENO, tampon.as_mut_ptr().cast(), tampon.len()) };
        if lu == 1 {
            if tampon[0] == b'\n' {
                break;
            }
            octets.push(tampon[0]);
            continue;
        }
        if lu == 0 {
            if octets.is_empty() {
                return Lecture::FinFichier;
            }
            break;
        }
        let erreur = std::io::Error::last_os_error();
        if erreur.kind() == std::io::ErrorKind::Interrupted {
            if signals::prendre() == libc::SIGINT {
                return Lecture::Interrompu;
            }
            continue;
        }
        return Lecture::Erreur(erreur.to_string());
    }
    Lecture::Ligne(String::from_utf8_lossy(&octets).into_owned())
}

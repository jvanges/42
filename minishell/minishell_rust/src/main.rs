mod builtins;
mod environment;
mod executor;
mod expansion;
mod lexer;
mod parser;
mod shell;
mod signals;
mod syntax;

use shell::Shell;
use std::process::ExitCode;

fn main() -> ExitCode {
    let interactif = unsafe { libc::isatty(libc::STDIN_FILENO) } == 1;
    signals::installer();

    match Shell::new(interactif) {
        Ok(mut shell) => {
            let code = shell.executer();
            // Un retour de `main`, contrairement à `process::exit`, libère le Shell.
            ExitCode::from(code.clamp(0, 255) as u8)
        }
        Err(erreur) => {
            eprintln!("minishell : impossible d’initialiser le terminal : {erreur}");
            ExitCode::FAILURE
        }
    }
}

use std::env;
use std::io::{self, Read, Write};
use std::process::ExitCode;

fn main() -> ExitCode {
    let arguments = match unicode_arguments() {
        Ok(arguments) => arguments,
        Err(_) => return error(),
    };
    let values = match push_swap::parse::parse_checker(&arguments) {
        Ok(Some(values)) => values,
        Ok(None) => return ExitCode::SUCCESS,
        Err(_) => return error(),
    };

    let mut program = String::new();
    if io::stdin().lock().read_to_string(&mut program).is_err() {
        return error();
    }
    match push_swap::checker::check(&values, &program) {
        Ok(true) => answer(b"OK\n"),
        Ok(false) => answer(b"KO\n"),
        Err(_) => error(),
    }
}

fn unicode_arguments() -> Result<Vec<String>, ()> {
    env::args_os()
        .skip(1)
        .map(|argument| argument.into_string().map_err(|_| ()))
        .collect()
}

fn answer(answer: &[u8]) -> ExitCode {
    if io::stdout().lock().write_all(answer).is_err() {
        ExitCode::FAILURE
    } else {
        ExitCode::SUCCESS
    }
}

fn error() -> ExitCode {
    let _ = io::stderr().lock().write_all(b"Error\n");
    ExitCode::FAILURE
}

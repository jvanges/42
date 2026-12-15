use std::env;
use std::io::{self, Write};
use std::process::ExitCode;

fn main() -> ExitCode {
    let arguments = match unicode_arguments() {
        Ok(arguments) => arguments,
        Err(_) => return error(),
    };
    let config = match push_swap::parse::parse_push_swap(&arguments) {
        Ok(Some(config)) => config,
        Ok(None) => return ExitCode::SUCCESS,
        Err(_) => return error(),
    };

    let disorder = push_swap::disorder(&config.values);
    let result = push_swap::sort::sort(&config.values, config.strategy, disorder);
    let mut output = String::with_capacity(result.operations.len() * 4);
    for operation in result.operations.iter().copied() {
        output.push_str(operation.as_str());
        output.push('\n');
    }
    if io::stdout().lock().write_all(output.as_bytes()).is_err() {
        return ExitCode::FAILURE;
    }
    if config.bench {
        let report = push_swap::bench_report(disorder, &result, config.strategy);
        if io::stderr().lock().write_all(report.as_bytes()).is_err() {
            return ExitCode::FAILURE;
        }
    }
    ExitCode::SUCCESS
}

fn unicode_arguments() -> Result<Vec<String>, ()> {
    env::args_os()
        .skip(1)
        .map(|argument| argument.into_string().map_err(|_| ()))
        .collect()
}

fn error() -> ExitCode {
    let _ = io::stderr().lock().write_all(b"Error\n");
    ExitCode::FAILURE
}

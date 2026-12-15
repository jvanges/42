use crate::Error;
use std::collections::HashSet;

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum Strategy {
    Simple,
    Medium,
    Complex,
    Adaptive,
}

#[derive(Debug, Eq, PartialEq)]
pub struct Config {
    pub values: Vec<i32>,
    pub strategy: Strategy,
    pub bench: bool,
}

/// Analyse les arguments de `push_swap`. `None` signifie « aucun argument ».
pub fn parse_push_swap(arguments: &[String]) -> Result<Option<Config>, Error> {
    if arguments.is_empty() {
        return Ok(None);
    }

    let mut strategy = None;
    let mut bench = false;
    let mut values = Vec::new();

    for argument in arguments {
        let selected = match argument.as_str() {
            "--simple" => Some(Strategy::Simple),
            "--medium" => Some(Strategy::Medium),
            "--complex" => Some(Strategy::Complex),
            "--adaptive" => Some(Strategy::Adaptive),
            _ => None,
        };
        if let Some(selected) = selected {
            if strategy.replace(selected).is_some() {
                return Err(Error);
            }
            continue;
        }
        if argument == "--bench" {
            if bench {
                return Err(Error);
            }
            bench = true;
            continue;
        }
        if argument.starts_with("--") {
            return Err(Error);
        }
        parse_values_argument(argument, &mut values)?;
    }
    reject_duplicates(&values)?;
    Ok(Some(Config {
        values,
        strategy: strategy.unwrap_or(Strategy::Adaptive),
        bench,
    }))
}

/// Le checker n'accepte aucun drapeau et ne lit rien sans argument.
pub fn parse_checker(arguments: &[String]) -> Result<Option<Vec<i32>>, Error> {
    if arguments.is_empty() {
        return Ok(None);
    }
    let mut values = Vec::new();
    for argument in arguments {
        if argument.starts_with("--") {
            return Err(Error);
        }
        parse_values_argument(argument, &mut values)?;
    }
    reject_duplicates(&values)?;
    Ok(Some(values))
}

fn parse_values_argument(argument: &str, values: &mut Vec<i32>) -> Result<(), Error> {
    if argument.is_empty() || argument.trim().is_empty() {
        return Err(Error);
    }
    for token in argument.split_whitespace() {
        values.push(parse_integer(token)?);
    }
    Ok(())
}

fn parse_integer(token: &str) -> Result<i32, Error> {
    let digits = token.strip_prefix(['+', '-']).unwrap_or(token);
    if digits.is_empty() || !digits.bytes().all(|byte| byte.is_ascii_digit()) {
        return Err(Error);
    }
    token.parse::<i32>().map_err(|_| Error)
}

fn reject_duplicates(values: &[i32]) -> Result<(), Error> {
    let mut seen = HashSet::with_capacity(values.len());
    if values.iter().all(|value| seen.insert(*value)) {
        Ok(())
    } else {
        Err(Error)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn args(values: &[&str]) -> Vec<String> {
        values.iter().map(|value| (*value).to_owned()).collect()
    }

    #[test]
    fn analyse_les_entiers_et_les_drapeaux() {
        let config = parse_push_swap(&args(&["--bench", "--complex", "3", "-2", "+1"]))
            .unwrap()
            .unwrap();
        assert_eq!(config.values, [3, -2, 1]);
        assert_eq!(config.strategy, Strategy::Complex);
        assert!(config.bench);
    }

    #[test]
    fn accepte_aussi_les_listes_entre_guillemets() {
        let config = parse_push_swap(&args(&["4 67", "3 87 23"]))
            .unwrap()
            .unwrap();
        assert_eq!(config.values, [4, 67, 3, 87, 23]);
    }

    #[test]
    fn refuse_toutes_les_entrees_invalides() {
        let invalid = [
            vec![""],
            vec![" "],
            vec!["one"],
            vec!["1.0"],
            vec!["+"],
            vec!["-"],
            vec!["2147483648"],
            vec!["-2147483649"],
            vec!["1", "01"],
            vec!["--unknown"],
            vec!["--simple", "--medium", "1"],
            vec!["--bench", "--bench", "1"],
        ];
        for arguments in invalid {
            assert!(parse_push_swap(&args(&arguments)).is_err(), "{arguments:?}");
        }
    }

    #[test]
    fn accepte_les_limites_du_type_i32() {
        let config = parse_push_swap(&args(&["-2147483648", "2147483647"]))
            .unwrap()
            .unwrap();
        assert_eq!(config.values, [i32::MIN, i32::MAX]);
    }

    #[test]
    fn aucun_argument_ne_produit_aucune_configuration() {
        assert_eq!(parse_push_swap(&[]), Ok(None));
        assert_eq!(parse_checker(&[]), Ok(None));
    }
}

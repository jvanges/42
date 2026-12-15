use crate::model::{Operation, Stacks};
use crate::Error;

/// Exécute un programme Push_swap et indique si le résultat est valide.
/// Une dernière instruction non terminée par un saut de ligne est refusée.
pub fn check(values: &[i32], program: &str) -> Result<bool, Error> {
    if !program.is_empty() && !program.ends_with('\n') {
        return Err(Error);
    }

    let mut stacks = Stacks::new(values);
    for line in program.split_terminator('\n') {
        let operation = Operation::parse(line).ok_or(Error)?;
        stacks.apply(operation);
    }
    Ok(stacks.is_sorted())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn valide_lexemple_du_sujet() {
        assert_eq!(check(&[3, 2, 1, 0], "rra\npb\nsa\nrra\npa\n"), Ok(true));
        assert_eq!(check(&[3, 2, 1, 0], "sa\nrra\npb\n"), Ok(false));
    }

    #[test]
    fn refuse_les_instructions_mal_formees() {
        for program in ["invalid\n", "sa", "sa\n\n", "sa\r\n", " \n"] {
            assert_eq!(check(&[2, 1], program), Err(Error));
        }
    }

    #[test]
    fn exige_une_pile_b_vide() {
        assert_eq!(check(&[2, 1], "pb\nra\n"), Ok(false));
    }
}

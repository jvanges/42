pub mod checker;
pub mod model;
pub mod parse;
pub mod sort;

use parse::Strategy;

/// Erreur volontairement sans détail : l'interface impose uniquement `Error`.
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct Error;

/// Fraction de paires inversées, calculée avant toute opération.
pub fn disorder(values: &[i32]) -> f64 {
    if values.len() < 2 {
        return 0.0;
    }
    let mut mistakes = 0_u64;
    for index in 0..values.len() {
        for other in index + 1..values.len() {
            if values[index] > values[other] {
                mistakes += 1;
            }
        }
    }
    let total_pairs = values.len() * (values.len() - 1) / 2;
    mistakes as f64 / total_pairs as f64
}

/// Produit les métriques sur stderr sans polluer le flux d'opérations.
pub fn bench_report(disorder: f64, result: &sort::SortResult, selected: Strategy) -> String {
    use std::fmt::Write;

    let selector = match selected {
        Strategy::Simple => "--simple",
        Strategy::Medium => "--medium",
        Strategy::Complex => "--complex",
        Strategy::Adaptive => "--adaptive",
    };
    let mut report = String::new();
    writeln!(report, "[bench] Désordre : {:.2} %", disorder * 100.0).unwrap();
    writeln!(report, "[bench] Sélecteur : {selector}").unwrap();
    writeln!(report, "[bench] Stratégie : {}", result.strategy).unwrap();
    writeln!(report, "[bench] Complexité : {}", result.complexity).unwrap();
    writeln!(
        report,
        "[bench] Total : {} opérations",
        result.operations.len()
    )
    .unwrap();
    for (operation, count) in model::Operation::ALL.into_iter().zip(result.counts) {
        writeln!(report, "[bench] {operation} : {count}").unwrap();
    }
    report
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn mesure_le_desordre_comme_la_fraction_dinversions() {
        assert_eq!(disorder(&[]), 0.0);
        assert_eq!(disorder(&[1]), 0.0);
        assert_eq!(disorder(&[1, 2, 3, 4]), 0.0);
        assert_eq!(disorder(&[4, 3, 2, 1]), 1.0);
        assert_eq!(disorder(&[2, 1, 3, 4]), 1.0 / 6.0);
        assert_eq!(disorder(&[2, 3, 1]), 2.0 / 3.0);
    }
}

use push_swap::checker::check;
use push_swap::model::Operation;
use push_swap::parse::Strategy;
use push_swap::{disorder, sort::sort};

fn melange(size: i32, mut seed: u64) -> Vec<i32> {
    let mut values: Vec<i32> = (0..size).collect();
    for index in (1..values.len()).rev() {
        seed = seed
            .wrapping_mul(6_364_136_223_846_793_005)
            .wrapping_add(1_442_695_040_888_963_407);
        values.swap(index, (seed % (index as u64 + 1)) as usize);
    }
    values
}

fn program(operations: &[Operation]) -> String {
    operations
        .iter()
        .map(|operation| format!("{operation}\n"))
        .collect()
}

#[test]
fn les_strategies_trient_des_permutations_deterministes() {
    for size in [6, 7, 31, 100, 500] {
        for seed in [1, 42, u64::MAX] {
            let values = melange(size, seed);
            for strategy in [
                Strategy::Simple,
                Strategy::Medium,
                Strategy::Complex,
                Strategy::Adaptive,
            ] {
                let result = sort(&values, strategy, disorder(&values));
                assert_eq!(
                    check(&values, &program(&result.operations)),
                    Ok(true),
                    "taille {size}, graine {seed}, stratégie {strategy:?}"
                );
                assert_eq!(result.counts.iter().sum::<usize>(), result.operations.len());
            }
        }
    }
}

#[test]
fn les_extremes_i32_et_les_doublons_de_rang_sont_geres() {
    let values = [i32::MAX, 0, i32::MIN, 42, -1];
    for strategy in [
        Strategy::Simple,
        Strategy::Medium,
        Strategy::Complex,
        Strategy::Adaptive,
    ] {
        let result = sort(&values, strategy, disorder(&values));
        assert_eq!(check(&values, &program(&result.operations)), Ok(true));
    }
}

#[test]
fn le_regime_faiblement_desordonne_utilise_linsertion() {
    let values = [1, 2, 3, 5, 4, 6, 7, 9, 8, 10, 11, 12];
    let disorder = disorder(&values);
    assert!(disorder < 0.2);
    let result = sort(&values, Strategy::Adaptive, disorder);
    assert!(result.strategy.contains("insertion"));
    assert_eq!(result.complexity, "O(n²)");
    assert_eq!(check(&values, &program(&result.operations)), Ok(true));
}

#[test]
fn les_entrees_triees_ne_generent_rien() {
    let values: Vec<i32> = (0..500).collect();
    for strategy in [
        Strategy::Simple,
        Strategy::Medium,
        Strategy::Complex,
        Strategy::Adaptive,
    ] {
        assert!(sort(&values, strategy, 0.0).operations.is_empty());
    }
}

use crate::model::{Operation, Sorter};
use crate::parse::Strategy;

pub struct SortResult {
    pub operations: Vec<Operation>,
    pub counts: [usize; 11],
    pub strategy: &'static str,
    pub complexity: &'static str,
}

/// Compresse les valeurs en rangs, puis exécute la stratégie demandée.
pub fn sort(values: &[i32], selected: Strategy, disorder: f64) -> SortResult {
    let ranks = compress(values);
    let mut sorter = Sorter::new(&ranks);
    let (strategy, complexity) = strategy_info(selected, disorder);

    if !is_sorted(&sorter) {
        if values.len() <= 5 {
            sort_small(&mut sorter);
        } else {
            match effective_strategy(selected, disorder) {
                Strategy::Simple => sort_simple(&mut sorter),
                Strategy::Medium => sort_medium(&mut sorter),
                Strategy::Complex => sort_complex(&mut sorter),
                Strategy::Adaptive => sort_insertion(&mut sorter),
            }
        }
    }
    debug_assert!(sorter.stacks.is_sorted());
    SortResult {
        operations: sorter.operations,
        counts: sorter.counts,
        strategy,
        complexity,
    }
}

fn effective_strategy(selected: Strategy, disorder: f64) -> Strategy {
    if selected != Strategy::Adaptive {
        return selected;
    }
    if disorder < 0.2 {
        Strategy::Adaptive
    } else if disorder < 0.5 {
        Strategy::Medium
    } else {
        Strategy::Complex
    }
}

fn strategy_info(selected: Strategy, disorder: f64) -> (&'static str, &'static str) {
    match effective_strategy(selected, disorder) {
        Strategy::Simple => ("simple — tri par sélection", "O(n²)"),
        Strategy::Medium => ("medium — tri par paquets", "O(n√n)"),
        Strategy::Complex => ("complex — radix LSD sur les rangs", "O(n log n)"),
        Strategy::Adaptive => ("adaptive — tri par insertion (faible désordre)", "O(n²)"),
    }
}

fn compress(values: &[i32]) -> Vec<i32> {
    let mut sorted = values.to_vec();
    sorted.sort_unstable();
    values
        .iter()
        .map(|value| sorted.binary_search(value).unwrap() as i32)
        .collect()
}

fn is_sorted(sorter: &Sorter) -> bool {
    sorter.stacks.is_sorted()
}

#[derive(Clone, Copy)]
enum Side {
    A,
    B,
}

fn index_of_min(sorter: &Sorter, side: Side) -> usize {
    let stack = stack(sorter, side);
    stack
        .iter()
        .enumerate()
        .min_by_key(|(_, value)| *value)
        .map(|(index, _)| index)
        .unwrap()
}

fn index_of_max(sorter: &Sorter, side: Side) -> usize {
    let stack = stack(sorter, side);
    stack
        .iter()
        .enumerate()
        .max_by_key(|(_, value)| *value)
        .map(|(index, _)| index)
        .unwrap()
}

fn stack(sorter: &Sorter, side: Side) -> &std::collections::VecDeque<i32> {
    match side {
        Side::A => &sorter.stacks.a,
        Side::B => &sorter.stacks.b,
    }
}

fn rotate_to_top(sorter: &mut Sorter, side: Side, index: usize) {
    let len = stack(sorter, side).len();
    if len < 2 || index == 0 {
        return;
    }
    let (forward, backward) = match side {
        Side::A => (Operation::Ra, Operation::Rra),
        Side::B => (Operation::Rb, Operation::Rrb),
    };
    if index <= len / 2 {
        sorter.emit_n(forward, index);
    } else {
        sorter.emit_n(backward, len - index);
    }
}

/// Cas particuliers constants pour deux à cinq éléments.
fn sort_small(sorter: &mut Sorter) {
    if sorter.stacks.a.len() == 2 {
        if sorter.stacks.a[0] > sorter.stacks.a[1] {
            sorter.emit(Operation::Sa);
        }
        return;
    }
    while sorter.stacks.a.len() > 3 {
        let index = index_of_min(sorter, Side::A);
        rotate_to_top(sorter, Side::A, index);
        sorter.emit(Operation::Pb);
    }
    sort_three(sorter);
    while !sorter.stacks.b.is_empty() {
        sorter.emit(Operation::Pa);
    }
}

fn sort_three(sorter: &mut Sorter) {
    if sorter.stacks.a.len() < 3 {
        sort_small(sorter);
        return;
    }
    let a = &sorter.stacks.a;
    if a[0] > a[1] && a[0] > a[2] {
        sorter.emit(Operation::Ra);
    } else if a[1] > a[0] && a[1] > a[2] {
        sorter.emit(Operation::Rra);
    }
    if sorter.stacks.a[0] > sorter.stacks.a[1] {
        sorter.emit(Operation::Sa);
    }
}

/// O(n²) : extraction du minimum avec la rotation la plus courte.
fn sort_simple(sorter: &mut Sorter) {
    while sorter.stacks.a.len() > 3 {
        let index = index_of_min(sorter, Side::A);
        rotate_to_top(sorter, Side::A, index);
        sorter.emit(Operation::Pb);
    }
    sort_three(sorter);
    while !sorter.stacks.b.is_empty() {
        sorter.emit(Operation::Pa);
    }
}

/// O(n²) : maintient b circulairement triée par ordre décroissant.
fn sort_insertion(sorter: &mut Sorter) {
    while !sorter.stacks.a.is_empty() {
        if sorter.stacks.b.len() > 1 {
            let value = sorter.stacks.a[0];
            let index = predecessor_index(sorter, value);
            rotate_to_top(sorter, Side::B, index);
        }
        sorter.emit(Operation::Pb);
    }
    if !sorter.stacks.b.is_empty() {
        let index = index_of_max(sorter, Side::B);
        rotate_to_top(sorter, Side::B, index);
    }
    while !sorter.stacks.b.is_empty() {
        sorter.emit(Operation::Pa);
    }
}

fn predecessor_index(sorter: &Sorter, value: i32) -> usize {
    let mut predecessor = None;
    for (index, candidate) in sorter.stacks.b.iter().enumerate() {
        if *candidate < value && predecessor.map_or(true, |best| *candidate > sorter.stacks.b[best])
        {
            predecessor = Some(index);
        }
    }
    predecessor.unwrap_or_else(|| index_of_max(sorter, Side::B))
}

/// O(n√n) : √n paquets de rangs, puis extraction des maxima.
fn sort_medium(sorter: &mut Sorter) {
    let n = sorter.stacks.a.len();
    let chunks = (n as f64).sqrt().max(1.0) as usize;
    let chunk_size = n.div_ceil(chunks);
    let mut chunk_start = 0;
    let mut limit = chunk_size.min(n);
    let mut pushed = 0;

    while !sorter.stacks.a.is_empty() {
        let rank = sorter.stacks.a[0] as usize;
        if rank < limit {
            let lower_half = chunk_start + chunk_size / 2;
            sorter.emit(Operation::Pb);
            if rank < lower_half {
                sorter.emit(Operation::Rb);
            }
            pushed += 1;
            if pushed == limit && limit < n {
                chunk_start = limit;
                limit = (limit + chunk_size).min(n);
            }
        } else {
            sorter.emit(Operation::Ra);
        }
    }

    while !sorter.stacks.b.is_empty() {
        let index = index_of_max(sorter, Side::B);
        rotate_to_top(sorter, Side::B, index);
        sorter.emit(Operation::Pa);
    }
}

/// O(n log n) : radix binaire stable, du bit faible au bit fort.
fn sort_complex(sorter: &mut Sorter) {
    let n = sorter.stacks.a.len();
    if n < 2 {
        return;
    }
    let bits = (usize::BITS - (n - 1).leading_zeros()) as usize;
    for bit in 0..bits {
        for _ in 0..n {
            if ((sorter.stacks.a[0] as usize) >> bit) & 1 == 1 {
                sorter.emit(Operation::Ra);
            } else {
                sorter.emit(Operation::Pb);
            }
        }
        while !sorter.stacks.b.is_empty() {
            sorter.emit(Operation::Pa);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::checker::check;

    fn permutations(values: &mut [i32], index: usize, test: &mut impl FnMut(&[i32])) {
        if index == values.len() {
            test(values);
            return;
        }
        for other in index..values.len() {
            values.swap(index, other);
            permutations(values, index + 1, test);
            values.swap(index, other);
        }
    }

    #[test]
    fn toutes_les_permutations_jusqua_cinq_sont_triees() {
        for len in 0..=5 {
            let mut values: Vec<i32> = (0..len).rev().collect();
            permutations(&mut values, 0, &mut |values| {
                for strategy in [
                    Strategy::Simple,
                    Strategy::Medium,
                    Strategy::Complex,
                    Strategy::Adaptive,
                ] {
                    let result = sort(values, strategy, crate::disorder(values));
                    let program = result
                        .operations
                        .iter()
                        .map(|operation| format!("{operation}\n"))
                        .collect::<String>();
                    assert_eq!(check(values, &program), Ok(true), "{values:?}");
                    assert_eq!(result.counts.iter().sum::<usize>(), result.operations.len());
                }
            });
        }
    }

    #[test]
    fn les_seuils_adaptatifs_sont_exacts() {
        assert_eq!(
            effective_strategy(Strategy::Adaptive, 0.0),
            Strategy::Adaptive
        );
        assert_eq!(
            effective_strategy(Strategy::Adaptive, 0.199),
            Strategy::Adaptive
        );
        assert_eq!(
            effective_strategy(Strategy::Adaptive, 0.2),
            Strategy::Medium
        );
        assert_eq!(
            effective_strategy(Strategy::Adaptive, 0.499),
            Strategy::Medium
        );
        assert_eq!(
            effective_strategy(Strategy::Adaptive, 0.5),
            Strategy::Complex
        );
    }
}

use std::collections::VecDeque;
use std::fmt;

/// Les onze instructions du langage Push_swap.
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum Operation {
    Sa,
    Sb,
    Ss,
    Pa,
    Pb,
    Ra,
    Rb,
    Rr,
    Rra,
    Rrb,
    Rrr,
}

impl Operation {
    pub const ALL: [Self; 11] = [
        Self::Sa,
        Self::Sb,
        Self::Ss,
        Self::Pa,
        Self::Pb,
        Self::Ra,
        Self::Rb,
        Self::Rr,
        Self::Rra,
        Self::Rrb,
        Self::Rrr,
    ];

    pub const fn as_str(self) -> &'static str {
        match self {
            Self::Sa => "sa",
            Self::Sb => "sb",
            Self::Ss => "ss",
            Self::Pa => "pa",
            Self::Pb => "pb",
            Self::Ra => "ra",
            Self::Rb => "rb",
            Self::Rr => "rr",
            Self::Rra => "rra",
            Self::Rrb => "rrb",
            Self::Rrr => "rrr",
        }
    }

    pub fn parse(text: &str) -> Option<Self> {
        Self::ALL
            .into_iter()
            .find(|operation| operation.as_str() == text)
    }
}

impl fmt::Display for Operation {
    fn fmt(&self, formatter: &mut fmt::Formatter<'_>) -> fmt::Result {
        formatter.write_str(self.as_str())
    }
}

/// Le sommet de chaque pile est à l'avant du `VecDeque`.
#[derive(Clone, Debug)]
pub struct Stacks {
    pub a: VecDeque<i32>,
    pub b: VecDeque<i32>,
}

impl Stacks {
    pub fn new(values: &[i32]) -> Self {
        Self {
            a: values.iter().copied().collect(),
            b: VecDeque::with_capacity(values.len()),
        }
    }

    pub fn apply(&mut self, operation: Operation) {
        match operation {
            Operation::Sa => swap(&mut self.a),
            Operation::Sb => swap(&mut self.b),
            Operation::Ss => {
                swap(&mut self.a);
                swap(&mut self.b);
            }
            Operation::Pa => push(&mut self.b, &mut self.a),
            Operation::Pb => push(&mut self.a, &mut self.b),
            Operation::Ra => rotate_left(&mut self.a),
            Operation::Rb => rotate_left(&mut self.b),
            Operation::Rr => {
                rotate_left(&mut self.a);
                rotate_left(&mut self.b);
            }
            Operation::Rra => rotate_right(&mut self.a),
            Operation::Rrb => rotate_right(&mut self.b),
            Operation::Rrr => {
                rotate_right(&mut self.a);
                rotate_right(&mut self.b);
            }
        }
    }

    pub fn is_sorted(&self) -> bool {
        let (first, second) = self.a.as_slices();
        self.b.is_empty() && is_ascending(first.iter().chain(second.iter()))
    }
}

fn is_ascending<'a>(mut values: impl Iterator<Item = &'a i32>) -> bool {
    let Some(mut previous) = values.next() else {
        return true;
    };
    values.all(|value| {
        let ordered = previous <= value;
        previous = value;
        ordered
    })
}

fn swap(stack: &mut VecDeque<i32>) {
    if stack.len() >= 2 {
        stack.swap(0, 1);
    }
}

fn push(source: &mut VecDeque<i32>, destination: &mut VecDeque<i32>) {
    if let Some(value) = source.pop_front() {
        destination.push_front(value);
    }
}

fn rotate_left(stack: &mut VecDeque<i32>) {
    if stack.len() > 1 {
        stack.rotate_left(1);
    }
}

fn rotate_right(stack: &mut VecDeque<i32>) {
    if stack.len() > 1 {
        stack.rotate_right(1);
    }
}

/// Un tri en cours, avec son programme et ses compteurs d'instructions.
pub struct Sorter {
    pub stacks: Stacks,
    pub operations: Vec<Operation>,
    pub counts: [usize; Operation::ALL.len()],
}

impl Sorter {
    pub fn new(values: &[i32]) -> Self {
        Self {
            stacks: Stacks::new(values),
            operations: Vec::new(),
            counts: [0; Operation::ALL.len()],
        }
    }

    pub fn emit(&mut self, operation: Operation) {
        self.stacks.apply(operation);
        self.operations.push(operation);
        self.counts[operation as usize] += 1;
    }

    pub fn emit_n(&mut self, operation: Operation, count: usize) {
        for _ in 0..count {
            self.emit(operation);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn les_operations_modifient_les_deux_piles() {
        let mut stacks = Stacks::new(&[2, 1, 3]);
        stacks.apply(Operation::Sa);
        stacks.apply(Operation::Pb);
        stacks.apply(Operation::Pb);
        assert_eq!(stacks.a.make_contiguous(), &[3]);
        assert_eq!(stacks.b.make_contiguous(), &[2, 1]);
        stacks.apply(Operation::Pa);
        stacks.apply(Operation::Pa);
        assert!(stacks.is_sorted());
    }

    #[test]
    fn les_operations_sur_piles_courtes_sont_sans_effet() {
        let original = vec![1, 2, 3];
        for operation in Operation::ALL {
            let mut stacks = Stacks::new(&original);
            stacks.apply(operation);
            assert!(stacks.a.len() + stacks.b.len() == 3);
        }
    }

    #[test]
    fn seules_les_instructions_exactes_sont_reconnues() {
        for operation in Operation::ALL {
            assert_eq!(Operation::parse(operation.as_str()), Some(operation));
        }
        for invalid in ["", "SA", "sa ", " sa", "rrrr", "pa\n"] {
            assert_eq!(Operation::parse(invalid), None);
        }
    }
}

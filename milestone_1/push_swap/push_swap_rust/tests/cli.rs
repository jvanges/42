use std::io::Write;
use std::process::{Command, Output, Stdio};

fn push_swap(arguments: &[&str]) -> Output {
    Command::new(env!("CARGO_BIN_EXE_push_swap"))
        .args(arguments)
        .output()
        .unwrap()
}

fn checker(arguments: &[&str], program: &str) -> Output {
    let mut child = Command::new(env!("CARGO_BIN_EXE_checker"))
        .args(arguments)
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()
        .unwrap();
    child
        .stdin
        .take()
        .unwrap()
        .write_all(program.as_bytes())
        .unwrap();
    child.wait_with_output().unwrap()
}

#[test]
fn les_quatre_strategies_passent_par_le_checker() {
    let arguments = ["4", "67", "3", "87", "23"];
    for selector in ["--simple", "--medium", "--complex", "--adaptive"] {
        let generated = push_swap(&[selector, "4", "67", "3", "87", "23"]);
        assert!(generated.status.success());
        assert!(generated.stderr.is_empty());
        let checked = checker(&arguments, std::str::from_utf8(&generated.stdout).unwrap());
        assert!(checked.status.success());
        assert_eq!(checked.stdout, b"OK\n", "sélecteur {selector}");
    }
}

#[test]
fn sans_argument_les_programmes_sont_silencieux() {
    for output in [push_swap(&[]), checker(&[], "")] {
        assert!(output.status.success());
        assert!(output.stdout.is_empty());
        assert!(output.stderr.is_empty());
    }
}

#[test]
fn les_erreurs_vont_uniquement_sur_stderr() {
    for arguments in [
        &["0", "one", "2"][..],
        &["3", "2", "3"][..],
        &["2147483648"][..],
        &["", "1"][..],
        &["--inconnu", "1"][..],
    ] {
        let output = push_swap(arguments);
        assert!(!output.status.success());
        assert!(output.stdout.is_empty());
        assert_eq!(output.stderr, b"Error\n");
    }
    let output = checker(&["3", "2", "one", "0"], "");
    assert!(!output.status.success());
    assert_eq!(output.stderr, b"Error\n");
}

#[test]
fn le_bench_est_separe_du_programme() {
    let output = push_swap(&["--bench", "--complex", "3", "2", "1"]);
    assert!(output.status.success());
    let stdout = std::str::from_utf8(&output.stdout).unwrap();
    assert!(stdout.lines().all(|line| !line.starts_with("[bench]")));
    let stderr = std::str::from_utf8(&output.stderr).unwrap();
    assert!(stderr.contains("[bench] Désordre : 100.00 %"));
    assert!(stderr.contains("radix LSD"));
    assert!(stderr.contains("O(n log n)"));
    assert!(stderr.contains("[bench] Total :"));
    for operation in [
        "sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr",
    ] {
        assert!(stderr.contains(&format!("[bench] {operation} :")));
    }
    assert_eq!(checker(&["3", "2", "1"], stdout).stdout, b"OK\n");
}

#[test]
fn une_instruction_inconnue_est_une_erreur() {
    let output = checker(&["2", "1"], "sa\ninvalid\n");
    assert!(!output.status.success());
    assert!(output.stdout.is_empty());
    assert_eq!(output.stderr, b"Error\n");
}

#[test]
fn une_suite_incomplete_donne_ko() {
    let output = checker(&["3", "2", "1", "0"], "sa\nrra\npb\n");
    assert!(output.status.success());
    assert_eq!(output.stdout, b"KO\n");
}

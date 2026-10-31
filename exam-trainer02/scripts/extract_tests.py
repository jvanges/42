#!/usr/bin/env python3 -I
"""Extracts test cases from exam_rank02 subject.txt files -> data/tests.json

Subjects document examples as shell transcripts:

    $> ./prog "arg1" 'arg2' | cat -e
    expected line 1$
    expected line 2$

`cat -e` marks end-of-lines with `$`. Some examples lack `| cat -e` and print
raw output lines instead.
"""
import json
import shlex
import sys
from pathlib import Path

DATA = Path(sys.argv[1] if len(sys.argv) > 1 else "data/exam_rank02")


def parse_blocks(lines, name):
    """Yield (args, use_cat_e, expected_lines) for each example block."""
    i = 0
    while i < len(lines):
        line = lines[i].rstrip("\n")
        if line.startswith("$>") and f"./{name}" in line:
            use_cat_e = "cat -e" in line
            cmd = line[2:].strip()
            if "|" in cmd:
                cmd = cmd.split("|", 1)[0].strip()
            try:
                argv = shlex.split(cmd)
            except ValueError:
                i += 1
                continue
            if not argv or not argv[0].endswith(name):
                i += 1
                continue
            args = argv[1:]
            i += 1
            expected = []
            while i < len(lines):
                out = lines[i].rstrip("\n")
                if out.startswith("$>") or out.startswith("$") and out == "$>":
                    break
                if out.strip() == "$>":
                    i += 1
                    break
                if out == "$>":
                    i += 1
                    break
                if use_cat_e:
                    if out.endswith("$"):
                        expected.append(out[:-1])
                        i += 1
                    elif out.strip() == "":
                        i += 1
                        continue  # blank lines inside block: skip
                    else:
                        break
                else:
                    if out.strip() == "" and expected:
                        # blank line terminates raw block
                        i += 1
                        break
                    expected.append(out)
                    i += 1
            yield args, expected
        else:
            i += 1


def func_golden(ex_dir, name, td):
    """Compile la solution de référence + main_test.c et capture la sortie
    attendue (golden master) pour l'exercice-fonction."""
    import subprocess
    sol = ex_dir / f"{name}.c"
    harness = ex_dir / "main_test.c"
    if not sol.exists() or not harness.exists():
        return None
    binp = Path(td) / name
    r = subprocess.run(
        ["cc", "-Wall", "-Wextra", "-Werror", f"-I{ex_dir}", str(harness), str(sol), "-o", binp],
        capture_output=True,
    )
    if r.returncode != 0:
        print(f"  !! compile fail golden {name}: {r.stderr.decode()[:150]}")
        return None
    p = subprocess.run([binp], capture_output=True, timeout=5)
    return p.stdout.decode(errors="replace")


def main():
    import tempfile
    tests = {}
    funcs = {}
    with tempfile.TemporaryDirectory() as td:
        for subj in sorted(DATA.rglob("subject.txt")):
            ex_dir = subj.parent
            name = ex_dir.name
            if (ex_dir / "main_test.c").exists():
                # exercice-fonction : sortie de référence du harness
                golden = func_golden(ex_dir, name, td)
                if golden is not None:
                    funcs.setdefault(ex_dir.parent.name, {})[name] = golden
                continue
            cases = []
            for args, expected in parse_blocks(subj.read_text().splitlines(), name):
                if name == "fizzbuzz" and "[...]" in expected:
                    # sujet abrégé : on régénère la séquence complète 1..100
                    expected = [
                        "fizzbuzz" if i % 15 == 0 else "fizz" if i % 3 == 0
                        else "buzz" if i % 5 == 0 else str(i)
                        for i in range(1, 101)
                    ]
                cases.append({"args": args, "expected": "".join(e + "\n" for e in expected)})
            if cases:
                level = ex_dir.parent.name
                tests.setdefault(level, {})[name] = cases
    out = DATA.parent / "tests.json"
    out.write_text(json.dumps({"prog": tests, "func": funcs}, indent=1, ensure_ascii=False))
    n = sum(len(v) for lv in tests.values() for v in lv.values())
    nf = sum(len(lv) for lv in funcs.values())
    print(f"{n} exercices prog + {nf} goldens fonctions -> {out}")
    for level, exs in sorted(tests.items()):
        print(f"  {level}: {len(exs)} exos — {', '.join(sorted(exs))}")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Functional regression tests for the mandatory Minishell features."""

import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent.parent
BINARY = ROOT / "minishell"
TESTS = [
    ("echo", "echo hello world\n", "hello world\n", 0, ""),
    ("echo options", "echo -n -nn one two\n", "one two", 0, ""),
    ("empty quotes", 'echo "" ""\n', " \n", 0, ""),
    ("quotes", "echo \"a b\" 'c d'\n", "a b c d\n", 0, ""),
    (
        "quote expansion",
        "export WORD=hello\necho \"$WORD\" '$WORD'\n",
        "hello $WORD\n",
        0,
        "",
    ),
    (
        "field splitting",
        "export WORD=' a  b '\n/usr/bin/printf '<%s>\\n' $WORD\n",
        "<a>\n<b>\n",
        0,
        "",
    ),
    (
        "quoted field",
        "export WORD=' a  b '\n/usr/bin/printf '<%s>\\n' \"$WORD\"\n",
        "< a  b >\n",
        0,
        "",
    ),
    (
        "concatenated expansion",
        "export WORD='a b'\n/usr/bin/printf '<%s>\\n' pre$WORD\"post\"\n",
        "<prea>\n<bpost>\n",
        0,
        "",
    ),
    (
        "blank line preserves status",
        "false\n \t \necho $?\n",
        "1\n",
        0,
        "",
    ),
    (
        "echo write error",
        "echo hi >/dev/full\necho $?\n",
        "1\n",
        0,
        "No space left on device",
    ),
    (
        "ambiguous redirect with heredoc",
        "unset X\necho before >$X <<EOF\nbody\nEOF\necho after\n",
        "after\n",
        0,
        "ambiguous redirect",
    ),
    (
        "status expansion",
        "false\necho $?\ntrue | false\necho $?\nfalse | true\necho $?\n",
        "1\n1\n0\n",
        0,
        "",
    ),
    (
        "pipeline",
        "echo one | cat | wc -l\n",
        "1\n",
        0,
        "",
    ),
    (
        "builtin pipeline isolation",
        "cd / | cat\npwd | grep -q '^/$'\necho $?\nexit | cat\necho alive\n",
        "1\nalive\n",
        0,
        "",
    ),
    (
        "output redirection",
        "echo first > out\ncat < out\n",
        "first\n",
        0,
        "",
    ),
    (
        "append redirection",
        "echo first > out\necho second >> out\ncat out\n",
        "first\nsecond\n",
        0,
        "",
    ),
    (
        "redirection order",
        "echo data > one > two\nwc -c < one\ncat two\n",
        "0\ndata\n",
        0,
        "",
    ),
    (
        "redirection without command",
        "> empty\nwc -c < empty\n",
        "0\n",
        0,
        "",
    ),
    (
        "quoted redirection name",
        "echo ok > 'a b'\ncat 'a b'\n",
        "ok\n",
        0,
        "",
    ),
    (
        "ambiguous redirection",
        "export FILES='one two'\necho no > $FILES\necho $?\n",
        "1\n",
        0,
        "ambiguous redirect",
    ),
    (
        "heredoc expansion",
        "export WHO=world\ncat <<EOF\nhello $WHO\nEOF\n",
        "hello world\n",
        0,
        "",
    ),
    (
        "quoted heredoc",
        "export WHO=world\ncat <<'EOF'\nhello $WHO\nEOF\n",
        "hello $WHO\n",
        0,
        "",
    ),
    (
        "multiple heredocs",
        "cat <<FIRST <<SECOND\nfirst\nFIRST\nsecond\nSECOND\n",
        "second\n",
        0,
        "",
    ),
    (
        "heredoc pipeline",
        "cat <<EOF | cat | wc -l\none\ntwo\nEOF\n",
        "2\n",
        0,
        "",
    ),
    (
        "export and unset",
        "export A=one B\necho $A \"$B\"\nexport B=two\necho $B\nunset A B\necho \"$A$B\"\n",
        "one \ntwo\n\n",
        0,
        "",
    ),
    (
        "invalid export",
        "export 1BAD=no\necho $?\n",
        "1\n",
        0,
        "not a valid identifier",
    ),
    (
        "invalid unset",
        "unset 1BAD\necho $?\n",
        "1\n",
        0,
        "not a valid identifier",
    ),
    (
        "env arguments",
        "env extra\necho $?\n",
        "1\n",
        0,
        "too many arguments",
    ),
    (
        "cd and pwd",
        "mkdir -p sub\ncd sub\npwd\ncd ..\npwd\n",
        "DYNAMIC_CD",
        0,
        "",
    ),
    (
        "missing command",
        "command-that-does-not-exist\necho $?\n",
        "127\n",
        0,
        "command not found",
    ),
    (
        "directory execution",
        "/tmp\necho $?\n",
        "126\n",
        0,
        "Is a directory",
    ),
    (
        "unset path",
        "unset PATH\nls\necho $?\n/bin/echo absolute\n",
        "127\nabsolute\n",
        0,
        "command not found",
    ),
    (
        "syntax pipe",
        "| cat\necho $?\necho |\necho $?\n",
        "2\n2\n",
        0,
        "syntax error",
    ),
    (
        "syntax redirection",
        "echo >\necho $?\necho > > file\necho $?\n",
        "2\n2\n",
        0,
        "syntax error",
    ),
    (
        "unclosed quote",
        "echo 'bad\necho $?\n",
        "2\n",
        0,
        "unclosed quote",
    ),
    (
        "exit in pipeline",
        "exit 42 | cat\necho $?\necho alive\n",
        "0\nalive\n",
        0,
        "",
    ),
]


def run_case(command, expected_out, expected_status, expected_err):
    with tempfile.TemporaryDirectory(prefix="minishell-test-") as directory:
        env = {
            "PATH": "/usr/local/bin:/usr/bin:/bin",
            "HOME": directory,
            "LC_ALL": "C",
        }
        if expected_out == "DYNAMIC_CD":
            expected_out = f"{directory}/sub\n{directory}\n"
        result = subprocess.run(
            [str(BINARY)],
            input=command + "exit\n",
            text=True,
            capture_output=True,
            cwd=directory,
            env=env,
            timeout=10,
        )
        errors = []
        if result.stdout != expected_out:
            errors.append(f"stdout: {result.stdout!r} != {expected_out!r}")
        if result.returncode != expected_status:
            errors.append(f"status: {result.returncode} != {expected_status}")
        if expected_err and expected_err not in result.stderr:
            errors.append(f"stderr lacks {expected_err!r}: {result.stderr!r}")
        return errors


def run_exit_tests():
    cases = [
        ("exit 0\n", 0),
        ("exit 42\n", 42),
        ("exit -1\n", 255),
        ("exit 258\n", 2),
        ("exit invalid\n", 2),
        ("exit 999999999999999999999\n", 2),
        ("false\nexit\n", 1),
        ("exit 1 2\necho alive\nexit\n", 0),
    ]
    failures = []
    for command, expected in cases:
        result = subprocess.run(
            [str(BINARY)], input=command, text=True,
            capture_output=True, timeout=10,
        )
        if result.returncode != expected:
            failures.append(
                f"exit {command!r}: {result.returncode} != {expected}"
            )
        if "1 2" in command and result.stdout != "alive\n":
            failures.append("exit with too many arguments terminated the shell")
    return failures


def run_large_heredoc_test():
    failures = []
    command = "cat <<EOF | wc -c\n" + "x" * 100000 + "\nEOF\nexit\n"
    result = subprocess.run(
        [str(BINARY)], input=command, text=True, capture_output=True,
        timeout=10,
    )
    if result.stdout != "100001\n" or result.returncode != 0:
        failures.append(
            f"large heredoc: stdout={result.stdout!r}, "
            f"status={result.returncode}, stderr={result.stderr!r}"
        )
    else:
        print("ok - large heredoc")
    command = "unset X\necho no >$X <<EOF\nbody\nEOF\necho after\nexit\n"
    result = subprocess.run(
        [str(BINARY)], input=command, text=True, capture_output=True,
        timeout=10,
    )
    if (result.stdout != "after\n" or result.returncode != 0
            or "body:" in result.stderr or "EOF:" in result.stderr):
        failures.append(
            f"ambiguous heredoc: stdout={result.stdout!r}, "
            f"status={result.returncode}, stderr={result.stderr!r}"
        )
    else:
        print("ok - ambiguous heredoc consumes input")
    return failures


def run_path_tests():
    failures = []
    with tempfile.TemporaryDirectory(prefix="minishell-path-") as directory:
        executable = Path(directory) / "local-command"
        executable.write_text("#!/bin/sh\necho local-ok\n")
        executable.chmod(0o755)
        script = Path(directory) / "plain-script"
        script.write_text("echo script-ok\n")
        script.chmod(0o755)
        for path in ("", ":", "/bin:"):
            command = f"export PATH={path}\nlocal-command\n./plain-script\nexit\n"
            result = subprocess.run(
                [str(BINARY)], input=command, text=True, capture_output=True,
                cwd=directory, timeout=10,
            )
            if result.stdout != "local-ok\nscript-ok\n" or result.returncode != 0:
                failures.append(
                    f"PATH={path!r}: stdout={result.stdout!r}, "
                    f"status={result.returncode}, stderr={result.stderr!r}"
                )
    return failures


def main():
    if not BINARY.exists():
        print("Build ./minishell first", file=sys.stderr)
        return 2
    failures = []
    for name, command, output, status, error in TESTS:
        errors = run_case(command, output, status, error)
        if errors:
            failures.append(f"{name}: " + "; ".join(errors))
        else:
            print(f"ok - {name}")
    failures.extend(run_exit_tests())
    failures.extend(run_path_tests())
    failures.extend(run_large_heredoc_test())
    if failures:
        print("\nFAILURES:", file=sys.stderr)
        for failure in failures:
            print(f"- {failure}", file=sys.stderr)
        return 1
    print(f"\nAll {len(TESTS)} functional tests and exit tests passed.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

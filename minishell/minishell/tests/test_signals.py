#!/usr/bin/env python3
"""Interactive history and signal tests using a pseudo-terminal."""

import os
from pathlib import Path
import pty
import select
import signal
import sys
import time

ROOT = Path(__file__).resolve().parent.parent
BINARY = ROOT / "minishell"


def read_available(master, duration=0.5):
    data = b""
    end = time.time() + duration
    while time.time() < end:
        ready, _, _ = select.select([master], [], [], 0.05)
        if ready:
            try:
                data += os.read(master, 65536)
            except OSError:
                break
    return data.decode(errors="replace")


def send(master, text, wait=0.4):
    os.write(master, text.encode())
    return read_available(master, wait)


def run_interactive_checks(pid, master):
    output = read_available(master)
    assert "minishell$ " in output, output

    output = send(master, "echo history\n")
    assert "history\r\n" in output, output
    output = send(master, "\x1b[A\n")
    assert "history\r\n" in output, output

    os.kill(pid, signal.SIGINT)
    output = read_available(master)
    assert "minishell$ " in output, output
    output = send(master, "echo $?\n")
    assert "130\r\n" in output, output

    os.kill(pid, signal.SIGQUIT)
    output = send(master, "echo alive\n")
    assert "alive\r\n" in output, output

    send(master, "cat\n", 0.2)
    os.write(master, b"\x03")
    read_available(master)
    output = send(master, "echo $?\n")
    assert "130\r\n" in output, output

    output = send(master, "cat <<EOF\n")
    assert "> " in output, output
    os.write(master, b"\x1c")
    output = send(master, "text\n")
    output = send(master, "EOF\n")
    assert "text\r\n" in output, output

    output = send(master, "cat <<EOF\n")
    assert "> " in output, output
    os.write(master, b"\x03")
    read_available(master)
    output = send(master, "echo $?\n")
    assert "130\r\n" in output, output

    os.write(master, b"\x04")
    read_available(master)
    _, status = os.waitpid(pid, 0)
    assert os.WIFEXITED(status), status


def check_exit_message():
    pid, master = pty.fork()
    if pid == 0:
        os.execv(str(BINARY), [str(BINARY)])
    try:
        read_available(master)
        output = send(master, "exit\n")
        _, status = os.waitpid(pid, 0)
        assert os.WIFEXITED(status), status
        assert output.count("exit\r\n") == 2, output
    except BaseException:
        os.kill(pid, signal.SIGKILL)
        os.waitpid(pid, 0)
        raise
    finally:
        os.close(master)


def main():
    if not BINARY.exists():
        print("Build ./minishell first", file=sys.stderr)
        return 2
    pid, master = pty.fork()
    if pid == 0:
        os.execv(str(BINARY), [str(BINARY)])
    try:
        run_interactive_checks(pid, master)
        check_exit_message()
    except BaseException:
        os.kill(pid, signal.SIGKILL)
        os.waitpid(pid, 0)
        raise
    finally:
        os.close(master)
    print("Interactive history and signal tests passed.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

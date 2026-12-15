#!/usr/bin/env python3
"""Mesure les opérations et revérifie chaque résultat avec le checker."""

import argparse
import random
import statistics
import subprocess
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--taille", type=int, default=100)
    parser.add_argument("--essais", type=int, default=100)
    parser.add_argument("--graine", type=int, default=42)
    parser.add_argument(
        "--strategie",
        choices=("adaptive", "simple", "medium", "complex"),
        default="adaptive",
    )
    args = parser.parse_args()
    if args.taille < 1 or args.essais < 1:
        parser.error("--taille et --essais doivent être supérieurs à zéro")

    root = Path(__file__).resolve().parent.parent
    push_swap = root / "push_swap"
    checker = root / "checker"
    if not push_swap.is_file() or not checker.is_file():
        parser.error("compilez d'abord avec « make all bonus »")

    generator = random.Random(args.graine)
    counts = []
    for sample in range(args.essais):
        values = list(range(args.taille))
        generator.shuffle(values)
        arguments = [str(value) for value in values]
        generated = subprocess.run(
            [push_swap, f"--{args.strategie}", *arguments],
            check=True,
            capture_output=True,
            text=True,
        )
        checked = subprocess.run(
            [checker, *arguments],
            input=generated.stdout,
            check=True,
            capture_output=True,
            text=True,
        )
        if checked.stdout != "OK\n":
            raise RuntimeError(f"échec du checker pour l'essai {sample}")
        counts.append(len(generated.stdout.splitlines()))

    print(f"taille       : {args.taille}")
    print(f"essais       : {args.essais}")
    print(f"stratégie    : --{args.strategie}")
    print(f"minimum      : {min(counts)}")
    print(f"moyenne      : {statistics.mean(counts):.1f}")
    print(f"médiane      : {statistics.median(counts):.1f}")
    print(f"maximum      : {max(counts)}")
    print("checker      : OK pour toutes les suites")


if __name__ == "__main__":
    main()

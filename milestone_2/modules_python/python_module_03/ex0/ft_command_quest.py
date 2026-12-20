"""Affiche les paramètres reçus par le programme."""

import sys


def main() -> None:
    """Présente le nom du programme et chacun de ses arguments."""
    print("=== Command Quest ===")
    print(f"Program name: {sys.argv[0]}")

    # sys.argv contient le nom du programme suivi des arguments reçus.
    # L'indice 0 est donc exclu pour compter uniquement les paramètres utiles.
    argument_count = len(sys.argv) - 1
    if argument_count == 0:
        print("No arguments provided!")
    else:
        print(f"Arguments received: {argument_count}")
        index = 1
        while index < len(sys.argv):
            print(f"Argument {index}: {sys.argv[index]}")
            index += 1
    print(f"Total arguments: {len(sys.argv)}")


if __name__ == "__main__":
    main()

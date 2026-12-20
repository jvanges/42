"""Récupère et affiche le contenu d'un fragment texte."""

import sys
import typing


def main() -> None:
    """Lit le fichier donné en argument et affiche son contenu."""
    if len(sys.argv) != 2:
        print("Usage: ft_ancient_text.py <file>")
        return

    file_name = sys.argv[1]
    print("=== Cyber Archives Recovery ===")
    print(f"Accessing file '{file_name}'")

    # OSError couvre notamment un fichier absent ou des droits insuffisants.
    try:
        file: typing.IO[str] = open(file_name, "r")
    except OSError as error:
        print(f"Error opening file '{file_name}': {error}")
        return

    try:
        content = file.read()
        print("---")
        print(content, end="")
        print("---")
    except OSError as error:
        print(f"Error reading file '{file_name}': {error}")
    finally:
        # Ce bloc ferme le fichier même si la lecture déclenche une exception.
        file.close()
        print(f"File '{file_name}' closed.")


if __name__ == "__main__":
    main()

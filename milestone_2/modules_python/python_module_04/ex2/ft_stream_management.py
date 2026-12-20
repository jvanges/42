"""Gère les flux standards pendant la création d'une archive."""

import sys
import typing


def transform_data(content: str) -> str:
    """Ajoute le caractère d'archive à la fin de chaque ligne."""
    return "".join(f"{line}#\n" for line in content.splitlines())


def print_error(message: str) -> None:
    """Affiche un message d'erreur sur le flux d'erreur standard."""
    print(f"[STDERR] {message}", file=sys.stderr)


def main() -> None:
    """Lit, transforme puis éventuellement sauvegarde un fragment."""
    if len(sys.argv) != 2:
        print("Usage: ft_stream_management.py <file>")
        return

    file_name = sys.argv[1]
    print("=== Cyber Archives Recovery & Preservation ===")
    print(f"Accessing file '{file_name}'")

    # Les erreurs d'ouverture OSError sont envoyées sur stderr, pas stdout.
    try:
        file: typing.IO[str] = open(file_name, "r")
    except OSError as error:
        print_error(f"Error opening file '{file_name}': {error}")
        return

    try:
        content = file.read()
        print("---")
        print(content, end="")
        print("---")
    except OSError as error:
        print_error(f"Error reading file '{file_name}': {error}")
        return
    finally:
        file.close()
        print(f"File '{file_name}' closed.")

    transformed_content = transform_data(content)
    print("Transform data:")
    print("---")
    print(transformed_content, end="")
    print("---")

    sys.stdout.write("Enter new file name (or empty): ")
    # flush() force l'affichage du message avant d'attendre la saisie.
    sys.stdout.flush()
    # readline() lit stdin ; rstrip() enlève uniquement la fin de ligne.
    new_file_name = sys.stdin.readline().rstrip("\r\n")

    if new_file_name == "":
        print("Not saving data.")
        return

    print(f"Saving data to '{new_file_name}'")
    try:
        new_file: typing.IO[str] = open(new_file_name, "w")
    except OSError as error:
        print_error(f"Error opening file '{new_file_name}': {error}")
        print("Data not saved.")
        return

    try:
        new_file.write(transformed_content)
    except OSError as error:
        print_error(f"Error writing file '{new_file_name}': {error}")
        print("Data not saved.")
        return
    finally:
        new_file.close()

    print(f"Data saved in file '{new_file_name}'.")


if __name__ == "__main__":
    main()

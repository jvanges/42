"""Récupère un fragment texte et crée une archive transformée."""

import sys
import typing


def transform_data(content: str) -> str:
    """Ajoute le caractère d'archive à la fin de chaque ligne."""
    # splitlines() retire les fins de ligne ; join() reconstruit le texte
    # en ajoutant uniformément le séparateur d'archive à chaque ligne.
    return "".join(f"{line}#\n" for line in content.splitlines())


def main() -> None:
    """Lit, transforme puis éventuellement sauvegarde un fragment."""
    if len(sys.argv) != 2:
        print("Usage: ft_archive_creation.py <file>")
        return

    file_name = sys.argv[1]
    print("=== Cyber Archives Recovery & Preservation ===")
    print(f"Accessing file '{file_name}'")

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
        return
    finally:
        file.close()
        print(f"File '{file_name}' closed.")

    transformed_content = transform_data(content)
    print("Transform data:")
    print("---")
    print(transformed_content, end="")
    print("---")

    try:
        new_file_name = input("Enter new file name (or empty): ")
    except EOFError:
        print()
        new_file_name = ""

    if new_file_name == "":
        print("Not saving data.")
        return

    print(f"Saving data to '{new_file_name}'")
    # Le mode « w » crée le fichier ou remplace son contenu existant.
    try:
        new_file: typing.IO[str] = open(new_file_name, "w")
    except OSError as error:
        print(f"Error opening file '{new_file_name}': {error}")
        print("Data not saved.")
        return

    try:
        new_file.write(transformed_content)
    except OSError as error:
        print(f"Error writing file '{new_file_name}': {error}")
        print("Data not saved.")
        return
    finally:
        new_file.close()

    print(f"Data saved in file '{new_file_name}'.")


if __name__ == "__main__":
    main()

"""Sécurise les lectures et écritures avec des gestionnaires de contexte."""


def secure_archive(
    file_name: str,
    action: str = "read",
    content: str = "",
) -> tuple[bool, str]:
    """Lit ou écrit un fichier et retourne le résultat de l'opération."""
    # Le tuple associe un indicateur de réussite au contenu ou à un message.
    try:
        # Chaque bloc with ferme automatiquement son fichier, même en cas
        # d'exception ; OSError est converti en résultat d'échec ci-dessous.
        if action == "read":
            with open(file_name, "r") as file:
                return (True, file.read())
        if action == "write":
            with open(file_name, "w") as file:
                file.write(content)
            return (True, "Content successfully written to file")
        return (False, "Invalid action: use 'read' or 'write'")
    except OSError as error:
        return (False, str(error))


def main() -> None:
    """Démontre les différents cas d'utilisation de secure_archive."""
    print("=== Cyber Archives Security ===")

    print("Using 'secure_archive' to read from a nonexistent file:")
    print(secure_archive("/not/existing/file"))

    print("Using 'secure_archive' to read from an inaccessible file:")
    print(secure_archive("/etc/master.passwd"))

    print("Using 'secure_archive' to read from a regular file:")
    result = secure_archive("ancient_fragment.txt")
    print(result)

    print("Using 'secure_archive' to write previous content to a new file:")
    if result[0]:
        print(secure_archive("new_fragment.txt", "write", result[1]))
    else:
        print((False, "No content available to write"))


if __name__ == "__main__":
    main()

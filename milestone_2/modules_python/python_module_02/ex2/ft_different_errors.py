def garden_operations(operation_number: int) -> None:
    """Exécute une opération provoquant une erreur selon son numéro."""
    if operation_number == 0:
        # La conversion de ce texte en entier lève ValueError.
        int("abc")
    elif operation_number == 1:
        # Une division par zéro lève ZeroDivisionError.
        1 / 0
    elif operation_number == 2:
        # Ce chemin absent provoque FileNotFoundError.
        open("/non/existent/file")
    elif operation_number == 3:
        # L'addition d'une chaîne et d'un entier lève TypeError.
        "garden" + operation_number


def test_error_types() -> None:
    """Intercepte plusieurs types d'erreurs avec un seul bloc try."""
    print("=== Garden Error Types Demo ===")
    # Les quatre premiers cas échouent ; le numéro 4 ne fait rien.
    for operation_number in [0, 1, 2, 3, 4]:
        print(f"Testing operation {operation_number}...")
        try:
            garden_operations(operation_number)
        except (
            ValueError,
            ZeroDivisionError,
            FileNotFoundError,
            TypeError,
        ) as error:
            # Le tuple permet d'intercepter plusieurs classes d'exceptions.
            print(f"Caught {error.__class__.__name__}: {error}")
        else:
            print("Operation completed successfully")
    print("All error types tested successfully!")


if __name__ == "__main__":
    test_error_types()

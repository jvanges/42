def garden_operations(operation_number: int) -> None:
    """Exécute une opération provoquant une erreur selon son numéro."""
    if operation_number == 0:
        int("abc")
    elif operation_number == 1:
        1 / 0
    elif operation_number == 2:
        open("/non/existent/file")
    elif operation_number == 3:
        "garden" + operation_number


def test_error_types() -> None:
    """Intercepte plusieurs types d'erreurs avec un seul bloc try."""
    print("=== Garden Error Types Demo ===")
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
            print(f"Caught {error.__class__.__name__}: {error}")
        else:
            print("Operation completed successfully")
    print("All error types tested successfully!")


if __name__ == "__main__":
    test_error_types()

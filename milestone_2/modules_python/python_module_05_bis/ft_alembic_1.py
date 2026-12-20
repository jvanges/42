"""Démontre que l’interface du paquet limite les attributs accessibles."""

import alchemy


def main() -> None:
    """Utilise create_air puis tente volontairement create_earth."""
    print("=== Alembic 1 ===")
    print("Accessing the alchemy module using 'import alchemy'")
    print(f"Testing create_air: {alchemy.create_air()}")
    print("\nNow show that not all functions can be reached")
    print("This will raise an exception!")
    print(f"Testing the hidden create_earth: {alchemy.create_earth()}")


if __name__ == "__main__":
    main()

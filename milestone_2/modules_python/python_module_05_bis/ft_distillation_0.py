"""Teste les deux potions par des imports directs de fonctions."""

# L’import direct lie les deux recettes sans passer par alchemy.__init__.
from alchemy.potions import healing_potion, strength_potion


def main() -> None:
    """Prépare les potions de force et de soin."""
    print("=== Distillation 0 ===")
    print("Direct access to alchemy/potions.py")
    print(f"Testing strength_potion: {strength_potion()}")
    print(f"Testing healing_potion: {healing_potion()}")


if __name__ == "__main__":
    main()

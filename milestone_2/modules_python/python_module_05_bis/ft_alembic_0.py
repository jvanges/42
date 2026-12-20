"""Teste l’accès direct au module elements de la racine."""

# L’import du module impose l’appel qualifié elements.create_fire().
import elements


def main() -> None:
    """Invoque l’élément feu par un import de module."""
    print("=== Alembic 0 ===")
    print("Using: 'import ...' structure to access elements.py")
    print(f"Testing create_fire: {elements.create_fire()}")


if __name__ == "__main__":
    main()

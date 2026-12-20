"""Teste l’enregistrement d’un sort lumineux valide."""

from alchemy.grimoire import light_spell_record


def main() -> None:
    """Enregistre un sort par l’interface du paquet grimoire."""
    print("=== Kaboom 0 ===")
    print("Using grimoire module directly")
    result = light_spell_record("Fantasy", "Earth, wind and fire")
    print(f"Testing record light spell: {result}")


if __name__ == "__main__":
    main()

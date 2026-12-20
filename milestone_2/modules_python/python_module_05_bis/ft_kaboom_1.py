"""Laisse volontairement exploser l’import circulaire obscur."""


def main() -> None:
    """Importe le grimoire obscur sans intercepter l’erreur attendue."""
    print("=== Kaboom 1 ===")
    print("Access to alchemy/grimoire/dark_spellbook.py directly")
    print("Test import now - THIS WILL RAISE AN UNCAUGHT EXCEPTION")
    from alchemy.grimoire.dark_spellbook import dark_spell_record

    result = dark_spell_record("Dark Fantasy", "Bats and arsenic")
    print(f"Testing record dark spell: {result}")


if __name__ == "__main__":
    main()

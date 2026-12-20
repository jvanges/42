"""Laisse volontairement exploser l’import circulaire obscur."""


def main() -> None:
    """Importe le grimoire obscur sans intercepter l’erreur attendue."""
    print("=== Kaboom 1 ===")
    print("Access to alchemy/grimoire/dark_spellbook.py directly")
    print("Test import now - THIS WILL RAISE AN UNCAUGHT EXCEPTION")
    # L’import local déclenche le cycle obscur après les premiers affichages.
    from alchemy.grimoire.dark_spellbook import dark_spell_record

    # Cet appel n’est atteint que si l’import circulaire n’a pas échoué.
    result = dark_spell_record("Dark Fantasy", "Bats and arsenic")
    print(f"Testing record dark spell: {result}")


if __name__ == "__main__":
    main()

"""Grimoire obscur dont l’import circulaire est volontairement fatal."""

# Cet import au chargement participe au cycle réciproque avec dark_validator.
from .dark_validator import validate_ingredients


def dark_spell_allowed_ingredients() -> list[str]:
    """Énumère les ingrédients autorisés pour la magie obscure."""
    return ["bats", "frogs", "arsenic", "eyeball"]


def dark_spell_record(spell_name: str, ingredients: str) -> str:
    """Enregistre ou rejette un sort obscur après validation."""
    # La validation remonte indirectement à la liste d’ingrédients ci-dessus.
    validation = validate_ingredients(ingredients)
    # Le suffixe du validateur décide si le sort est enregistré ou rejeté.
    if validation.endswith(" - VALID"):
        return f"Spell recorded: {spell_name} ({validation})"
    return f"Spell rejected: {spell_name} ({validation})"

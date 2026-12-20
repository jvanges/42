"""Formules lumineuses utilisant une validation sans cycle fatal."""

from .light_validator import validate_ingredients


def light_spell_allowed_ingredients() -> list[str]:
    """Énumère les ingrédients autorisés pour la magie lumineuse."""
    return ["earth", "air", "fire", "water"]


def light_spell_record(spell_name: str, ingredients: str) -> str:
    """Enregistre ou rejette un sort selon le résultat du validateur."""
    validation = validate_ingredients(ingredients)
    if validation.endswith(" - VALID"):
        return f"Spell recorded: {spell_name} ({validation})"
    return f"Spell rejected: {spell_name} ({validation})"

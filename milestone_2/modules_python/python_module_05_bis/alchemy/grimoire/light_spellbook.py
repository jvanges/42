"""Formules lumineuses utilisant une validation sans cycle fatal."""

# Le validateur est chargé ici, tandis que son import réciproque est différé.
from .light_validator import validate_ingredients


def light_spell_allowed_ingredients() -> list[str]:
    """Énumère les ingrédients autorisés pour la magie lumineuse."""
    return ["earth", "air", "fire", "water"]


def light_spell_record(spell_name: str, ingredients: str) -> str:
    """Enregistre ou rejette un sort selon le résultat du validateur."""
    validation = validate_ingredients(ingredients)
    # La décision repose sur le suffixe produit par light_validator.
    if validation.endswith(" - VALID"):
        return f"Spell recorded: {spell_name} ({validation})"
    return f"Spell rejected: {spell_name} ({validation})"

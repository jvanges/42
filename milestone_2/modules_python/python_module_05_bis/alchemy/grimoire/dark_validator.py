"""Validateur obscur qui referme volontairement le cycle d’imports."""

from .dark_spellbook import dark_spell_allowed_ingredients


def validate_ingredients(ingredients: str) -> str:
    """Valide les ingrédients obscurs si le module peut être importé."""
    normalized_ingredients = ingredients.casefold()
    is_valid = any(
        allowed in normalized_ingredients
        for allowed in dark_spell_allowed_ingredients()
    )
    keyword = "VALID" if is_valid else "INVALID"
    return f"{ingredients} - {keyword}"

"""Validation lumineuse avec import différé pour rompre le cycle."""


def validate_ingredients(ingredients: str) -> str:
    """Valide les ingrédients sans importer le grimoire au chargement."""
    from .light_spellbook import light_spell_allowed_ingredients

    normalized_ingredients = ingredients.casefold()
    is_valid = any(
        allowed in normalized_ingredients
        for allowed in light_spell_allowed_ingredients()
    )
    keyword = "VALID" if is_valid else "INVALID"
    return f"{ingredients} - {keyword}"

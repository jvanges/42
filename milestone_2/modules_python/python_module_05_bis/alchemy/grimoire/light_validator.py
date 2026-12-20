"""Validation lumineuse avec import différé pour rompre le cycle."""


def validate_ingredients(ingredients: str) -> str:
    """Valide les ingrédients sans importer le grimoire au chargement."""
    # L’import local évite le cycle lors du chargement initial des modules.
    from .light_spellbook import light_spell_allowed_ingredients

    # La casse est normalisée avant de rechercher un ingrédient autorisé.
    normalized_ingredients = ingredients.casefold()
    # La présence d’un seul ingrédient de la liste suffit à valider la formule.
    is_valid = any(
        allowed in normalized_ingredients
        for allowed in light_spell_allowed_ingredients()
    )
    keyword = "VALID" if is_valid else "INVALID"
    return f"{ingredients} - {keyword}"

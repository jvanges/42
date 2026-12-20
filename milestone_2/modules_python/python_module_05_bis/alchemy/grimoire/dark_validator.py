"""Validateur obscur qui referme volontairement le cycle d’imports."""

# Cet import réciproque ferme le cycle initié par dark_spellbook.
from .dark_spellbook import dark_spell_allowed_ingredients


def validate_ingredients(ingredients: str) -> str:
    """Valide les ingrédients obscurs si le module peut être importé."""
    # casefold permet une comparaison insensible à la casse.
    normalized_ingredients = ingredients.casefold()
    # Un seul ingrédient autorisé dans le texte suffit à valider le sort.
    is_valid = any(
        allowed in normalized_ingredients
        for allowed in dark_spell_allowed_ingredients()
    )
    keyword = "VALID" if is_valid else "INVALID"
    return f"{ingredients} - {keyword}"

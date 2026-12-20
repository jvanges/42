"""Recettes utilisant des imports absolus et relatifs."""

# Le feu provient du module elements situé à la racine du laboratoire.
from elements import create_fire

# La potion de force est importée par son chemin absolu dans alchemy.
from alchemy.potions import strength_potion

# L’air est importé relativement depuis le paquet parent alchemy.
from ..elements import create_air


def lead_to_gold() -> str:
    """Transmute le plomb en or en combinant trois formules."""
    # La recette combine l’air, la potion de force et le feu dans son message.
    return (
        f"Recipe transmuting Lead to Gold: brew '{create_air()}' "
        f"and '{strength_potion()}' mixed with '{create_fire()}'"
    )

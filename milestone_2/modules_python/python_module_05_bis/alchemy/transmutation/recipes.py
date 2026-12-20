"""Recettes utilisant des imports absolus et relatifs."""

from elements import create_fire

from alchemy.potions import strength_potion

from ..elements import create_air


def lead_to_gold() -> str:
    """Transmute le plomb en or en combinant trois formules."""
    return (
        f"Recipe transmuting Lead to Gold: brew '{create_air()}' "
        f"and '{strength_potion()}' mixed with '{create_fire()}'"
    )

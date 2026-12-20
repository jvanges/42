"""Formules combinant les éléments internes et externes au paquet."""

# Les éléments externes au paquet viennent de la racine du laboratoire.
from elements import create_fire, create_water

# Les éléments internes utilisent des imports relatifs au paquet alchemy.
from .elements import create_air, create_earth


# Chaque recette intègre les messages renvoyés par ses fabriques d’éléments.
def healing_potion() -> str:
    """Prépare une potion de soin avec la terre et l’air."""
    return (
        f"Healing potion brewed with '{create_earth()}' "
        f"and '{create_air()}'"
    )


def strength_potion() -> str:
    """Prépare une potion de force avec le feu et l’eau."""
    return (
        f"Strength potion brewed with '{create_fire()}' "
        f"and '{create_water()}'"
    )

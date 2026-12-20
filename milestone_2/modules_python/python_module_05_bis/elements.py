"""Éléments fondamentaux conservés à la racine du laboratoire."""


# Ces fabriques indépendantes servent aux potions et recettes des sous-paquets.
def create_fire() -> str:
    """Crée l’élément feu."""
    return "Fire element created"


def create_water() -> str:
    """Crée l’élément eau."""
    return "Water element created"

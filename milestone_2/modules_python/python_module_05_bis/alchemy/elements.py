"""Éléments fondamentaux internes au paquet alchemy."""


# Les deux fabriques restent internes ; le paquet ne réexporte que create_air.
def create_earth() -> str:
    """Crée l’élément terre."""
    return "Earth element created"


def create_air() -> str:
    """Crée l’élément air."""
    return "Air element created"

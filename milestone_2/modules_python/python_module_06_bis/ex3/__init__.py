"""Interface publique : seules les fabriques sont exposées."""

from .factories import CreatureFactory, FlameFactory, TransformCreatureFactory

# Les entités concrètes restent internes : le code client passe par les
# fabriques, ce qui permet de faire évoluer chaque famille indépendamment.
__all__ = ["CreatureFactory", "FlameFactory", "TransformCreatureFactory"]

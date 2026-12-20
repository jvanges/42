"""Interface publique : seules les fabriques sont exposées."""

from .factories import CreatureFactory, FlameFactory, TransformCreatureFactory

__all__ = ["CreatureFactory", "FlameFactory", "TransformCreatureFactory"]

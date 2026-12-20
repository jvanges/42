"""Fabriques abstraites des familles de créatures."""

from abc import ABC, abstractmethod

from .creature import Creature
from .entities import Flameling, Morphagon, Pyrodon, Shiftling


class CreatureFactory(ABC):
    """Interface de création des formes de base et évoluées."""

    @abstractmethod
    def create_base(self) -> Creature:
        """Crée une nouvelle entité de base."""

    @abstractmethod
    def create_evolved(self) -> Creature:
        """Crée une nouvelle entité évoluée."""


# Les fabriques concrètes choisissent les classes à instancier, mais leur
# interface ne révèle à l'appelant que le type abstrait Creature.
class FlameFactory(CreatureFactory):
    """Fabrique la famille de feu."""

    def create_base(self) -> Creature:
        return Flameling()

    def create_evolved(self) -> Creature:
        return Pyrodon()


class TransformCreatureFactory(CreatureFactory):
    """Fabrique la famille disposant de la transformation."""

    def create_base(self) -> Creature:
        return Shiftling()

    def create_evolved(self) -> Creature:
        return Morphagon()

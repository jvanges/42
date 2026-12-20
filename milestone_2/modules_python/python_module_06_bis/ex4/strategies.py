"""Stratégies de combat interchangeables."""

from abc import ABC, abstractmethod

from ex3.capability import TransformCapability
from ex3.creature import Creature


class InvalidStrategyError(Exception):
    """Signale une association invalide entre créature et stratégie."""


class BattleStrategy(ABC):
    """Interface commune des comportements de combat."""

    @abstractmethod
    def is_valid(self, creature: Creature) -> bool:
        """Indique si la stratégie convient à la créature."""

    @abstractmethod
    def act(self, creature: Creature) -> None:
        """Exécute le comportement de combat de la créature."""


class NormalStrategy(BattleStrategy):
    """Stratégie simple applicable à toute créature."""

    def is_valid(self, creature: Creature) -> bool:
        return True

    def act(self, creature: Creature) -> None:
        if not self.is_valid(creature):
            raise InvalidStrategyError(
                f"Invalid Creature '{creature.name}' for this normal strategy"
            )
        print(creature.attack())


class AggressiveStrategy(BattleStrategy):
    """Exploit la transformation sans vérifier la famille concrète."""

    def is_valid(self, creature: Creature) -> bool:
        return isinstance(creature, TransformCapability)

    def act(self, creature: Creature) -> None:
        if not isinstance(creature, TransformCapability):
            raise InvalidStrategyError(
                f"Invalid Creature '{creature.name}' "
                "for this aggressive strategy"
            )
        print(creature.transform())
        print(creature.attack())
        print(creature.revert())

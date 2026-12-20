"""Hiérarchie abstraite des créatures."""

from abc import ABC, abstractmethod


class Creature(ABC):
    """Base commune des entités du bac à sable de combat."""

    def __init__(self, name: str, entity_type: str) -> None:
        self.name = name
        self.type = entity_type
        # Avec l'héritage multiple, super() suit l'ordre de résolution des
        # méthodes et peut initialiser TransformCapability avant object.
        super().__init__()

    @abstractmethod
    def attack(self) -> str:
        """Retourne la description de l'attaque."""

    def describe(self) -> str:
        """Décrit la créature sans dépendre de sa classe concrète."""
        return f"{self.name} is a {self.type} type Creature"

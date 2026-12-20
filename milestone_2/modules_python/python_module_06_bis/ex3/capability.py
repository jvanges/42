"""Capacité de transformation indépendante de la hiérarchie Creature."""

from abc import ABC, abstractmethod


class TransformCapability(ABC):
    """Ajoute un état transformé aux seules entités compatibles."""

    def __init__(self) -> None:
        # Cet état n'existe que chez les entités qui choisissent
        # cette capacité.
        self._transformed = False
        super().__init__()

    @abstractmethod
    def transform(self) -> str:
        """Active la transformation et décrit le changement."""

    @abstractmethod
    def revert(self) -> str:
        """Désactive la transformation et décrit le retour à la normale."""

"""Interface publique des stratégies de combat."""

from .strategies import (
    AggressiveStrategy,
    BattleStrategy,
    InvalidStrategyError,
    NormalStrategy,
)

# Le tournoi importe ces stratégies sans dépendre de leur implémentation
# interne ; ajouter une stratégie ne change pas son algorithme de duels.
__all__ = [
    "AggressiveStrategy",
    "BattleStrategy",
    "InvalidStrategyError",
    "NormalStrategy",
]

"""Tournoi fondé sur des stratégies de combat interchangeables."""

from ex3 import CreatureFactory, FlameFactory, TransformCreatureFactory
from ex4 import (
    AggressiveStrategy,
    BattleStrategy,
    InvalidStrategyError,
    NormalStrategy,
)

Opponent = tuple[CreatureFactory, BattleStrategy]


def battle(opponents: list[Opponent]) -> None:
    """Organise chaque duel une fois et stoppe à la première erreur."""
    print("*** Tournament ***")
    print(f"{len(opponents)} opponents involved")
    # Une fabrique ne sert qu'à créer l'entité ; la stratégie associée décide
    # ensuite de son comportement pendant tous ses duels.
    fighters = [
        (factory.create_base(), strategy)
        for factory, strategy in opponents
    ]
    try:
        for first_index, (first, first_strategy) in enumerate(fighters):
            # La tranche commence après first_index : pas de duel contre soi
            # et chaque paire d'adversaires n'est rencontrée qu'une fois.
            for second, second_strategy in fighters[first_index + 1:]:
                print("* Battle *")
                print(first.describe())
                print("vs.")
                print(second.describe())
                print("now fight!")
                first_strategy.act(first)
                second_strategy.act(second)
    except InvalidStrategyError as error:
        print(f"Battle error, aborting tournament: {error}")


def main() -> None:
    print("Tournament 0 (basic)")
    print("[ (Flameling+Normal), (Shiftling+Aggressive) ]")
    battle([
        (FlameFactory(), NormalStrategy()),
        (TransformCreatureFactory(), AggressiveStrategy()),
    ])

    print("Tournament 1 (error)")
    print("[ (Shiftling+Aggressive), (Flameling+Aggressive) ]")
    battle([
        (TransformCreatureFactory(), AggressiveStrategy()),
        (FlameFactory(), AggressiveStrategy()),
    ])


if __name__ == "__main__":
    main()

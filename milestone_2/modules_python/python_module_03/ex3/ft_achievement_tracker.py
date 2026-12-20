"""Analyse les succès de plusieurs joueurs avec des ensembles."""

import random

ACHIEVEMENTS = [
    "First Steps",
    "Master Explorer",
    "Treasure Hunter",
    "Boss Slayer",
    "Speed Runner",
    "Survivor",
    "Strategist",
    "Sharp Mind",
    "Crafting Genius",
    "Collector Supreme",
    "World Savior",
    "Untouchable",
    "Unstoppable",
    "Hidden Path Finder",
]


def gen_player_achievements() -> set[str]:
    """Retourne un nombre aléatoire de succès distincts."""
    count = random.randint(7, 10)
    return set(random.sample(ACHIEVEMENTS, count))


def main() -> None:
    """Compare les succès obtenus par quatre joueurs."""
    print("=== Achievement Tracker System ===")
    players = [
        ("Alice", gen_player_achievements()),
        ("Bob", gen_player_achievements()),
        ("Charlie", gen_player_achievements()),
        ("Dylan", gen_player_achievements()),
    ]

    for name, achievements in players:
        print(f"Player {name}: {achievements}")

    # L'union réunit les succès sans doublon.
    # L'intersection conserve ceux qui sont communs aux quatre joueurs.
    distinct = players[0][1].union(
        players[1][1], players[2][1], players[3][1]
    )
    common = players[0][1].intersection(
        players[1][1], players[2][1], players[3][1]
    )
    print(f"All distinct achievements: {distinct}")
    print(f"Common achievements: {common}")

    for name, achievements in players:
        others: set[str] = set()
        for other_name, other_achievements in players:
            if other_name != name:
                others = others.union(other_achievements)
        # La différence retire les succès possédés par au moins un autre.
        print(f"Only {name} has: {achievements.difference(others)}")

    all_achievements = set(ACHIEVEMENTS)
    for name, achievements in players:
        missing = all_achievements.difference(achievements)
        print(f"{name} is missing: {missing}")


if __name__ == "__main__":
    main()

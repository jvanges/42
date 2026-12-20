"""Transforme des données de joueurs avec des compréhensions."""

import random


def main() -> None:
    """Normalise les noms puis filtre les scores supérieurs à la moyenne."""
    print("=== Game Data Alchemist ===")
    players = [
        "Alice",
        "bob",
        "Charlie",
        "dylan",
        "Emma",
        "Gregory",
        "john",
        "kevin",
        "Liam",
    ]
    print(f"Initial list of players: {players}")

    capitalized_names = [name.capitalize() for name in players]
    already_capitalized = [name for name in players if name[0].isupper()]
    print(f"New list with all names capitalized: {capitalized_names}")
    print(f"New list of capitalized names only: {already_capitalized}")

    scores = {name: random.randint(0, 1000) for name in capitalized_names}
    average = sum(scores.values()) / len(scores)
    high_scores = {
        name: score for name, score in scores.items() if score > average
    }
    print(f"Score dict: {scores}")
    print(f"Score average is {round(average, 2)}")
    print(f"High scores: {high_scores}")


if __name__ == "__main__":
    main()

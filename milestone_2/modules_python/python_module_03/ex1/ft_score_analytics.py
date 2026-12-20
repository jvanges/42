"""Calcule des statistiques à partir de scores fournis en arguments."""

import sys


def main() -> None:
    """Filtre les scores valides puis affiche leurs statistiques."""
    print("=== Player Score Analytics ===")
    scores: list[int] = []

    # int() déclenche ValueError pour une chaîne non numérique : le
    # paramètre fautif est signalé sans interrompre l'analyse des autres.
    for parameter in sys.argv[1:]:
        try:
            scores.append(int(parameter))
        except ValueError:
            print(f"Invalid parameter: '{parameter}'")

    if not scores:
        print(
            "No scores provided. Usage: python3 ft_score_analytics.py "
            "<score1> <score2> ..."
        )
        return

    high_score = max(scores)
    low_score = min(scores)
    print(f"Scores processed: {scores}")
    print(f"Total players: {len(scores)}")
    print(f"Total score: {sum(scores)}")
    print(f"Average score: {sum(scores) / len(scores)}")
    print(f"High score: {high_score}")
    print(f"Low score: {low_score}")
    print(f"Score range: {high_score - low_score}")


if __name__ == "__main__":
    main()

"""Produit et consomme des événements de jeu avec des générateurs."""

import random
import typing

PLAYERS = ["alice", "bob", "charlie", "dylan"]
ACTIONS = [
    "run",
    "eat",
    "sleep",
    "grab",
    "move",
    "climb",
    "swim",
    "use",
    "release",
]


def gen_event() -> typing.Generator[tuple[str, str], None, None]:
    """Produit sans fin un couple joueur-action aléatoire."""
    while True:
        # yield fournit un tuple à la demande puis suspend le générateur.
        yield (random.choice(PLAYERS), random.choice(ACTIONS))


def consume_event(
    events: list[tuple[str, str]],
) -> typing.Generator[tuple[str, str], None, None]:
    """Retire et produit un événement aléatoire jusqu'à vider la liste."""
    while events:
        yield events.pop(random.randrange(len(events)))


def main() -> None:
    """Affiche un flux puis consomme une liste de dix événements."""
    print("=== Game Data Stream Processor ===")
    stream = gen_event()
    # Chaque appel à next() reprend le générateur jusqu'au prochain yield.
    for index in range(1000):
        name, action = next(stream)
        print(f"Event {index}: Player {name} did action {action}")

    events: list[tuple[str, str]] = []
    for _ in range(10):
        events.append(next(stream))
    print(f"Built list of 10 events: {events}")

    for event in consume_event(events):
        print(f"Got event from list: {event}")
        print(f"Remains in list: {events}")


if __name__ == "__main__":
    main()

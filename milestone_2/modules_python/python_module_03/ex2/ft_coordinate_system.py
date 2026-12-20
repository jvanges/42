"""Lit des positions 3D et calcule des distances euclidiennes."""

import math


def get_player_pos() -> tuple[float, float, float]:
    """Demande des coordonnées jusqu'à obtenir trois nombres valides."""
    while True:
        try:
            # Le déballage exige exactement trois valeurs séparées par des
            # virgules, sinon split() provoque une ValueError.
            x, y, z = input(
                "Enter new coordinates as floats in format 'x,y,z': "
            ).split(",")
        except ValueError:
            print("Invalid syntax")
            continue

        coordinates: list[float] = []
        for value in (x, y, z):
            try:
                coordinates.append(float(value.strip()))
            except ValueError as error:
                print(f"Error on parameter '{value.strip()}': {error}")
                break
        else:
            # Le else du for n'est atteint que si aucune conversion n'échoue.
            # Le tuple retourné est ordonné et immuable.
            return (coordinates[0], coordinates[1], coordinates[2])


def distance(
    first: tuple[float, float, float],
    second: tuple[float, float, float],
) -> float:
    """Retourne la distance euclidienne entre deux positions 3D."""
    return math.sqrt(
        (second[0] - first[0]) ** 2
        + (second[1] - first[1]) ** 2
        + (second[2] - first[2]) ** 2
    )


def main() -> None:
    """Exécute le suivi de deux positions successives du joueur."""
    print("=== Game Coordinate System ===")
    print("Get a first set of coordinates")
    first_position = get_player_pos()
    print(f"Got a first tuple: {first_position}")
    print(
        f"It includes: X={first_position[0]}, "
        f"Y={first_position[1]}, Z={first_position[2]}"
    )
    print(
        "Distance to center: "
        f"{round(distance(first_position, (0.0, 0.0, 0.0)), 4)}"
    )

    print("Get a second set of coordinates")
    second_position = get_player_pos()
    result = round(distance(first_position, second_position), 4)
    print(f"Distance between the 2 sets of coordinates: {result}")


if __name__ == "__main__":
    main()

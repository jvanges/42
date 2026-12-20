class GardenError(Exception):
    """Erreur de base pour les problèmes du jardin."""

    def __init__(self, message: str = "Unknown garden error") -> None:
        super().__init__(message)


class PlantError(GardenError):
    """Erreur concernant une plante du jardin."""

    def __init__(self, message: str = "Unknown plant error") -> None:
        super().__init__(message)


class WaterError(GardenError):
    """Erreur concernant l'arrosage du jardin."""

    def __init__(self, message: str = "Unknown water error") -> None:
        super().__init__(message)


def raise_plant_error() -> None:
    """Signale le problème concret d'une plante."""
    raise PlantError("The tomato plant is wilting!")


def raise_water_error() -> None:
    """Signale un manque d'eau dans le réservoir."""
    raise WaterError("Not enough water in the tank!")


def test_custom_errors() -> None:
    """Teste les erreurs spécifiques puis leur classe parente."""
    print("Testing PlantError...")
    try:
        raise_plant_error()
    except PlantError as error:
        print(f"Caught PlantError: {error}")

    print("Testing WaterError...")
    try:
        raise_water_error()
    except WaterError as error:
        print(f"Caught WaterError: {error}")

    print("Testing catching all garden errors...")
    # Chaque élément de la liste est une fonction capable de lever une erreur.
    for raise_error in [raise_plant_error, raise_water_error]:
        try:
            raise_error()
        except GardenError as error:
            # La classe parente intercepte aussi ses exceptions dérivées.
            print(f"Caught GardenError: {error}")


if __name__ == "__main__":
    print("=== Custom Garden Errors Demo ===")
    test_custom_errors()
    print("All custom error types work correctly!")

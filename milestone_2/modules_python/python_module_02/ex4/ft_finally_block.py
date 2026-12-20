import sys
from pathlib import Path

if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from ex3.ft_custom_errors import PlantError  # noqa: E402


def water_plant(plant_name: str) -> None:
    """Arrose une plante si son nom est correctement capitalisé."""
    # Toute différence avec la forme capitalisée signale un nom invalide.
    if plant_name != plant_name.capitalize():
        raise PlantError(f"Invalid plant name to water: '{plant_name}'")
    print(f"Watering {plant_name}: [OK]")


def test_watering_system() -> None:
    """Teste l'arrosage et ferme toujours le système avec finally."""
    print("Testing valid plants...")
    print("Opening watering system")
    try:
        # Ces trois noms valides doivent traverser la boucle sans exception.
        for plant_name in ["Tomato", "Lettuce", "Carrots"]:
            water_plant(plant_name)
    except PlantError as error:
        print(f"Caught PlantError: {error}")
        print(".. ending tests and returning to main")
        return
    finally:
        # finally s'exécute après la boucle, et même avant un return.
        print("Closing watering system")

    print("Testing invalid plants...")
    print("Opening watering system")
    try:
        for plant_name in ["Tomato", "lettuce", "Carrots"]:
            water_plant(plant_name)
    except PlantError as error:
        print(f"Caught PlantError: {error}")
        print(".. ending tests and returning to main")
        return
    finally:
        # finally s'exécute après la boucle, et même avant un return.
        print("Closing watering system")


if __name__ == "__main__":
    print("=== Garden Watering System ===")
    test_watering_system()
    print("Cleanup always happens, even with errors!")

class Plant:
    """Modèle commun aux plantes du jardin."""

    def __init__(self) -> None:
        """Initialise les attributs avec des valeurs neutres."""
        self.name: str = ""
        self.height: int = 0
        self.age: int = 0

    def show(self) -> None:
        """Affiche les valeurs actuelles des attributs de la plante."""
        print(f"{self.name}: {self.height}cm, {self.age} days old")


def main() -> None:
    """Crée trois plantes, les regroupe dans une liste et les affiche."""
    rose = Plant()
    rose.name = "Rose"
    rose.height = 25
    rose.age = 30

    sunflower = Plant()
    sunflower.name = "Sunflower"
    sunflower.height = 80
    sunflower.age = 45

    cactus = Plant()
    cactus.name = "Cactus"
    cactus.height = 15
    cactus.age = 120

    # La liste permet de manipuler toutes les plantes de la même façon.
    plants = [rose, sunflower, cactus]

    print("=== Garden Plant Registry ===")
    for plant in plants:
        plant.show()


if __name__ == "__main__":
    main()

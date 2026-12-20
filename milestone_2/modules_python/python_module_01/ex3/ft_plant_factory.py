class Plant:
    """Plante initialisée complètement lors de sa création."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        growth_rate: float = 0.8,
    ) -> None:
        """Enregistre les caractéristiques transmises à la création."""
        self.name: str = name
        self.height: float = height
        self.days_old: int = age
        self.growth_rate: float = growth_rate

    def grow(self) -> None:
        """Augmente la hauteur selon le taux de croissance."""
        self.height += self.growth_rate

    def age(self) -> None:
        """Ajoute un jour à l'âge de la plante."""
        self.days_old += 1

    def show(self) -> None:
        """Affiche les caractéristiques actuelles de la plante."""
        print(f"{self.name}: {self.height:.1f}cm, {self.days_old} days old")


def main() -> None:
    """Instancie plusieurs plantes, puis parcourt la liste obtenue."""
    plants = [
        Plant("Rose", 25.0, 30),
        Plant("Oak", 200.0, 365),
        Plant("Cactus", 5.0, 90),
        Plant("Sunflower", 80.0, 45),
        Plant("Fern", 15.0, 120),
    ]

    print("=== Plant Factory Output ===")
    for plant in plants:
        print("Created: ", end="")
        plant.show()


if __name__ == "__main__":
    main()

class Plant:
    """Plante capable de grandir et de vieillir."""

    def __init__(self) -> None:
        self.name: str = ""
        self.height: float = 0.0
        self.days_old: int = 0
        self.growth_rate: float = 0.8

    def grow(self) -> None:
        """Augmente la hauteur selon le taux de croissance."""
        self.height += self.growth_rate

    def age(self) -> None:
        """Ajoute un jour à l'âge de la plante."""
        self.days_old += 1

    def show(self) -> None:
        """Affiche la hauteur avec une décimale et l'âge en jours."""
        print(f"{self.name}: {self.height:.1f}cm, {self.days_old} days old")


def main() -> None:
    """Simule la croissance d'une rose pendant sept jours."""
    rose = Plant()
    rose.name = "Rose"
    rose.height = 25.0
    rose.days_old = 30
    # Cette valeur de référence servira à calculer la croissance totale.
    initial_height = rose.height

    print("=== Garden Plant Growth ===")
    rose.show()

    # Chaque itération fait grandir la rose et vieillir d'une journée.
    for day in range(1, 8):
        print(f"=== Day {day} ===")
        rose.grow()
        rose.age()
        rose.show()

    weekly_growth = round(rose.height - initial_height, 1)
    print(f"Growth this week: {weekly_growth:.1f}cm")


if __name__ == "__main__":
    main()

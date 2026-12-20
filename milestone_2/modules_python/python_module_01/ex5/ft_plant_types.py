class Plant:
    """Caractéristiques et comportements communs à toutes les plantes."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        growth_rate: float = 0.8,
        aging_rate: int = 1,
    ) -> None:
        """Initialise la plante en validant sa taille et son âge."""
        self._name: str = name
        self._height: float = 0.0
        self._age: int = 0
        self._growth_rate: float = growth_rate
        self._aging_rate: int = aging_rate
        self.set_height(height)
        self.set_age(age)

    def set_height(self, height: float) -> bool:
        """Modifie la hauteur si elle est positive ou nulle."""
        if height < 0:
            print(f"{self._name}: Error, height can't be negative")
            return False
        self._height = height
        return True

    def set_age(self, age: int) -> bool:
        """Modifie l'âge s'il est positif ou nul."""
        if age < 0:
            print(f"{self._name}: Error, age can't be negative")
            return False
        self._age = age
        return True

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._age

    def grow(self) -> None:
        self.set_height(self._height + self._growth_rate)

    def age(self) -> None:
        self.set_age(self._age + self._aging_rate)

    def show(self) -> None:
        print(f"{self._name}: {self._height:.1f}cm, {self._age} days old")


class Flower(Plant):
    """Fleur dotée d'une couleur et d'un état de floraison."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        color: str,
        growth_rate: float = 8.0,
        aging_rate: int = 1,
    ) -> None:
        super().__init__(name, height, age, growth_rate, aging_rate)
        self._color: str = color
        self._bloomed: bool = False

    def bloom(self) -> None:
        """Passe l'état de floraison à True."""
        self._bloomed = True

    def show(self) -> None:
        """Complète l'affichage commun avec les données de la fleur."""
        super().show()
        print(f"Color: {self._color}")
        if self._bloomed:
            print(f"{self._name} is blooming beautifully!")
        else:
            print(f"{self._name} has not bloomed yet")


class Tree(Plant):
    """Arbre caractérisé par le diamètre de son tronc."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        trunk_diameter: float,
    ) -> None:
        super().__init__(name, height, age)
        self._trunk_diameter: float = trunk_diameter

    def produce_shade(self) -> None:
        print(
            f"Tree {self._name} now produces a shade of "
            f"{self._height:.1f}cm long and {self._trunk_diameter:.1f}cm wide."
        )

    def show(self) -> None:
        """Ajoute le diamètre du tronc à l'affichage de la plante."""
        super().show()
        print(f"Trunk diameter: {self._trunk_diameter:.1f}cm")


class Vegetable(Plant):
    """Légume associé à une saison et à une valeur nutritionnelle."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        harvest_season: str,
    ) -> None:
        super().__init__(name, height, age, growth_rate=2.1)
        self._harvest_season: str = harvest_season
        self._nutritional_value: float = 0.0

    def grow(self) -> None:
        """Fait grandir le légume et augmente sa valeur nutritionnelle."""
        super().grow()
        self._nutritional_value += 0.5

    def age(self) -> None:
        """Fait vieillir le légume et augmente sa valeur nutritionnelle."""
        super().age()
        self._nutritional_value += 0.5

    def show(self) -> None:
        super().show()
        print(f"Harvest season: {self._harvest_season}")
        print(f"Nutritional value: {self._nutritional_value:g}")


def main() -> None:
    """Démontre les comportements propres à chaque type de plante."""
    print("=== Garden Plant Types ===")

    print("=== Flower")
    rose = Flower("Rose", 15.0, 10, "red")
    rose.show()
    print("[asking the rose to bloom]")
    rose.bloom()
    rose.show()

    print("=== Tree")
    oak = Tree("Oak", 200.0, 365, 5.0)
    oak.show()
    print("[asking the oak to produce shade]")
    oak.produce_shade()

    print("=== Vegetable")
    tomato = Vegetable("Tomato", 5.0, 10, "April")
    tomato.show()
    print("[make tomato grow and age for 20 days]")
    # Les méthodes redéfinies mettent aussi à jour la valeur nutritionnelle.
    for _day in range(20):
        tomato.grow()
        tomato.age()
    tomato.show()


if __name__ == "__main__":
    main()

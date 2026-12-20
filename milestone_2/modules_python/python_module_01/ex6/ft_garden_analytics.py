class Plant:
    """Plante munie d'un système interne de statistiques."""

    class Stats:
        """Compteurs encapsulés des appels aux méthodes d'une plante."""

        def __init__(self) -> None:
            self._grow_calls: int = 0
            self._age_calls: int = 0
            self._show_calls: int = 0
            self._shade_calls: int = 0

        def record_grow(self) -> None:
            self._grow_calls += 1

        def record_age(self) -> None:
            self._age_calls += 1

        def record_show(self) -> None:
            self._show_calls += 1

        def record_shade(self) -> None:
            self._shade_calls += 1

        def display(self) -> None:
            print(
                f"Stats: {self._grow_calls} grow, "
                f"{self._age_calls} age, {self._show_calls} show"
            )

        def display_shade(self) -> None:
            print(f"{self._shade_calls} shade")

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        growth_rate: float = 0.8,
        aging_rate: int = 1,
    ) -> None:
        """Initialise la plante et son compteur de statistiques."""
        self._name: str = name
        self._height: float = 0.0
        self._age: int = 0
        self._growth_rate: float = growth_rate
        self._aging_rate: int = aging_rate
        self._stats: Plant.Stats = Plant.Stats()
        self.set_height(height)
        self.set_age(age)

    @staticmethod
    def is_older_than_a_year(age: int) -> bool:
        """Renvoie True si l'âge fourni dépasse une année."""
        return age > 365

    @classmethod
    def anonymous(cls) -> "Plant":
        """Crée une plante anonyme avec la classe appelante."""
        return cls("Unknown plant", 0.0, 0)

    def get_name(self) -> str:
        return self._name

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
        """Comptabilise puis applique une étape de croissance."""
        self._stats.record_grow()
        self.set_height(self._height + self._growth_rate)

    def age(self) -> None:
        """Comptabilise puis applique une étape de vieillissement."""
        self._stats.record_age()
        self.set_age(self._age + self._aging_rate)

    def show(self) -> None:
        """Comptabilise l'affichage, puis montre l'état de la plante."""
        self._stats.record_show()
        print(f"{self._name}: {self._height:.1f}cm, {self._age} days old")

    def display_stats(self) -> None:
        self._stats.display()


class Flower(Plant):
    """Fleur avec couleur et floraison, suivie par les statistiques."""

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
    """Arbre qui comptabilise aussi la production d'ombre."""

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
        """Comptabilise et affiche l'ombre produite par l'arbre."""
        self._stats.record_shade()
        print(
            f"Tree {self._name} now produces a shade of "
            f"{self._height:.1f}cm long and {self._trunk_diameter:.1f}cm wide."
        )

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self._trunk_diameter:.1f}cm")

    def display_stats(self) -> None:
        """Ajoute le compteur d'ombre aux statistiques communes."""
        super().display_stats()
        self._stats.display_shade()


class Seed(Flower):
    """Graine qui hérite de Flower et produit des semences en fleurissant."""

    def __init__(
        self,
        name: str,
        height: float,
        age: int,
        color: str,
    ) -> None:
        super().__init__(
            name,
            height,
            age,
            color,
            growth_rate=30.0,
            aging_rate=20,
        )
        self._seeds: int = 0

    def bloom(self) -> None:
        """Déclenche la floraison héritée et fixe le nombre de semences."""
        super().bloom()
        self._seeds = 42

    def show(self) -> None:
        super().show()
        print(f"Seeds: {self._seeds}")


def display_statistics(plant: Plant) -> None:
    """Affiche les statistiques de n'importe quel type de plante."""
    print(f"[statistics for {plant.get_name()}]")
    plant.display_stats()


def main() -> None:
    """Teste les méthodes de classe et le polymorphisme des plantes."""
    print("=== Garden statistics ===")

    print("=== Check year-old")
    print(f"Is 30 days more than a year? -> {Plant.is_older_than_a_year(30)}")
    print(
        f"Is 400 days more than a year? -> "
        f"{Plant.is_older_than_a_year(400)}"
    )

    print("=== Flower")
    rose = Flower("Rose", 15.0, 10, "red")
    rose.show()
    display_statistics(rose)
    print("[asking the rose to grow and bloom]")
    rose.grow()
    rose.bloom()
    rose.show()
    display_statistics(rose)

    print("=== Tree")
    oak = Tree("Oak", 200.0, 365, 5.0)
    oak.show()
    display_statistics(oak)
    print("[asking the oak to produce shade]")
    oak.produce_shade()
    display_statistics(oak)

    print("=== Seed")
    sunflower = Seed("Sunflower", 80.0, 45, "yellow")
    sunflower.show()
    print("[make sunflower grow, age and bloom]")
    sunflower.grow()
    sunflower.age()
    sunflower.bloom()
    sunflower.show()
    display_statistics(sunflower)

    print("=== Anonymous")
    anonymous = Plant.anonymous()
    anonymous.show()
    display_statistics(anonymous)


if __name__ == "__main__":
    main()

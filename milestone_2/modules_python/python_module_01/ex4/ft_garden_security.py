class Plant:
    """Plante dont la taille et l'âge sont protégés et validés."""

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


def main() -> None:
    """Vérifie l'acceptation des valeurs valides et le rejet des autres."""
    print("=== Garden Security System ===")
    rose = Plant("Rose", 15.0, 10)
    print("Plant created: ", end="")
    rose.show()

    # Le booléen renvoyé par chaque setter indique si la mise à jour a réussi.
    if rose.set_height(25.0):
        print(f"Height updated: {rose.get_height():.0f}cm")
    if rose.set_age(30):
        print(f"Age updated: {rose.get_age()} days")

    if not rose.set_height(-5.0):
        print("Height update rejected")
    if not rose.set_age(-10):
        print("Age update rejected")

    print("Current state: ", end="")
    rose.show()


if __name__ == "__main__":
    main()

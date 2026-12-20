"""Tests des fabriques abstraites de créatures."""

from ex3 import CreatureFactory, FlameFactory, TransformCreatureFactory


def test_factory(factory: CreatureFactory) -> None:
    """Utilise une famille sans connaître ses classes concrètes."""
    print("Testing factory")
    for creature in (factory.create_base(), factory.create_evolved()):
        # La variable est typée Creature, mais attack exécute la version de
        # l'entité réellement créée par la fabrique (liaison dynamique).
        print(creature.describe())
        print(creature.attack())


def fight(
    first_factory: CreatureFactory,
    second_factory: CreatureFactory,
) -> None:
    """Fait combattre les formes de base de deux familles."""
    first = first_factory.create_base()
    second = second_factory.create_base()
    print("Testing battle")
    print(first.describe())
    print("vs.")
    print(second.describe())
    print("fight!")
    print(first.attack())
    print(second.attack())


def main() -> None:
    flame_factory = FlameFactory()
    transform_factory = TransformCreatureFactory()
    test_factory(flame_factory)
    test_factory(transform_factory)
    fight(flame_factory, transform_factory)


if __name__ == "__main__":
    main()

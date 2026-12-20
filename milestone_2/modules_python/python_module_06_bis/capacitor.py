"""Test de la capacité de transformation des créatures."""

from ex3 import TransformCreatureFactory
from ex3.capability import TransformCapability


def main() -> None:
    factory = TransformCreatureFactory()
    creatures = (factory.create_base(), factory.create_evolved())
    print("Testing Creature with transform capability")
    for label, creature in zip(("base", "evolved"), creatures):
        print(f"{label}:")
        if not isinstance(creature, TransformCapability):
            raise TypeError(f"Creature '{creature.name}' cannot transform")
        print(creature.describe())
        print(creature.attack())
        print(creature.transform())
        print(creature.attack())
        print(creature.revert())


if __name__ == "__main__":
    main()

"""Test de la capacité de transformation des créatures."""

from ex3 import TransformCreatureFactory
from ex3.capability import TransformCapability


def main() -> None:
    factory = TransformCreatureFactory()
    creatures = (factory.create_base(), factory.create_evolved())
    print("Testing Creature with transform capability")
    for label, creature in zip(("base", "evolved"), creatures):
        print(f"{label}:")
        # La fabrique annonce un Creature. isinstance vérifie la capacité et
        # permet aussi à mypy d'autoriser ensuite les appels transform/revert.
        if not isinstance(creature, TransformCapability):
            raise TypeError(f"Creature '{creature.name}' cannot transform")
        print(creature.describe())
        print(creature.attack())
        print(creature.transform())
        # Le même appel produit maintenant une attaque différente, car
        # transform a modifié l'état interne consulté par attack.
        print(creature.attack())
        print(creature.revert())


if __name__ == "__main__":
    main()

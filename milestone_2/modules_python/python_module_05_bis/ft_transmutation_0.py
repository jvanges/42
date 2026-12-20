"""Teste une recette située dans un sous-paquet."""

import alchemy.transmutation.recipes


def main() -> None:
    """Invoque la recette par son chemin de module absolu."""
    print("=== Transmutation 0 ===")
    print("Using file alchemy/transmutation/recipes.py directly")
    result = alchemy.transmutation.recipes.lead_to_gold()
    print(f"Testing lead to gold: {result}")


if __name__ == "__main__":
    main()

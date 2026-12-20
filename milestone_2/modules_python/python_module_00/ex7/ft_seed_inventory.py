def ft_seed_inventory(seed_type: str, quantity: int, unit: str) -> None:
    """Affiche le stock de semences selon l'unité choisie."""
    # La première lettre du nom est mise en majuscule pour l'affichage.
    seed_name = seed_type.capitalize()
    # Chaque unité reconnue possède un message adapté.
    if unit == "packets":
        print(f"{seed_name} seeds: {quantity} packets available")
    elif unit == "grams":
        print(f"{seed_name} seeds: {quantity} grams total")
    elif unit == "area":
        print(f"{seed_name} seeds: covers {quantity} square meters")
    else:
        print("Unknown unit type")

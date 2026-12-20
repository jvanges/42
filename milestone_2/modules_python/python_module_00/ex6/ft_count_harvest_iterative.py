def ft_count_harvest_iterative() -> None:
    """Affiche chaque jour jusqu'à la récolte avec une boucle."""
    days = int(input("Days until harvest: "))
    # La borne days + 1 permet à range d'inclure le dernier jour.
    for day in range(1, days + 1):
        print(f"Day {day}")
    print("Harvest time!")

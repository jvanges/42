def ft_count_harvest_recursive() -> None:
    """Affiche les jours jusqu'à la récolte par récursivité."""
    days = int(input("Days until harvest: "))

    def count_days(day: int) -> None:
        """Affiche le jour courant, puis passe au jour suivant."""
        # Lorsque day dépasse days, les appels récursifs s'arrêtent.
        if day <= days:
            print(f"Day {day}")
            count_days(day + 1)

    count_days(1)
    print("Harvest time!")

def ft_water_reminder() -> None:
    """Rappelle d'arroser les plantes après plus de deux jours."""
    days = int(input("Days since last watering: "))
    # Deux jours sans arrosage ou moins ne déclenchent pas le rappel.
    if days > 2:
        print("Water the plants!")
    else:
        print("Plants are fine")

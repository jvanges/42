def ft_plant_age() -> None:
    """Indique si une plante est assez âgée pour être récoltée."""
    age = int(input("Enter plant age in days: "))
    # Le seuil de récolte est fixé à plus de 60 jours.
    if age > 60:
        print("Plant is ready to harvest!")
    else:
        print("Plant needs more time to grow.")

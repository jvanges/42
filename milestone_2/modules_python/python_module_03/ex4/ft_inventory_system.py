"""Construit et analyse un inventaire à partir des arguments."""

import sys


def parse_inventory(parameters: list[str]) -> dict[str, int]:
    """Retient le premier exemplaire valide de chaque objet."""
    inventory: dict[str, int] = {}
    # Le dictionnaire associe chaque nom d'objet à une quantité entière.
    for parameter in parameters:
        parts = parameter.split(":")
        if len(parts) != 2 or not parts[0] or not parts[1]:
            print(f"Error - invalid parameter '{parameter}'")
            continue

        item, quantity_text = parts
        if item in inventory:
            print(f"Redundant item '{item}' - discarding")
            continue
        try:
            inventory[item] = int(quantity_text)
        except ValueError as error:
            print(f"Quantity error for '{item}': {error}")
    return inventory


def print_quantities(inventory: dict[str, int], total: int) -> None:
    """Affiche la proportion de chaque objet si le total le permet."""
    if total == 0:
        return
    for item in inventory.keys():
        percentage = round(inventory[item] * 100 / total, 1)
        print(f"Item {item} represents {percentage}%")


def print_extremes(inventory: dict[str, int]) -> None:
    """Affiche les extrêmes en conservant le premier en cas d'égalité."""
    if not inventory:
        return

    items = list(inventory.keys())
    most_abundant = items[0]
    least_abundant = items[0]
    for item in items[1:]:
        if inventory[item] > inventory[most_abundant]:
            most_abundant = item
        if inventory[item] < inventory[least_abundant]:
            least_abundant = item
    print(
        f"Item most abundant: {most_abundant} "
        f"with quantity {inventory[most_abundant]}"
    )
    print(
        f"Item least abundant: {least_abundant} "
        f"with quantity {inventory[least_abundant]}"
    )


def main() -> None:
    """Analyse l'inventaire initial puis ajoute un objet magique."""
    print("=== Inventory System Analysis ===")
    inventory = parse_inventory(sys.argv[1:])
    print(f"Got inventory: {inventory}")
    print(f"Item list: {list(inventory.keys())}")

    # values() parcourt les quantités, tandis que keys() parcourt les objets.
    total = sum(inventory.values())
    print(f"Total quantity of the {len(inventory)} items: {total}")
    print_quantities(inventory, total)
    print_extremes(inventory)

    inventory.update({"magic_item": 1})
    print(f"Updated inventory: {inventory}")


if __name__ == "__main__":
    main()

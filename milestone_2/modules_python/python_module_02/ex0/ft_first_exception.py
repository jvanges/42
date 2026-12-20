def input_temperature(temp_str: str) -> int:
    """Convertit une donnée textuelle en température entière."""
    return int(temp_str)


def test_temperature() -> None:
    """Teste la validation avec une donnée valide puis invalide."""
    print("=== Garden Temperature ===")
    # La liste permet de tester successivement une entrée valide et invalide.
    for temp_str in ["25", "abc"]:
        print(f"Input data is '{temp_str}'")
        try:
            temperature = input_temperature(temp_str)
        except ValueError as error:
            # L'exception est interceptée pour laisser la boucle continuer.
            print(f"Caught input_temperature error: {error}")
        else:
            # Ce bloc ne s'exécute que si la conversion a réussi.
            print(f"Temperature is now {temperature}°C")
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    test_temperature()

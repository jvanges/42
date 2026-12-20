def input_temperature(temp_str: str) -> int:
    """Convertit et valide une température adaptée aux plantes."""
    temperature = int(temp_str)
    if temperature > 40:
        raise ValueError(
            f"{temperature}°C is too hot for plants (max 40°C)"
        )
    if temperature < 0:
        raise ValueError(
            f"{temperature}°C is too cold for plants (min 0°C)"
        )
    return temperature


def test_temperature() -> None:
    """Teste les données valides, illisibles et hors limites."""
    print("=== Garden Temperature Checker ===")
    for temp_str in ["25", "abc", "100", "-50"]:
        print(f"Input data is '{temp_str}'")
        try:
            temperature = input_temperature(temp_str)
        except ValueError as error:
            print(f"Caught input_temperature error: {error}")
        else:
            print(f"Temperature is now {temperature}°C")
    print("All tests completed - program didn't crash!")


if __name__ == "__main__":
    test_temperature()

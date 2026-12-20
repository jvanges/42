"""Processeurs de données polymorphes du Code Nexus."""

from abc import ABC, abstractmethod
from typing import Any


class DataProcessor(ABC):
    """Interface commune et file de données premier entré, premier sorti."""

    def __init__(self, name: str) -> None:
        self.name = name
        self._data: list[tuple[int, str]] = []
        self._total_processed = 0

    @abstractmethod
    def validate(self, data: Any) -> bool:
        """Indique si le processeur accepte les données fournies."""

    @abstractmethod
    def ingest(self, data: Any) -> None:
        """Traite et stocke les données fournies."""

    def _store(self, values: list[str]) -> None:
        # Le rang est définitif : il ne change pas après une extraction.
        for value in values:
            self._data.append((self._total_processed, value))
            self._total_processed += 1

    def output(self) -> tuple[int, str]:
        """Extrait la plus ancienne donnée et son rang de traitement."""
        if not self._data:
            raise IndexError("No ingested data available")
        # L'indice 0 implémente une file FIFO : premier entré, premier sorti.
        return self._data.pop(0)

    @property
    def total_processed(self) -> int:
        """Nombre total de données ingérées depuis la création."""
        return self._total_processed

    @property
    def remaining(self) -> int:
        """Nombre de données encore stockées."""
        return len(self._data)


class NumericProcessor(DataProcessor):
    """Processeur des nombres et des listes de nombres."""

    def __init__(self) -> None:
        super().__init__("Numeric Processor")

    def validate(self, data: Any) -> bool:
        if isinstance(data, (int, float)):
            return True
        return isinstance(data, list) and all(
            isinstance(item, (int, float)) for item in data
        )

    def ingest(self, data: int | float | list[int | float]) -> None:
        if not self.validate(data):
            raise ValueError("Improper numeric data")
        items = data if isinstance(data, list) else [data]
        self._store([str(item) for item in items])


class TextProcessor(DataProcessor):
    """Processeur des chaînes et des listes de chaînes."""

    def __init__(self) -> None:
        super().__init__("Text Processor")

    def validate(self, data: Any) -> bool:
        if isinstance(data, str):
            return True
        return isinstance(data, list) and all(
            isinstance(item, str) for item in data
        )

    def ingest(self, data: str | list[str]) -> None:
        if not self.validate(data):
            raise ValueError("Improper text data")
        items = data if isinstance(data, list) else [data]
        self._store(items.copy())


class LogProcessor(DataProcessor):
    """Processeur des journaux représentés par des dictionnaires."""

    def __init__(self) -> None:
        super().__init__("Log Processor")

    def validate(self, data: Any) -> bool:
        if self._is_log_entry(data):
            return True
        return isinstance(data, list) and all(
            self._is_log_entry(item) for item in data
        )

    @staticmethod
    def _is_log_entry(data: Any) -> bool:
        return isinstance(data, dict) and all(
            isinstance(key, str) and isinstance(value, str)
            for key, value in data.items()
        )

    def ingest(self, data: dict[str, str] | list[dict[str, str]]) -> None:
        if not self.validate(data):
            raise ValueError("Improper log data")
        entries = [data] if isinstance(data, dict) else data
        self._store([": ".join(entry.values()) for entry in entries])


def main() -> None:
    """Teste les validations, les erreurs et les sorties FIFO."""
    print("=== Code Nexus - Data Processor ===")

    print("Testing Numeric Processor...")
    numeric = NumericProcessor()
    print(f"Trying to validate input '42': {numeric.validate(42)}")
    print(f"Trying to validate input 'Hello': {numeric.validate('Hello')}")
    print("Test invalid ingestion of string 'foo' without prior validation:")
    try:
        numeric.ingest("foo")
    except ValueError as error:
        print(f"Got exception: {error}")
    numbers: list[int | float] = [1, 2, 3, 4, 5]
    print(f"Processing data: {numbers}")
    numeric.ingest(numbers)
    print("Extracting 3 values...")
    for _ in range(3):
        rank, value = numeric.output()
        print(f"Numeric value {rank}: {value}")

    print("Testing Text Processor...")
    text = TextProcessor()
    print(f"Trying to validate input '42': {text.validate(42)}")
    print(f"Trying to validate input 'Hello': {text.validate('Hello')}")
    words = ["Hello", "Nexus", "World"]
    print(f"Processing data: {words}")
    text.ingest(words)
    print("Extracting 1 value...")
    rank, value = text.output()
    print(f"Text value {rank}: {value}")

    print("Testing Log Processor...")
    logs = LogProcessor()
    print(f"Trying to validate input 'Hello': {logs.validate('Hello')}")
    valid_log = {"log_level": "INFO", "log_message": "Ready"}
    print(f"Trying to validate input '{valid_log}': "
          f"{logs.validate(valid_log)}")
    entries = [
        {
            "log_level": "NOTICE",
            "log_message": "Connection to server",
        },
        {
            "log_level": "ERROR",
            "log_message": "Unauthorized access!!",
        },
    ]
    print(f"Processing data: {entries}")
    logs.ingest(entries)
    print("Extracting 2 values...")
    for _ in range(2):
        rank, value = logs.output()
        print(f"Log entry {rank}: {value}")


if __name__ == "__main__":
    main()

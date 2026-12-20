"""Routage polymorphe d'un flux de données hétérogène."""

from typing import Any

from data_processor import (
    DataProcessor,
    LogProcessor,
    NumericProcessor,
    TextProcessor,
)


class DataStream:
    """Envoie chaque élément au premier processeur compatible."""

    def __init__(self) -> None:
        self._processors: list[DataProcessor] = []

    def register_processor(self, proc: DataProcessor) -> None:
        """Ajoute un processeur au flux."""
        self._processors.append(proc)

    def process_stream(self, stream: list[Any]) -> None:
        """Traite chaque élément sans interrompre le flux en cas d'erreur."""
        for element in stream:
            for processor in self._processors:
                # Python appelle la méthode validate de la classe concrète :
                # le polymorphisme sélectionne ainsi le bon comportement.
                if processor.validate(element):
                    try:
                        processor.ingest(element)
                    except ValueError as error:
                        print(f"DataStream error - {error}")
                    # Un élément est confié à un seul processeur.
                    break
            # Ce else appartient au for : il s'exécute sans break, donc
            # uniquement lorsqu'aucun processeur n'a accepté l'élément.
            else:
                print(
                    "DataStream error - Can't process element in stream: "
                    f"{element}"
                )

    def print_processors_stats(self) -> None:
        """Affiche les compteurs de chaque processeur enregistré."""
        print("== DataStream statistics ==")
        if not self._processors:
            print("No processor found, no data")
            return
        for processor in self._processors:
            print(
                f"{processor.name}: total {processor.total_processed} "
                f"items processed, remaining {processor.remaining} "
                "on processor"
            )


def consume(processor: DataProcessor, count: int) -> None:
    """Consomme au maximum count éléments d'un processeur."""
    for _ in range(min(count, processor.remaining)):
        processor.output()


def main() -> None:
    """Démontre l'enregistrement progressif des processeurs."""
    print("=== Code Nexus - Data Stream ===")
    print("Initialize Data Stream...")
    stream = DataStream()
    stream.print_processors_stats()

    numeric = NumericProcessor()
    print("Registering Numeric Processor")
    stream.register_processor(numeric)
    batch: list[Any] = [
        "Hello world",
        [3.14, -1, 2.71],
        [
            {
                "log_level": "WARNING",
                "log_message": "Telnet access! Use ssh instead",
            },
            {
                "log_level": "INFO",
                "log_message": "User wil is connected",
            },
        ],
        42,
        ["Hi", "five"],
    ]
    print(f"Send first batch of data on stream: {batch}")
    stream.process_stream(batch)
    stream.print_processors_stats()

    print("Registering other data processors")
    text = TextProcessor()
    logs = LogProcessor()
    stream.register_processor(text)
    stream.register_processor(logs)
    print("Send the same batch again")
    stream.process_stream(batch)
    stream.print_processors_stats()

    print(
        "Consume some elements from the data processors: "
        "Numeric 3, Text 2, Log 1"
    )
    consume(numeric, 3)
    consume(text, 2)
    consume(logs, 1)
    stream.print_processors_stats()


if __name__ == "__main__":
    main()

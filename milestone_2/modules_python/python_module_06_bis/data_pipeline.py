"""Pipeline de données avec export par typage structurel."""

from typing import Any, Protocol

from data_processor import (
    DataProcessor,
    LogProcessor,
    NumericProcessor,
    TextProcessor,
)


# Un Protocol décrit une structure attendue, pas une famille d'héritage.
# Une classe est donc compatible si elle possède cette méthode, même sans
# hériter d'ExportPlugin : c'est le principe du typage structurel.
class ExportPlugin(Protocol):
    """Contrat structurel attendu des modules d'export."""

    def process_output(self, data: list[tuple[int, str]]) -> None:
        """Exporte des couples constitués d'un rang et d'une valeur."""
        ...


class CSVExportPlugin:
    """Exporte les valeurs sous forme d'une ligne CSV."""

    @staticmethod
    def _escape(value: str) -> str:
        # Les virgules et retours à la ligne imposent des guillemets autour
        # du champ ; chaque guillemet interne est doublé selon le format CSV.
        if any(character in value for character in (",", '"', "\n", "\r")):
            return '"' + value.replace('"', '""') + '"'
        return value

    def process_output(self, data: list[tuple[int, str]]) -> None:
        print("CSV Output:")
        print(",".join(self._escape(value) for _, value in data))


class JSONExportPlugin:
    """Exporte les valeurs sous forme d'un objet JSON."""

    @staticmethod
    def _escape(value: str) -> str:
        # Le sujet interdit le module json : on échappe donc manuellement les
        # caractères qui pourraient casser la chaîne JSON produite.
        replacements = {
            "\\": "\\\\",
            '"': '\\"',
            "\b": "\\b",
            "\f": "\\f",
            "\n": "\\n",
            "\r": "\\r",
            "\t": "\\t",
        }
        escaped = []
        for character in value:
            if character in replacements:
                escaped.append(replacements[character])
            elif ord(character) < 32:
                escaped.append(f"\\u{ord(character):04x}")
            else:
                escaped.append(character)
        return "".join(escaped)

    def process_output(self, data: list[tuple[int, str]]) -> None:
        fields = [
            f'"item_{rank}": "{self._escape(value)}"'
            for rank, value in data
        ]
        print("JSON Output:")
        print("{" + ", ".join(fields) + "}")


class DataStream:
    """Route les entrées et distribue les sorties aux modules d'export."""

    def __init__(self) -> None:
        self._processors: list[DataProcessor] = []

    def register_processor(self, proc: DataProcessor) -> None:
        self._processors.append(proc)

    def process_stream(self, stream: list[Any]) -> None:
        for element in stream:
            for processor in self._processors:
                if processor.validate(element):
                    try:
                        processor.ingest(element)
                    except ValueError as error:
                        print(f"DataStream error - {error}")
                    break
            else:
                print(
                    "DataStream error - Can't process element in stream: "
                    f"{element}"
                )

    def output_pipeline(self, nb: int, plugin: ExportPlugin) -> None:
        """Consomme nb éléments par processeur et les transmet au module."""
        for processor in self._processors:
            # min évite de lire un processeur vide. Chaque output retire une
            # valeur, mais conserve son rang global dans les clés JSON.
            output = [
                processor.output()
                for _ in range(min(nb, processor.remaining))
            ]
            # Seule la méthode process_output compte : le plugin concret peut
            # produire du CSV, du JSON ou un autre format sans modifier
            # le code du pipeline.
            plugin.process_output(output)

    def print_processors_stats(self) -> None:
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


def main() -> None:
    """Démontre les exports CSV et JSON et la conservation des rangs."""
    print("=== Code Nexus - Data Pipeline ===")
    print("Initialize Data Stream...")
    stream = DataStream()
    stream.print_processors_stats()

    print("Registering Processors")
    stream.register_processor(NumericProcessor())
    stream.register_processor(TextProcessor())
    stream.register_processor(LogProcessor())
    first_batch: list[Any] = [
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
    print(f"Send first batch of data on stream: {first_batch}")
    stream.process_stream(first_batch)
    stream.print_processors_stats()

    print("Send 3 processed data from each processor to a CSV plugin:")
    stream.output_pipeline(3, CSVExportPlugin())
    stream.print_processors_stats()

    second_batch: list[Any] = [
        21,
        ["I love AI", "LLMs are wonderful", "Stay healthy"],
        [
            {"log_level": "ERROR", "log_message": "500 server crash"},
            {
                "log_level": "NOTICE",
                "log_message": "Certificate expires in 10 days",
            },
        ],
        [32, 42, 64, 84, 128, 168],
        "World hello",
    ]
    print(f"Send another batch of data: {second_batch}")
    stream.process_stream(second_batch)
    stream.print_processors_stats()

    print("Send 5 processed data from each processor to a JSON plugin:")
    stream.output_pipeline(5, JSONExportPlugin())
    stream.print_processors_stats()


if __name__ == "__main__":
    main()

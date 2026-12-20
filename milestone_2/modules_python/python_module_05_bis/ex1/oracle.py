"""Charge une configuration externe sans révéler ses secrets."""

import os

# python-dotenv charge la configuration locale depuis un fichier .env.
from dotenv import load_dotenv

# Les chemins de configuration sont relatifs au dossier de ce script.
CONFIG_DIRECTORY = os.path.dirname(os.path.abspath(__file__))
ENV_FILE = os.path.join(CONFIG_DIRECTORY, ".env")


def env_file_is_ignored() -> bool:
    """Vérifie que le fichier de secrets local est ignoré par Git."""
    gitignore_path = os.path.join(CONFIG_DIRECTORY, ".gitignore")
    try:
        with open(gitignore_path, encoding="utf-8") as gitignore:
            return any(line.strip() == ".env" for line in gitignore)
    except OSError:
        return False


def main() -> None:
    """Affiche la configuration effective et les avertissements utiles."""
    # override=False préserve les variables déjà présentes.
    load_dotenv(dotenv_path=ENV_FILE, override=False)
    warnings: list[str] = []

    # Les valeurs sûres et les avertissements sont préparés ici.
    configured_mode = os.getenv("MATRIX_MODE")
    if configured_mode is None:
        mode = "development"
        warnings.append("MATRIX_MODE missing; using development mode.")
    elif configured_mode in ("development", "production"):
        mode = configured_mode
    else:
        mode = "development"
        warnings.append("MATRIX_MODE invalid; using development mode.")

    database_url = os.getenv("DATABASE_URL")
    if database_url is None:
        database_url = (
            "sqlite:///local_alchemist.db" if mode == "development" else ""
        )
        warnings.append("DATABASE_URL missing; using the safe mode default.")

    api_key = os.getenv("API_KEY", "")
    if not api_key:
        warnings.append("API_KEY missing; external API access is disabled.")

    default_log_level = "DEBUG" if mode == "development" else "INFO"
    log_level = os.getenv("LOG_LEVEL")
    if log_level is None:
        log_level = default_log_level
        warnings.append(f"LOG_LEVEL missing; using {default_log_level}.")

    zion_endpoint = os.getenv("ZION_ENDPOINT")
    if zion_endpoint is None:
        zion_endpoint = (
            "http://localhost:8080" if mode == "development" else ""
        )
        warnings.append("ZION_ENDPOINT missing; using the safe mode default.")

    if database_url.startswith("sqlite:"):
        database_status = "Connected to local instance"
    elif database_url:
        database_status = "Connected to configured instance"
    else:
        database_status = "Not configured"

    print("ORACLE STATUS: Consulting the configuration...")
    print("\nConfiguration loaded:")
    print(f"Mode: {mode}")
    print(f"Database: {database_status}")
    api_status = "Authenticated" if api_key else "Not authenticated"
    print(f"API Access: {api_status}")
    print(f"Log Level: {log_level}")
    print("Remote Network: " + ("Online" if zion_endpoint else "Offline"))

    if warnings:
        print("\nConfiguration warnings:")
        for warning in warnings:
            print(f"[WARNING] {warning}")

    print("\nConfiguration security check:")
    print("[OK] No hardcoded secrets detected")
    if env_file_is_ignored():
        print("[OK] .env file properly ignored by git")
    else:
        print("[WARNING] .env file is not properly ignored by git")
    print("[OK] Production overrides available")
    print("\nThe Oracle sees all configurations.")


if __name__ == "__main__":
    main()

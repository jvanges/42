"""Inspecte l’environnement Python et guide sa mise en isolation."""

import os
import site
import sys


def package_installation_path() -> str:
    """Retourne le dossier d’installation des paquets de l’interpréteur."""
    paths = site.getsitepackages()
    if paths:
        return paths[0]
    return site.getusersitepackages()


def main() -> None:
    """Affiche l’état de l’environnement virtuel courant."""
    in_virtual_environment = sys.prefix != sys.base_prefix

    if not in_virtual_environment:
        print("LABORATORY STATUS: You are working in the open")
        print(f"Current Python: {sys.executable}")
        print("Virtual Environment: None detected")
        print(f"Global reagent path: {package_installation_path()}")
        print("\nWARNING: You are in the global environment!")
        print("Every reagent you install here leaks into the whole system.")
        print("\nTo seal the laboratory, run:")
        print("python3 -m venv lab_env")
        print("source lab_env/bin/activate   # On Unix")
        print("lab_env\\Scripts\\activate     # On Windows")
        print("\nThen run this program again.")
        return

    environment_path = os.path.normpath(sys.prefix)
    print("LABORATORY STATUS: The laboratory is sealed")
    print(f"Current Python: {sys.executable}")
    print(f"Virtual Environment: {os.path.basename(environment_path)}")
    print(f"Environment Path: {environment_path}")
    print("\nSUCCESS: You are working in an isolated environment!")
    print("Safe to install reagents without affecting")
    print("the global system.")
    print("\nReagent installation path:")
    print(package_installation_path())


if __name__ == "__main__":
    main()

"""Interface publique du paquet alchemy."""

# Le réexport rend create_air accessible directement comme alchemy.create_air.
from .elements import create_air as create_air

# __all__ limite aussi les noms exportés par « from alchemy import * ».
__all__ = ["create_air"]

"""Interface publique du grimoire lumineux."""

# Ce réexport évite aux appelants d’importer directement light_spellbook.
from .light_spellbook import light_spell_record as light_spell_record

__all__ = ["light_spell_record"]

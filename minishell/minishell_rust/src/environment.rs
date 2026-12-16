use std::collections::BTreeMap;

#[derive(Clone, Debug)]
pub struct Environnement {
    /// `None` représente une variable exportée sans valeur (`export NOM`).
    variables: BTreeMap<String, Option<String>>,
}

impl Environnement {
    pub fn depuis_processus() -> Self {
        let variables = std::env::vars_os()
            .map(|(nom, valeur)| {
                (
                    nom.to_string_lossy().into_owned(),
                    Some(valeur.to_string_lossy().into_owned()),
                )
            })
            .collect();
        Self { variables }
    }

    #[cfg(test)]
    pub fn vide() -> Self {
        Self {
            variables: BTreeMap::new(),
        }
    }

    pub fn valeur(&self, nom: &str) -> Option<&str> {
        self.variables.get(nom)?.as_deref()
    }

    pub fn definir(&mut self, nom: String, valeur: String) {
        self.variables.insert(nom, Some(valeur));
    }

    pub fn exporter_sans_valeur(&mut self, nom: String) {
        self.variables.entry(nom).or_insert(None);
    }

    pub fn retirer(&mut self, nom: &str) {
        self.variables.remove(nom);
    }

    pub fn iterer(&self) -> impl Iterator<Item = (&String, &Option<String>)> {
        self.variables.iter()
    }
}

pub fn identifiant_valide(nom: &str) -> bool {
    let mut caracteres = nom.chars();
    match caracteres.next() {
        Some(c) if c == '_' || c.is_ascii_alphabetic() => {}
        _ => return false,
    }
    caracteres.all(|c| c == '_' || c.is_ascii_alphanumeric())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn valide_les_identifiants_shell() {
        assert!(identifiant_valide("PATH"));
        assert!(identifiant_valide("_A1"));
        assert!(!identifiant_valide("1A"));
        assert!(!identifiant_valide("A-B"));
        assert!(!identifiant_valide(""));
    }

    #[test]
    fn distingue_variable_vide_et_sans_valeur() {
        let mut env = Environnement::vide();
        env.exporter_sans_valeur("A".into());
        env.definir("B".into(), "".into());
        assert_eq!(env.valeur("A"), None);
        assert_eq!(env.valeur("B"), Some(""));
    }
}

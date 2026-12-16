use crate::lexer::Jeton;
use crate::syntax::{Commande, CommandeSimple, Expression, Mot, Redirection, TypeRedirection};

pub fn analyser(jetons: Vec<Jeton>) -> Result<Expression, String> {
    let mut analyseur = Analyseur {
        jetons,
        position: 0,
    };
    let expression = analyseur.expression()?;
    if let Some(jeton) = analyseur.regarder() {
        return Err(format!("jeton inattendu près de « {} »", nom_jeton(jeton)));
    }
    Ok(expression)
}

struct Analyseur {
    jetons: Vec<Jeton>,
    position: usize,
}

impl Analyseur {
    fn regarder(&self) -> Option<&Jeton> {
        self.jetons.get(self.position)
    }

    fn avancer(&mut self) -> Option<Jeton> {
        let jeton = self.jetons.get(self.position)?.clone();
        self.position += 1;
        Some(jeton)
    }

    fn expression(&mut self) -> Result<Expression, String> {
        let mut gauche = self.pipeline()?;
        loop {
            let operateur = match self.regarder() {
                Some(Jeton::Et) => Jeton::Et,
                Some(Jeton::Ou) => Jeton::Ou,
                _ => break,
            };
            self.avancer();
            let droite = self.pipeline()?;
            gauche = if operateur == Jeton::Et {
                Expression::Et(Box::new(gauche), Box::new(droite))
            } else {
                Expression::Ou(Box::new(gauche), Box::new(droite))
            };
        }
        Ok(gauche)
    }

    fn pipeline(&mut self) -> Result<Expression, String> {
        let mut commandes = vec![self.commande()?];
        while matches!(self.regarder(), Some(Jeton::Tube)) {
            self.avancer();
            commandes.push(self.commande()?);
        }
        Ok(Expression::Pipeline(commandes))
    }

    fn commande(&mut self) -> Result<Commande, String> {
        if matches!(self.regarder(), Some(Jeton::ParentheseGauche)) {
            self.avancer();
            if matches!(self.regarder(), Some(Jeton::ParentheseDroite)) {
                return Err("les parenthèses vides ne sont pas valides".into());
            }
            let expression = self.expression()?;
            if !matches!(self.regarder(), Some(Jeton::ParentheseDroite)) {
                return Err("parenthèse fermante manquante".into());
            }
            self.avancer();
            let redirections = self.redirections_apres_groupe()?;
            return Ok(Commande::Groupe {
                expression,
                redirections,
            });
        }
        self.commande_simple().map(Commande::Simple)
    }

    fn redirections_apres_groupe(&mut self) -> Result<Vec<Redirection>, String> {
        let mut redirections = Vec::new();
        while let Some(type_) = type_redirection(self.regarder()) {
            self.avancer();
            let cible = self.cible_redirection()?;
            redirections.push(Redirection { type_, cible });
        }
        Ok(redirections)
    }

    fn commande_simple(&mut self) -> Result<CommandeSimple, String> {
        let mut commande = CommandeSimple {
            mots: Vec::new(),
            redirections: Vec::new(),
        };
        loop {
            match self.regarder() {
                Some(Jeton::Mot(_)) => {
                    if let Some(Jeton::Mot(mot)) = self.avancer() {
                        commande.mots.push(mot);
                    }
                }
                jeton if type_redirection(jeton).is_some() => {
                    let type_ = type_redirection(jeton).expect("type présent");
                    self.avancer();
                    let cible = self.cible_redirection()?;
                    commande.redirections.push(Redirection { type_, cible });
                }
                _ => break,
            }
        }
        if commande.mots.is_empty() && commande.redirections.is_empty() {
            let message = match self.regarder() {
                Some(jeton) => format!("jeton inattendu près de « {} »", nom_jeton(jeton)),
                None => "commande manquante".into(),
            };
            return Err(message);
        }
        Ok(commande)
    }

    fn cible_redirection(&mut self) -> Result<Mot, String> {
        match self.avancer() {
            Some(Jeton::Mot(mot)) => Ok(mot),
            Some(jeton) => Err(format!(
                "nom de fichier attendu avant « {} »",
                nom_jeton(&jeton)
            )),
            None => Err("nom de fichier ou délimiteur manquant".into()),
        }
    }
}

fn type_redirection(jeton: Option<&Jeton>) -> Option<TypeRedirection> {
    match jeton {
        Some(Jeton::Entree) => Some(TypeRedirection::Entree),
        Some(Jeton::Sortie) => Some(TypeRedirection::Sortie),
        Some(Jeton::Ajout) => Some(TypeRedirection::Ajout),
        Some(Jeton::Heredoc) => Some(TypeRedirection::Heredoc),
        _ => None,
    }
}

fn nom_jeton(jeton: &Jeton) -> String {
    match jeton {
        Jeton::Mot(mot) => mot.texte_litteral(),
        Jeton::Tube => "|".into(),
        Jeton::Et => "&&".into(),
        Jeton::Ou => "||".into(),
        Jeton::Entree => "<".into(),
        Jeton::Sortie => ">".into(),
        Jeton::Ajout => ">>".into(),
        Jeton::Heredoc => "<<".into(),
        Jeton::ParentheseGauche => "(".into(),
        Jeton::ParentheseDroite => ")".into(),
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::lexer;

    fn expression(ligne: &str) -> Expression {
        analyser(lexer::analyser(ligne).unwrap()).unwrap()
    }

    #[test]
    fn construit_un_pipeline() {
        let Expression::Pipeline(commandes) = expression("echo a | cat | cat") else {
            panic!("pipeline attendu");
        };
        assert_eq!(commandes.len(), 3);
    }

    #[test]
    fn les_tubes_ont_la_priorite_sur_et_et_ou() {
        let Expression::Ou(gauche, _) = expression("echo a | cat || echo b") else {
            panic!("ou attendu");
        };
        assert!(matches!(*gauche, Expression::Pipeline(_)));
    }

    #[test]
    fn accepte_les_groupes_et_leur_priorite() {
        let Expression::Et(gauche, _) = expression("(echo a || echo b) && echo c") else {
            panic!("et attendu");
        };
        let Expression::Pipeline(commandes) = *gauche else {
            panic!("pipeline attendu");
        };
        assert!(matches!(commandes[0], Commande::Groupe { .. }));
    }

    #[test]
    fn refuse_les_commandes_incompletes() {
        for ligne in ["| echo a", "echo a |", "echo a &&", "echo >", "()"] {
            assert!(
                analyser(lexer::analyser(ligne).unwrap()).is_err(),
                "{ligne}"
            );
        }
    }

    #[test]
    fn accepte_une_commande_constituee_de_redirections() {
        let Expression::Pipeline(commandes) = expression("> sortie < entree") else {
            panic!("pipeline attendu");
        };
        let Commande::Simple(simple) = &commandes[0] else {
            panic!("commande simple attendue");
        };
        assert_eq!(simple.redirections.len(), 2);
    }
}

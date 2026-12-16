use crate::syntax::{Citation, Mot, Symbole};

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum Jeton {
    Mot(Mot),
    Tube,
    Et,
    Ou,
    Entree,
    Sortie,
    Ajout,
    Heredoc,
    ParentheseGauche,
    ParentheseDroite,
}

pub fn analyser(ligne: &str) -> Result<Vec<Jeton>, String> {
    let caracteres: Vec<char> = ligne.chars().collect();
    let mut jetons = Vec::new();
    let mut mot: Option<Mot> = None;
    let mut citation = Citation::Aucune;
    let mut i = 0;

    while i < caracteres.len() {
        let c = caracteres[i];
        if citation != Citation::Aucune {
            if (citation == Citation::Simple && c == '\'')
                || (citation == Citation::Double && c == '"')
            {
                citation = Citation::Aucune;
            } else {
                mot.as_mut()
                    .expect("un mot cité existe")
                    .symboles
                    .push(Symbole {
                        caractere: c,
                        citation,
                    });
            }
            i += 1;
            continue;
        }

        match c {
            '\'' | '"' => {
                let courant = mot.get_or_insert_with(Mot::nouveau);
                courant.contient_citation = true;
                citation = if c == '\'' {
                    Citation::Simple
                } else {
                    Citation::Double
                };
            }
            c if c.is_whitespace() => terminer_mot(&mut mot, &mut jetons),
            '|' => {
                terminer_mot(&mut mot, &mut jetons);
                if caracteres.get(i + 1) == Some(&'|') {
                    jetons.push(Jeton::Ou);
                    i += 1;
                } else {
                    jetons.push(Jeton::Tube);
                }
            }
            '&' => {
                terminer_mot(&mut mot, &mut jetons);
                if caracteres.get(i + 1) == Some(&'&') {
                    jetons.push(Jeton::Et);
                    i += 1;
                } else {
                    return Err("l’opérateur « & » n’est pas pris en charge".into());
                }
            }
            '<' => {
                terminer_mot(&mut mot, &mut jetons);
                if caracteres.get(i + 1) == Some(&'<') {
                    jetons.push(Jeton::Heredoc);
                    i += 1;
                } else {
                    jetons.push(Jeton::Entree);
                }
            }
            '>' => {
                terminer_mot(&mut mot, &mut jetons);
                if caracteres.get(i + 1) == Some(&'>') {
                    jetons.push(Jeton::Ajout);
                    i += 1;
                } else {
                    jetons.push(Jeton::Sortie);
                }
            }
            '(' => {
                terminer_mot(&mut mot, &mut jetons);
                jetons.push(Jeton::ParentheseGauche);
            }
            ')' => {
                terminer_mot(&mut mot, &mut jetons);
                jetons.push(Jeton::ParentheseDroite);
            }
            _ => mot.get_or_insert_with(Mot::nouveau).symboles.push(Symbole {
                caractere: c,
                citation: Citation::Aucune,
            }),
        }
        i += 1;
    }

    if citation != Citation::Aucune {
        return Err("guillemet non fermé".into());
    }
    terminer_mot(&mut mot, &mut jetons);
    Ok(jetons)
}

fn terminer_mot(mot: &mut Option<Mot>, jetons: &mut Vec<Jeton>) {
    if let Some(mot) = mot.take() {
        jetons.push(Jeton::Mot(mot));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn mots(ligne: &str) -> Vec<String> {
        analyser(ligne)
            .unwrap()
            .into_iter()
            .map(|jeton| match jeton {
                Jeton::Mot(mot) => mot.texte_litteral(),
                _ => panic!("jeton inattendu"),
            })
            .collect()
    }

    #[test]
    fn separe_les_operateurs_sans_espaces() {
        let jetons = analyser("echo a|cat&&echo b").unwrap();
        assert!(jetons.contains(&Jeton::Tube));
        assert!(jetons.contains(&Jeton::Et));
        assert_eq!(
            jetons.iter().filter(|j| matches!(j, Jeton::Mot(_))).count(),
            5
        );
    }

    #[test]
    fn les_citations_protegent_les_operateurs() {
        assert_eq!(mots("echo 'a|b' \"c&&d\""), ["echo", "a|b", "c&&d"]);
    }

    #[test]
    fn conserve_un_mot_vide_cite() {
        let jetons = analyser("''").unwrap();
        match &jetons[0] {
            Jeton::Mot(mot) => {
                assert!(mot.symboles.is_empty());
                assert!(mot.contient_citation);
            }
            _ => panic!("mot attendu"),
        }
    }

    #[test]
    fn detecte_les_guillemets_non_fermes() {
        assert!(analyser("echo 'abc").is_err());
        assert!(analyser("echo \"abc").is_err());
    }

    #[test]
    fn reconnait_toutes_les_redirections() {
        let jetons = analyser("< << > >>").unwrap();
        assert_eq!(
            jetons,
            [Jeton::Entree, Jeton::Heredoc, Jeton::Sortie, Jeton::Ajout]
        );
    }
}

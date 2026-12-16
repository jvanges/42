use crate::environment::Environnement;
use crate::syntax::{Citation, Mot, Symbole};

pub fn developper_mot(mot: &Mot, env: &Environnement, dernier_code: i32) -> Vec<String> {
    let symboles = developper_variables(&mot.symboles, env, dernier_code);
    let champs = decouper_champs(symboles);
    if champs.is_empty() {
        return if mot.contient_citation {
            vec![String::new()]
        } else {
            Vec::new()
        };
    }
    champs
        .into_iter()
        .flat_map(|symboles| {
            developper_joker(&Mot {
                symboles,
                contient_citation: mot.contient_citation,
            })
        })
        .collect()
}

/// Les espaces littéraux hors citation ont déjà été traités par le lexer.
/// Ceux qui subsistent ici proviennent donc d’une expansion non citée.
fn decouper_champs(symboles: Vec<Symbole>) -> Vec<Vec<Symbole>> {
    let mut champs = Vec::new();
    let mut courant = Vec::new();
    for symbole in symboles {
        if symbole.citation == Citation::Aucune && matches!(symbole.caractere, ' ' | '\t' | '\n') {
            if !courant.is_empty() {
                champs.push(std::mem::take(&mut courant));
            }
        } else {
            courant.push(symbole);
        }
    }
    if !courant.is_empty() {
        champs.push(courant);
    }
    champs
}

pub fn developper_ligne_heredoc(ligne: &str, env: &Environnement, dernier_code: i32) -> String {
    let symboles: Vec<Symbole> = ligne
        .chars()
        .map(|caractere| Symbole {
            caractere,
            citation: Citation::Aucune,
        })
        .collect();
    developper_variables(&symboles, env, dernier_code)
        .iter()
        .map(|s| s.caractere)
        .collect()
}

fn developper_variables(
    symboles: &[Symbole],
    env: &Environnement,
    dernier_code: i32,
) -> Vec<Symbole> {
    let mut resultat = Vec::new();
    let mut i = 0;
    while i < symboles.len() {
        let symbole = &symboles[i];
        if symbole.caractere != '$' || symbole.citation == Citation::Simple {
            resultat.push(symbole.clone());
            i += 1;
            continue;
        }

        if symboles.get(i + 1).map(|s| s.caractere) == Some('?')
            && symboles[i + 1].citation != Citation::Simple
        {
            ajouter_texte(&mut resultat, &dernier_code.to_string(), symbole.citation);
            i += 2;
            continue;
        }

        let suivant = match symboles.get(i + 1) {
            Some(s) if s.citation != Citation::Simple => s,
            _ => {
                resultat.push(symbole.clone());
                i += 1;
                continue;
            }
        };
        if !(suivant.caractere == '_' || suivant.caractere.is_ascii_alphabetic()) {
            resultat.push(symbole.clone());
            i += 1;
            continue;
        }

        let mut fin = i + 2;
        while fin < symboles.len()
            && symboles[fin].citation != Citation::Simple
            && (symboles[fin].caractere == '_' || symboles[fin].caractere.is_ascii_alphanumeric())
        {
            fin += 1;
        }
        let nom: String = symboles[i + 1..fin].iter().map(|s| s.caractere).collect();
        if let Some(valeur) = env.valeur(&nom) {
            ajouter_texte(&mut resultat, valeur, symbole.citation);
        }
        i = fin;
    }
    resultat
}

fn ajouter_texte(resultat: &mut Vec<Symbole>, texte: &str, citation: Citation) {
    resultat.extend(texte.chars().map(|caractere| Symbole {
        caractere,
        citation,
    }));
}

fn developper_joker(mot: &Mot) -> Vec<String> {
    let contient_joker = mot
        .symboles
        .iter()
        .any(|s| s.caractere == '*' && s.citation == Citation::Aucune);
    let texte = mot.texte_litteral();
    if !contient_joker || texte.contains('/') {
        return vec![texte];
    }

    let motif: Vec<Symbole> = mot.symboles.clone();
    let accepte_caches = motif.first().map(|s| s.caractere) == Some('.');
    let mut correspondances: Vec<String> = match std::fs::read_dir(".") {
        Ok(entrees) => entrees
            .filter_map(Result::ok)
            .map(|entree| entree.file_name().to_string_lossy().into_owned())
            .filter(|nom| accepte_caches || !nom.starts_with('.'))
            .filter(|nom| correspond(&motif, nom))
            .collect(),
        Err(_) => return vec![texte],
    };
    correspondances.sort();
    if correspondances.is_empty() {
        vec![texte]
    } else {
        correspondances
    }
}

fn correspond(motif: &[Symbole], nom: &str) -> bool {
    let caracteres: Vec<char> = nom.chars().collect();
    let mut precedente = vec![false; caracteres.len() + 1];
    precedente[0] = true;

    for symbole in motif {
        let mut courante = vec![false; caracteres.len() + 1];
        if symbole.caractere == '*' && symbole.citation == Citation::Aucune {
            courante[0] = precedente[0];
            for j in 1..=caracteres.len() {
                courante[j] = precedente[j] || courante[j - 1];
            }
        } else {
            for j in 1..=caracteres.len() {
                courante[j] = precedente[j - 1] && symbole.caractere == caracteres[j - 1];
            }
        }
        precedente = courante;
    }
    precedente[caracteres.len()]
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::lexer::{self, Jeton};

    fn mot(texte: &str) -> Mot {
        match lexer::analyser(texte).unwrap().remove(0) {
            Jeton::Mot(mot) => mot,
            _ => panic!("mot attendu"),
        }
    }

    fn environnement() -> Environnement {
        let mut env = Environnement::vide();
        env.definir("NOM".into(), "monde".into());
        env.definir("VIDE".into(), "".into());
        env
    }

    #[test]
    fn developpe_une_variable_et_le_dernier_code() {
        let env = environnement();
        assert_eq!(developper_mot(&mot("$NOM"), &env, 0), ["monde"]);
        assert_eq!(developper_mot(&mot("x$?y"), &env, 42), ["x42y"]);
    }

    #[test]
    fn les_simples_guillemets_bloquent_tout() {
        let env = environnement();
        assert_eq!(developper_mot(&mot("'$NOM'"), &env, 0), ["$NOM"]);
    }

    #[test]
    fn les_doubles_guillemets_autorisent_les_variables() {
        let env = environnement();
        assert_eq!(developper_mot(&mot("\"$NOM\""), &env, 0), ["monde"]);
    }

    #[test]
    fn supprime_un_mot_non_cite_devenu_vide() {
        let env = environnement();
        assert!(developper_mot(&mot("$ABSENT"), &env, 0).is_empty());
        assert_eq!(developper_mot(&mot("\"$ABSENT\""), &env, 0), [""]);
        assert_eq!(developper_mot(&mot("$VIDE"), &env, 0), Vec::<String>::new());
    }

    #[test]
    fn decoupe_uniquement_les_expansions_non_citees() {
        let mut env = environnement();
        env.definir("PHRASE".into(), " a  b\tc ".into());
        assert_eq!(developper_mot(&mot("$PHRASE"), &env, 0), ["a", "b", "c"]);
        assert_eq!(developper_mot(&mot("\"$PHRASE\""), &env, 0), [" a  b\tc "]);
        assert_eq!(
            developper_mot(&mot("x$PHRASE"), &env, 0),
            ["x", "a", "b", "c"]
        );
    }

    #[test]
    fn un_dollar_isole_reste_litteral() {
        let env = environnement();
        assert_eq!(developper_mot(&mot("$ $1 $-"), &env, 0), ["$"]);
        assert_eq!(developper_mot(&mot("$1"), &env, 0), ["$1"]);
    }

    #[test]
    fn verifie_le_joker_sans_dependre_du_disque() {
        assert!(correspond(&mot("*").symboles, "abc"));
        assert!(correspond(&mot("a*c").symboles, "abbbc"));
        assert!(!correspond(&mot("a*c").symboles, "abbd"));
        assert!(!correspond(&mot("'*'").symboles, "abc"));
        assert!(correspond(&mot("'*'").symboles, "*"));
    }
}

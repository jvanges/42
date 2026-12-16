use crate::environment::{identifiant_valide, Environnement};
use std::io::Write;

pub struct ResultatIntegree {
    pub code: i32,
    pub sortie_demandee: Option<i32>,
}

impl ResultatIntegree {
    fn code(code: i32) -> Self {
        Self {
            code,
            sortie_demandee: None,
        }
    }
}

pub fn est_integree(nom: &str) -> bool {
    matches!(
        nom,
        "echo" | "cd" | "pwd" | "export" | "unset" | "env" | "exit"
    )
}

pub fn executer(
    arguments: &[String],
    env: &mut Environnement,
    dernier_code: i32,
    sortie: &mut dyn Write,
) -> ResultatIntegree {
    let nom = arguments[0].as_str();
    let parametres = &arguments[1..];
    let code = match nom {
        "echo" => echo(parametres, sortie),
        "cd" => cd(parametres, env),
        "pwd" => pwd(parametres, sortie),
        "export" => export(parametres, env, sortie),
        "unset" => unset(parametres, env),
        "env" => environnement(parametres, env, sortie),
        "exit" => {
            return exit(parametres, dernier_code);
        }
        _ => 1,
    };
    ResultatIntegree::code(code)
}

fn echo(arguments: &[String], sortie: &mut dyn Write) -> i32 {
    let mut nouvelle_ligne = true;
    let mut debut = 0;
    while debut < arguments.len() && option_n(&arguments[debut]) {
        nouvelle_ligne = false;
        debut += 1;
    }
    let texte = arguments[debut..].join(" ");
    if let Err(erreur) = write!(sortie, "{texte}") {
        return erreur_ecriture(erreur);
    }
    if nouvelle_ligne {
        if let Err(erreur) = writeln!(sortie) {
            return erreur_ecriture(erreur);
        }
    }
    0
}

fn option_n(argument: &str) -> bool {
    argument.len() > 1 && argument.starts_with('-') && argument.chars().skip(1).all(|c| c == 'n')
}

fn cd(arguments: &[String], env: &mut Environnement) -> i32 {
    if arguments.len() > 1 {
        eprintln!("minishell : cd : trop d’arguments");
        return 1;
    }
    let destination = match arguments.first() {
        Some(chemin) => chemin.clone(),
        None => match env.valeur("HOME") {
            Some(home) => home.to_owned(),
            None => {
                eprintln!("minishell : cd : HOME n’est pas défini");
                return 1;
            }
        },
    };
    let ancien = std::env::current_dir().ok();
    if let Err(erreur) = std::env::set_current_dir(&destination) {
        eprintln!("minishell : cd : {destination} : {erreur}");
        return 1;
    }
    if let Some(ancien) = ancien {
        env.definir("OLDPWD".into(), ancien.to_string_lossy().into_owned());
    }
    match std::env::current_dir() {
        Ok(nouveau) => env.definir("PWD".into(), nouveau.to_string_lossy().into_owned()),
        Err(erreur) => {
            eprintln!("minishell : cd : impossible de déterminer le répertoire : {erreur}");
            return 1;
        }
    }
    0
}

fn pwd(arguments: &[String], sortie: &mut dyn Write) -> i32 {
    if !arguments.is_empty() {
        eprintln!("minishell : pwd : aucune option ni argument n’est accepté");
        return 1;
    }
    match std::env::current_dir() {
        Ok(chemin) => match writeln!(sortie, "{}", chemin.display()) {
            Ok(()) => 0,
            Err(erreur) => erreur_ecriture(erreur),
        },
        Err(erreur) => {
            eprintln!("minishell : pwd : {erreur}");
            1
        }
    }
}

fn export(arguments: &[String], env: &mut Environnement, sortie: &mut dyn Write) -> i32 {
    if arguments.is_empty() {
        for (nom, valeur) in env.iterer() {
            let resultat = match valeur {
                Some(valeur) => writeln!(sortie, "declare -x {nom}=\"{}\"", echapper(valeur)),
                None => writeln!(sortie, "declare -x {nom}"),
            };
            if let Err(erreur) = resultat {
                return erreur_ecriture(erreur);
            }
        }
        return 0;
    }

    let mut code = 0;
    for argument in arguments {
        let (nom, valeur) = match argument.split_once('=') {
            Some((nom, valeur)) => (nom, Some(valeur)),
            None => (argument.as_str(), None),
        };
        if !identifiant_valide(nom) {
            eprintln!("minishell : export : « {argument} » : identifiant non valide");
            code = 1;
            continue;
        }
        match valeur {
            Some(valeur) => env.definir(nom.to_owned(), valeur.to_owned()),
            None => env.exporter_sans_valeur(nom.to_owned()),
        }
    }
    code
}

fn echapper(valeur: &str) -> String {
    valeur
        .replace('\\', "\\\\")
        .replace('"', "\\\"")
        .replace('$', "\\$")
        .replace('`', "\\`")
}

fn unset(arguments: &[String], env: &mut Environnement) -> i32 {
    let mut code = 0;
    for nom in arguments {
        if !identifiant_valide(nom) {
            eprintln!("minishell : unset : « {nom} » : identifiant non valide");
            code = 1;
        } else {
            env.retirer(nom);
        }
    }
    code
}

fn environnement(arguments: &[String], env: &Environnement, sortie: &mut dyn Write) -> i32 {
    if !arguments.is_empty() {
        eprintln!("minishell : env : aucune option ni argument n’est accepté");
        return 1;
    }
    for (nom, valeur) in env.iterer() {
        if let Some(valeur) = valeur {
            if let Err(erreur) = writeln!(sortie, "{nom}={valeur}") {
                return erreur_ecriture(erreur);
            }
        }
    }
    0
}

fn exit(arguments: &[String], dernier_code: i32) -> ResultatIntegree {
    let code = match arguments.first() {
        None => dernier_code,
        Some(argument) => match argument.parse::<i64>() {
            Ok(code) => code.rem_euclid(256) as i32,
            Err(_) => {
                eprintln!("minishell : exit : {argument} : argument numérique requis");
                return ResultatIntegree {
                    code: 2,
                    sortie_demandee: Some(2),
                };
            }
        },
    };
    if arguments.len() > 1 {
        eprintln!("minishell : exit : trop d’arguments");
        return ResultatIntegree::code(1);
    }
    ResultatIntegree {
        code,
        sortie_demandee: Some(code),
    }
}

fn erreur_ecriture(erreur: std::io::Error) -> i32 {
    if erreur.kind() != std::io::ErrorKind::BrokenPipe {
        eprintln!("minishell : erreur d’écriture : {erreur}");
    }
    1
}

#[cfg(test)]
mod tests {
    use super::*;

    fn lancer(arguments: &[&str], env: &mut Environnement) -> (i32, String) {
        let arguments: Vec<String> = arguments.iter().map(|s| (*s).to_owned()).collect();
        let mut sortie = Vec::new();
        let resultat = executer(&arguments, env, 7, &mut sortie);
        (resultat.code, String::from_utf8(sortie).unwrap())
    }

    #[test]
    fn echo_gere_toutes_les_formes_de_n() {
        let mut env = Environnement::vide();
        assert_eq!(lancer(&["echo", "a", "b"], &mut env), (0, "a b\n".into()));
        assert_eq!(lancer(&["echo", "-nnn", "a"], &mut env), (0, "a".into()));
        assert_eq!(
            lancer(&["echo", "-nx", "a"], &mut env),
            (0, "-nx a\n".into())
        );
    }

    #[test]
    fn export_et_unset_modifient_lenvironnement() {
        let mut env = Environnement::vide();
        assert_eq!(lancer(&["export", "A=bonjour", "B"], &mut env).0, 0);
        assert_eq!(env.valeur("A"), Some("bonjour"));
        assert_eq!(env.valeur("B"), None);
        assert_eq!(lancer(&["unset", "A"], &mut env).0, 0);
        assert_eq!(env.valeur("A"), None);
    }

    #[test]
    fn env_omet_les_variables_sans_valeur() {
        let mut env = Environnement::vide();
        env.exporter_sans_valeur("A".into());
        env.definir("B".into(), "2".into());
        assert_eq!(lancer(&["env"], &mut env), (0, "B=2\n".into()));
    }

    #[test]
    fn exit_calcule_le_code_et_refuse_les_surplus() {
        assert_eq!(exit(&["258".into()], 0).sortie_demandee, Some(2));
        assert_eq!(exit(&["-1".into()], 0).sortie_demandee, Some(255));
        assert_eq!(exit(&["1".into(), "2".into()], 0).sortie_demandee, None);
        assert_eq!(exit(&["abc".into()], 0).sortie_demandee, Some(2));
        assert_eq!(exit(&[], 7).sortie_demandee, Some(7));
    }
}

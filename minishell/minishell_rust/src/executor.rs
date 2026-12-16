use crate::builtins;
use crate::expansion::{developper_ligne_heredoc, developper_mot};
use crate::shell::{Lecture, Shell};
use crate::signals;
use crate::syntax::{Commande, Expression, Redirection, TypeRedirection};
use std::ffi::CString;
use std::fs::{File, OpenOptions};
use std::io::{Seek, SeekFrom, Write};
use std::os::fd::{AsRawFd, FromRawFd, OwnedFd};
use std::os::unix::ffi::OsStrExt;
use std::os::unix::process::{CommandExt, ExitStatusExt};
use std::path::{Path, PathBuf};
use std::process::{Child, Command, Stdio};

struct SimplePreparee {
    arguments: Vec<String>,
    redirections: Vec<RedirectionPreparee>,
}

enum CommandePreparee {
    Simple(SimplePreparee),
    Groupe {
        expression: Expression,
        redirections: Vec<RedirectionPreparee>,
    },
    Echec(i32),
}

struct RedirectionPreparee {
    type_: TypeRedirection,
    fichier: File,
}

enum EnAttente {
    Processus(Child),
    Pid(libc::pid_t),
    Echec(i32),
}

pub fn executer_expression(shell: &mut Shell, expression: &Expression) -> i32 {
    let code = match expression {
        Expression::Pipeline(commandes) => executer_pipeline(shell, commandes),
        Expression::Et(gauche, droite) => {
            let code_gauche = executer_expression(shell, gauche);
            shell.dernier_code = code_gauche;
            if code_gauche == 0 && shell.sortie_demandee.is_none() {
                executer_expression(shell, droite)
            } else {
                code_gauche
            }
        }
        Expression::Ou(gauche, droite) => {
            let code_gauche = executer_expression(shell, gauche);
            shell.dernier_code = code_gauche;
            if code_gauche != 0 && shell.sortie_demandee.is_none() {
                executer_expression(shell, droite)
            } else {
                code_gauche
            }
        }
    };
    shell.dernier_code = code;
    code
}

fn executer_pipeline(shell: &mut Shell, commandes: &[Commande]) -> i32 {
    let mut preparees = Vec::with_capacity(commandes.len());
    for commande in commandes {
        match preparer_commande(shell, commande) {
            Ok(commande) => preparees.push(commande),
            Err(130) => return 130,
            Err(code) => preparees.push(CommandePreparee::Echec(code)),
        }
    }

    if preparees.len() == 1 {
        let commande = preparees.remove(0);
        match commande {
            CommandePreparee::Simple(simple)
                if simple.arguments.is_empty() || builtins::est_integree(&simple.arguments[0]) =>
            {
                return executer_integree_parent(shell, simple);
            }
            CommandePreparee::Simple(simple) => {
                let en_attente = lancer_externe(shell, simple, None, None);
                return terminer_pipeline(shell, vec![en_attente]);
            }
            // Un groupe est toujours isolé dans un processus fils.
            groupe @ CommandePreparee::Groupe { .. } => {
                let en_attente = lancer_groupe(shell, groupe, None, None);
                return terminer_pipeline(shell, vec![en_attente]);
            }
            CommandePreparee::Echec(code) => return code,
        }
    }

    let mut processus = Vec::with_capacity(preparees.len());
    let mut entree_precedente: Option<OwnedFd> = None;
    let nombre = preparees.len();
    for (index, commande) in preparees.into_iter().enumerate() {
        let (lecture, ecriture) = if index + 1 < nombre {
            match creer_tube() {
                Ok(tube) => (Some(tube.0), Some(tube.1)),
                Err(erreur) => {
                    eprintln!("minishell : impossible de créer un tube : {erreur}");
                    processus.push(EnAttente::Echec(1));
                    return terminer_pipeline(shell, processus);
                }
            }
        } else {
            (None, None)
        };
        let en_attente = lancer_commande(shell, commande, entree_precedente, ecriture);
        processus.push(en_attente);
        entree_precedente = lecture;
    }
    terminer_pipeline(shell, processus)
}

fn preparer_commande(shell: &mut Shell, commande: &Commande) -> Result<CommandePreparee, i32> {
    match commande {
        Commande::Simple(simple) => {
            let arguments = simple
                .mots
                .iter()
                .flat_map(|mot| developper_mot(mot, &shell.env, shell.dernier_code))
                .collect();
            let redirections = preparer_redirections(shell, &simple.redirections)?;
            Ok(CommandePreparee::Simple(SimplePreparee {
                arguments,
                redirections,
            }))
        }
        Commande::Groupe {
            expression,
            redirections,
        } => Ok(CommandePreparee::Groupe {
            expression: expression.clone(),
            redirections: preparer_redirections(shell, redirections)?,
        }),
    }
}

fn preparer_redirections(
    shell: &mut Shell,
    redirections: &[Redirection],
) -> Result<Vec<RedirectionPreparee>, i32> {
    let mut preparees = Vec::with_capacity(redirections.len());
    for redirection in redirections {
        if redirection.type_ == TypeRedirection::Heredoc {
            let contenu = lire_heredoc(shell, redirection)?;
            let mut fichier = tempfile::tempfile().map_err(|erreur| {
                eprintln!("minishell : document en ligne : {erreur}");
                1
            })?;
            fichier.write_all(contenu.as_bytes()).map_err(|erreur| {
                eprintln!("minishell : document en ligne : {erreur}");
                1
            })?;
            fichier.seek(SeekFrom::Start(0)).map_err(|erreur| {
                eprintln!("minishell : document en ligne : {erreur}");
                1
            })?;
            preparees.push(RedirectionPreparee {
                type_: TypeRedirection::Heredoc,
                fichier,
            });
            continue;
        }

        let cibles = developper_mot(&redirection.cible, &shell.env, shell.dernier_code);
        if cibles.len() != 1 {
            eprintln!(
                "minishell : {} : redirection ambiguë",
                redirection.cible.texte_litteral()
            );
            return Err(1);
        }
        let chemin = &cibles[0];
        let resultat = match redirection.type_ {
            TypeRedirection::Entree => OpenOptions::new().read(true).open(chemin),
            TypeRedirection::Sortie => OpenOptions::new()
                .write(true)
                .create(true)
                .truncate(true)
                .open(chemin),
            TypeRedirection::Ajout => OpenOptions::new().append(true).create(true).open(chemin),
            TypeRedirection::Heredoc => unreachable!(),
        };
        match resultat {
            Ok(fichier) => preparees.push(RedirectionPreparee {
                type_: redirection.type_,
                fichier,
            }),
            Err(erreur) => {
                eprintln!("minishell : {chemin} : {erreur}");
                return Err(1);
            }
        }
    }
    Ok(preparees)
}

fn lire_heredoc(shell: &mut Shell, redirection: &Redirection) -> Result<String, i32> {
    let delimiteur = redirection.cible.texte_litteral();
    let developper = !redirection.cible.delimiteur_cite();
    let mut contenu = String::new();
    loop {
        match shell.lire_ligne_heredoc() {
            Lecture::Ligne(ligne) => {
                if ligne == delimiteur {
                    break;
                }
                if developper {
                    contenu.push_str(&developper_ligne_heredoc(
                        &ligne,
                        &shell.env,
                        shell.dernier_code,
                    ));
                } else {
                    contenu.push_str(&ligne);
                }
                contenu.push('\n');
            }
            Lecture::FinFichier => {
                eprintln!(
                    "minishell : document en ligne terminé par fin de fichier (délimiteur « {delimiteur} » attendu)"
                );
                break;
            }
            Lecture::Interrompu => return Err(130),
            Lecture::Erreur(erreur) => {
                eprintln!("minishell : document en ligne : {erreur}");
                return Err(1);
            }
        }
    }
    Ok(contenu)
}

fn executer_integree_parent(shell: &mut Shell, simple: SimplePreparee) -> i32 {
    if simple.arguments.is_empty() {
        return 0;
    }
    let derniere_sortie = simple
        .redirections
        .iter()
        .rev()
        .find(|r| matches!(r.type_, TypeRedirection::Sortie | TypeRedirection::Ajout));
    let mut sortie: Box<dyn Write> = match derniere_sortie {
        Some(redirection) => match redirection.fichier.try_clone() {
            Ok(fichier) => Box::new(fichier),
            Err(erreur) => {
                eprintln!("minishell : redirection : {erreur}");
                return 1;
            }
        },
        None => Box::new(std::io::stdout()),
    };
    let resultat = builtins::executer(
        &simple.arguments,
        &mut shell.env,
        shell.dernier_code,
        &mut sortie,
    );
    if let Err(erreur) = sortie.flush() {
        eprintln!("minishell : erreur d’écriture : {erreur}");
        return 1;
    }
    if resultat.sortie_demandee.is_some() {
        shell.sortie_demandee = resultat.sortie_demandee;
    }
    resultat.code
}

fn lancer_commande(
    shell: &mut Shell,
    commande: CommandePreparee,
    entree: Option<OwnedFd>,
    sortie: Option<OwnedFd>,
) -> EnAttente {
    match commande {
        CommandePreparee::Simple(simple)
            if simple.arguments.is_empty() || builtins::est_integree(&simple.arguments[0]) =>
        {
            lancer_integree_fille(shell, simple, entree, sortie)
        }
        CommandePreparee::Simple(simple) => lancer_externe(shell, simple, entree, sortie),
        groupe @ CommandePreparee::Groupe { .. } => lancer_groupe(shell, groupe, entree, sortie),
        CommandePreparee::Echec(code) => EnAttente::Echec(code),
    }
}

fn lancer_integree_fille(
    shell: &Shell,
    simple: SimplePreparee,
    entree: Option<OwnedFd>,
    sortie: Option<OwnedFd>,
) -> EnAttente {
    let pid = unsafe { libc::fork() };
    if pid < 0 {
        eprintln!(
            "minishell : impossible de créer un processus : {}",
            std::io::Error::last_os_error()
        );
        return EnAttente::Echec(1);
    }
    if pid == 0 {
        signals::restaurer_defauts();
        if !connecter_tubes(&entree, &sortie) || !appliquer_redirections(&simple.redirections) {
            unsafe { libc::_exit(1) };
        }
        let mut code = 0;
        if !simple.arguments.is_empty() {
            // L’enfant possède une copie indépendante de l’environnement du shell.
            let mut env = shell.env.clone();
            let mut sortie_standard = std::io::stdout();
            let resultat = builtins::executer(
                &simple.arguments,
                &mut env,
                shell.dernier_code,
                &mut sortie_standard,
            );
            code = resultat.sortie_demandee.unwrap_or(resultat.code);
            let _ = sortie_standard.flush();
        }
        unsafe { libc::_exit(code.clamp(0, 255)) };
    }
    EnAttente::Pid(pid)
}

fn lancer_groupe(
    shell: &mut Shell,
    commande: CommandePreparee,
    entree: Option<OwnedFd>,
    sortie: Option<OwnedFd>,
) -> EnAttente {
    let CommandePreparee::Groupe {
        expression,
        redirections,
    } = commande
    else {
        unreachable!();
    };
    let pid = unsafe { libc::fork() };
    if pid < 0 {
        eprintln!(
            "minishell : impossible de créer un processus : {}",
            std::io::Error::last_os_error()
        );
        return EnAttente::Echec(1);
    }
    if pid == 0 {
        signals::restaurer_defauts();
        if !connecter_tubes(&entree, &sortie) || !appliquer_redirections(&redirections) {
            unsafe { libc::_exit(1) };
        }
        let code = executer_expression(shell, &expression);
        let _ = std::io::stdout().flush();
        let _ = std::io::stderr().flush();
        unsafe { libc::_exit(code.clamp(0, 255)) };
    }
    EnAttente::Pid(pid)
}

fn lancer_externe(
    shell: &Shell,
    simple: SimplePreparee,
    entree: Option<OwnedFd>,
    sortie: Option<OwnedFd>,
) -> EnAttente {
    let nom = &simple.arguments[0];
    let chemin = match resoudre_programme(shell, nom) {
        Ok(chemin) => chemin,
        Err(code) => {
            if code == 127 {
                eprintln!("minishell : {nom} : commande introuvable");
            } else {
                eprintln!("minishell : {nom} : permission refusée");
            }
            return EnAttente::Echec(code);
        }
    };

    let mut commande = Command::new(chemin);
    commande.args(&simple.arguments[1..]).env_clear().envs(
        shell
            .env
            .iterer()
            .filter_map(|(nom, valeur)| valeur.as_ref().map(|v| (nom, v))),
    );
    if let Some(entree) = entree {
        commande.stdin(Stdio::from(entree));
    }
    if let Some(sortie) = sortie {
        commande.stdout(Stdio::from(sortie));
    }
    appliquer_redirections_commande(&mut commande, simple.redirections);
    unsafe {
        commande.pre_exec(|| {
            signals::restaurer_defauts();
            Ok(())
        });
    }
    match commande.spawn() {
        Ok(processus) => EnAttente::Processus(processus),
        Err(erreur) => {
            let code = if erreur.kind() == std::io::ErrorKind::NotFound {
                127
            } else {
                126
            };
            eprintln!("minishell : {nom} : {erreur}");
            EnAttente::Echec(code)
        }
    }
}

fn resoudre_programme(shell: &Shell, nom: &str) -> Result<PathBuf, i32> {
    if nom.contains('/') {
        return Ok(PathBuf::from(nom));
    }
    if nom.is_empty() {
        return Err(127);
    }
    let Some(chemin_recherche) = shell.env.valeur("PATH") else {
        return Err(127);
    };
    let mut permission_refusee = false;
    for repertoire in chemin_recherche.split(':') {
        let repertoire = if repertoire.is_empty() {
            "."
        } else {
            repertoire
        };
        let candidat = PathBuf::from(repertoire).join(nom);
        match std::fs::metadata(&candidat) {
            Ok(meta) if meta.is_dir() => permission_refusee = true,
            Ok(_) => {
                if est_executable(&candidat) {
                    return Ok(candidat);
                }
                permission_refusee = true;
            }
            Err(erreur) if erreur.kind() == std::io::ErrorKind::PermissionDenied => {
                permission_refusee = true;
            }
            Err(_) => {}
        }
    }
    Err(if permission_refusee { 126 } else { 127 })
}

fn est_executable(chemin: &Path) -> bool {
    let Ok(chemin_c) = CString::new(chemin.as_os_str().as_bytes()) else {
        return false;
    };
    unsafe { libc::access(chemin_c.as_ptr(), libc::X_OK) == 0 }
}

fn appliquer_redirections_commande(commande: &mut Command, redirections: Vec<RedirectionPreparee>) {
    for redirection in redirections {
        match redirection.type_ {
            TypeRedirection::Entree | TypeRedirection::Heredoc => {
                commande.stdin(Stdio::from(redirection.fichier));
            }
            TypeRedirection::Sortie | TypeRedirection::Ajout => {
                commande.stdout(Stdio::from(redirection.fichier));
            }
        }
    }
}

fn appliquer_redirections(redirections: &[RedirectionPreparee]) -> bool {
    for redirection in redirections {
        let destination = match redirection.type_ {
            TypeRedirection::Entree | TypeRedirection::Heredoc => libc::STDIN_FILENO,
            TypeRedirection::Sortie | TypeRedirection::Ajout => libc::STDOUT_FILENO,
        };
        if !dupliquer(redirection.fichier.as_raw_fd(), destination) {
            return false;
        }
    }
    true
}

fn connecter_tubes(entree: &Option<OwnedFd>, sortie: &Option<OwnedFd>) -> bool {
    if let Some(entree) = entree {
        if !dupliquer(entree.as_raw_fd(), libc::STDIN_FILENO) {
            return false;
        }
    }
    if let Some(sortie) = sortie {
        if !dupliquer(sortie.as_raw_fd(), libc::STDOUT_FILENO) {
            return false;
        }
    }
    true
}

fn dupliquer(source: i32, destination: i32) -> bool {
    if source == destination {
        return true;
    }
    if unsafe { libc::dup2(source, destination) } < 0 {
        eprintln!("minishell : dup2 : {}", std::io::Error::last_os_error());
        return false;
    }
    true
}

fn creer_tube() -> std::io::Result<(OwnedFd, OwnedFd)> {
    let mut descripteurs = [0; 2];
    if unsafe { libc::pipe(descripteurs.as_mut_ptr()) } < 0 {
        return Err(std::io::Error::last_os_error());
    }
    // Les descripteurs techniques ne doivent pas fuiter dans les exec suivants.
    for descripteur in descripteurs {
        unsafe {
            let drapeaux = libc::fcntl(descripteur, libc::F_GETFD);
            libc::fcntl(descripteur, libc::F_SETFD, drapeaux | libc::FD_CLOEXEC);
        }
    }
    // SAFETY : pipe vient d’initialiser deux descripteurs valides et uniques.
    Ok(unsafe {
        (
            OwnedFd::from_raw_fd(descripteurs[0]),
            OwnedFd::from_raw_fd(descripteurs[1]),
        )
    })
}

fn terminer_pipeline(shell: &Shell, processus: Vec<EnAttente>) -> i32 {
    let mut code = 1;
    for processus in processus {
        code = match processus {
            EnAttente::Processus(mut processus) => match processus.wait() {
                Ok(statut) => statut
                    .code()
                    .unwrap_or_else(|| 128 + statut.signal().unwrap_or(0)),
                Err(erreur) => {
                    eprintln!("minishell : attente du processus : {erreur}");
                    1
                }
            },
            EnAttente::Pid(pid) => attendre_pid(pid),
            EnAttente::Echec(code) => code,
        };
    }
    if signals::prendre() == libc::SIGINT && shell.interactif {
        println!();
    }
    code
}

fn attendre_pid(pid: libc::pid_t) -> i32 {
    let mut statut = 0;
    loop {
        let resultat = unsafe { libc::waitpid(pid, &mut statut, 0) };
        if resultat == pid {
            if libc::WIFEXITED(statut) {
                return libc::WEXITSTATUS(statut);
            }
            if libc::WIFSIGNALED(statut) {
                return 128 + libc::WTERMSIG(statut);
            }
            return 1;
        }
        if resultat < 0 {
            let erreur = std::io::Error::last_os_error();
            if erreur.kind() == std::io::ErrorKind::Interrupted {
                continue;
            }
            eprintln!("minishell : waitpid : {erreur}");
            return 1;
        }
    }
}

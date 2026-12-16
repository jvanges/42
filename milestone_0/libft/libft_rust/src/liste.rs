//! Liste simplement chaînée générique.
//!
//! `Box` possède chaque nœud et `Option` représente le pointeur `NULL` du C.
//! La mémoire est donc libérée automatiquement, sans `free` ni `unsafe`.

/// Un nœud de liste contenant une valeur et le nœud suivant éventuel.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Noeud<T> {
    /// Valeur stockée dans le nœud.
    pub contenu: T,
    /// Reste de la liste après ce nœud.
    pub suivant: Liste<T>,
}

/// Tête d'une liste simplement chaînée, ou `None` si elle est vide.
pub type Liste<T> = Option<Box<Noeud<T>>>;

/// Crée un nœud isolé contenant `contenu`.
pub fn ft_lstnew<T>(contenu: T) -> Box<Noeud<T>> {
    Box::new(Noeud {
        contenu,
        suivant: None,
    })
}

/// Insère `nouveau` au début de `liste`.
pub fn ft_lstadd_front<T>(liste: &mut Liste<T>, mut nouveau: Box<Noeud<T>>) {
    nouveau.suivant = liste.take();
    *liste = Some(nouveau);
}

/// Compte les nœuds de `liste`.
pub fn ft_lstsize<T>(liste: &Liste<T>) -> usize {
    let mut taille = 0;
    let mut courant = liste.as_deref();
    while let Some(noeud) = courant {
        taille += 1;
        courant = noeud.suivant.as_deref();
    }
    taille
}

/// Retourne une référence vers le dernier nœud, ou `None` si la liste est vide.
pub fn ft_lstlast<T>(liste: &Liste<T>) -> Option<&Noeud<T>> {
    let mut courant = liste.as_deref()?;
    while let Some(ref suivant) = courant.suivant {
        courant = suivant;
    }
    Some(courant)
}

/// Insère `nouveau` à la fin de `liste`.
pub fn ft_lstadd_back<T>(liste: &mut Liste<T>, nouveau: Box<Noeud<T>>) {
    let mut lien = liste;
    loop {
        match lien {
            Some(noeud) => lien = &mut noeud.suivant,
            None => {
                *lien = Some(nouveau);
                break;
            }
        }
    }
}

/// Supprime le premier nœud de `liste` et consomme son contenu avec `del`.
///
/// Le nœud suivant devient la nouvelle tête et n'est pas supprimé. Cette
/// adaptation évite de perdre le reste de la liste, contrairement à un pointeur
/// C isolé dont le champ `next` ne serait pas libéré.
pub fn ft_lstdelone<T, F>(liste: &mut Liste<T>, del: F)
where
    F: FnOnce(T),
{
    if let Some(noeud) = liste.take() {
        let Noeud { contenu, suivant } = *noeud;
        *liste = suivant;
        del(contenu);
    }
}

/// Supprime tous les nœuds et consomme chaque contenu avec `del`.
///
/// À son retour, `liste` vaut toujours `None`.
pub fn ft_lstclear<T, F>(liste: &mut Liste<T>, mut del: F)
where
    F: FnMut(T),
{
    while let Some(noeud) = liste.take() {
        let Noeud { contenu, suivant } = *noeud;
        *liste = suivant;
        del(contenu);
    }
}

/// Applique `f` au contenu mutable de chaque nœud.
pub fn ft_lstiter<T, F>(liste: &mut Liste<T>, mut f: F)
where
    F: FnMut(&mut T),
{
    let mut courant = liste.as_deref_mut();
    while let Some(noeud) = courant {
        f(&mut noeud.contenu);
        courant = noeud.suivant.as_deref_mut();
    }
}

/// Construit une nouvelle liste en appliquant `f` à chaque contenu.
///
/// La liste d'origine n'est pas modifiée. Si une allocation ou `f` panique,
/// Rust libère automatiquement la liste partiellement construite : le callback
/// `del` du C n'est donc plus nécessaire.
pub fn ft_lstmap<T, U, F>(liste: &Liste<T>, mut f: F) -> Liste<U>
where
    F: FnMut(&T) -> U,
{
    let mut resultat = None;
    let mut lien = &mut resultat;
    let mut courant = liste.as_deref();
    while let Some(noeud) = courant {
        *lien = Some(ft_lstnew(f(&noeud.contenu)));
        lien = &mut lien.as_mut().expect("le nœud vient d'être inséré").suivant;
        courant = noeud.suivant.as_deref();
    }
    resultat
}

#[cfg(test)]
mod tests {
    use super::*;

    fn liste_nombres() -> Liste<i32> {
        let mut liste = None;
        ft_lstadd_back(&mut liste, ft_lstnew(1));
        ft_lstadd_back(&mut liste, ft_lstnew(2));
        ft_lstadd_front(&mut liste, ft_lstnew(0));
        liste
    }

    #[test]
    fn ajoute_compte_et_trouve_le_dernier() {
        let mut liste = liste_nombres();
        assert_eq!(ft_lstsize(&liste), 3);
        assert_eq!(liste.as_ref().unwrap().contenu, 0);
        assert_eq!(ft_lstlast(&liste).unwrap().contenu, 2);
        assert_eq!(ft_lstlast::<i32>(&None), None);

        ft_lstadd_front(&mut liste, ft_lstnew(-1));
        assert_eq!(ft_lstsize(&liste), 4);
        assert_eq!(ft_lstlast(&liste).unwrap().contenu, 2);
    }

    #[test]
    fn supprime_un_noeud_sans_perdre_la_suite() {
        let mut liste = liste_nombres();
        let mut supprimes = Vec::new();
        ft_lstdelone(&mut liste, |valeur| supprimes.push(valeur));
        assert_eq!(supprimes, [0]);
        assert_eq!(liste.as_ref().unwrap().contenu, 1);
        assert_eq!(ft_lstsize(&liste), 2);

        ft_lstdelone::<i32, _>(&mut None, |_| panic!("aucun contenu à supprimer"));
    }

    #[test]
    fn itere_et_transforme_sans_modifier_loriginal() {
        let mut liste = liste_nombres();
        ft_lstiter(&mut liste, |valeur| *valeur *= 10);
        let copie = ft_lstmap(&liste, |valeur| valeur.to_string());
        assert_eq!(ft_lstsize(&copie), 3);
        assert_eq!(copie.as_ref().unwrap().contenu, "0");
        assert_eq!(ft_lstlast(&copie).unwrap().contenu, "20");
        assert_eq!(ft_lstlast(&liste).unwrap().contenu, 20);
    }

    #[test]
    fn vide_iterativement_la_liste() {
        let mut liste = liste_nombres();
        let mut somme = 0;
        ft_lstclear(&mut liste, |valeur| somme += valeur);
        assert_eq!(somme, 3);
        assert!(liste.is_none());
        assert_eq!(ft_lstsize(&liste), 0);
    }
}

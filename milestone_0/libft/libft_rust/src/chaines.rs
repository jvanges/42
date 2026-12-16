//! Fonctions de manipulation de chaînes.
//!
//! Les chaînes Rust sont des `str` UTF-8 et n'ont pas besoin d'octet nul
//! terminal. Les index et longueurs exprimés en octets sont indiqués dans la
//! documentation de chaque fonction concernée.

/// Retourne la longueur de `s` en octets, sans compter de terminateur nul.
pub fn ft_strlen(s: &str) -> usize {
    s.len()
}

/// Copie `source` dans un tampon de chaîne C, avec troncature éventuelle.
///
/// Si le tampon n'est pas vide, un octet nul est toujours écrit. La valeur de
/// retour est la longueur totale de `source` en octets, comme `strlcpy`.
pub fn ft_strlcpy(destination: &mut [u8], source: &str) -> usize {
    let octets = source.as_bytes();
    if !destination.is_empty() {
        let copie = octets.len().min(destination.len() - 1);
        destination[..copie].copy_from_slice(&octets[..copie]);
        destination[copie] = 0;
    }
    octets.len()
}

/// Concatène `source` à la chaîne C contenue dans `destination`.
///
/// `destination` doit contenir un octet nul pour être modifiée. La valeur de
/// retour est la longueur que la chaîne aurait eue sans troncature. Si aucun
/// octet nul n'existe, elle vaut `destination.len() + source.len()`.
pub fn ft_strlcat(destination: &mut [u8], source: &str) -> usize {
    let longueur_destination = destination
        .iter()
        .position(|&octet| octet == 0)
        .unwrap_or(destination.len());
    let longueur_source = source.len();
    if longueur_destination == destination.len() {
        return longueur_destination + longueur_source;
    }

    let disponible = destination.len() - longueur_destination - 1;
    let copie = longueur_source.min(disponible);
    let fin = longueur_destination + copie;
    destination[longueur_destination..fin].copy_from_slice(&source.as_bytes()[..copie]);
    destination[fin] = 0;
    longueur_destination + longueur_source
}

/// Retourne l'index en octets de la première occurrence de `c`.
pub fn ft_strchr(s: &str, c: char) -> Option<usize> {
    s.find(c)
}

/// Retourne l'index en octets de la dernière occurrence de `c`.
pub fn ft_strrchr(s: &str, c: char) -> Option<usize> {
    s.rfind(c)
}

/// Compare au plus `n` octets de deux chaînes, comme `strncmp`.
///
/// La fin d'une chaîne joue le rôle de son octet nul terminal. La comparaison
/// s'arrête également après un éventuel octet nul intégré.
pub fn ft_strncmp(premier: &str, second: &str, n: usize) -> i32 {
    let a = premier.as_bytes();
    let b = second.as_bytes();
    for index in 0..n {
        let octet_a = a.get(index).copied().unwrap_or(0);
        let octet_b = b.get(index).copied().unwrap_or(0);
        if octet_a != octet_b {
            return i32::from(octet_a) - i32::from(octet_b);
        }
        if octet_a == 0 {
            break;
        }
    }
    0
}

/// Recherche `petite` dans les `len` premiers octets de `grande`.
///
/// Retourne l'index en octets du début de la correspondance. Une chaîne
/// recherchée vide se trouve à l'index zéro.
pub fn ft_strnstr(grande: &str, petite: &str, len: usize) -> Option<usize> {
    if petite.is_empty() {
        return Some(0);
    }
    let grande = grande.as_bytes();
    let petite = petite.as_bytes();
    let limite = len.min(grande.len());
    if petite.len() > limite {
        return None;
    }
    grande[..limite]
        .windows(petite.len())
        .position(|fenetre| fenetre == petite)
}

/// Retourne une copie possédée de `s`.
pub fn ft_strdup(s: &str) -> String {
    s.to_owned()
}

/// Extrait au plus `len` octets à partir de l'index `start`.
///
/// Un départ au-delà de la chaîne produit une chaîne vide, comme dans la
/// libft. `None` signale un index ou une limite qui coupe un caractère UTF-8.
pub fn ft_substr(s: &str, start: usize, len: usize) -> Option<String> {
    if start >= s.len() {
        return Some(String::new());
    }
    let fin = start.saturating_add(len).min(s.len());
    s.get(start..fin).map(str::to_owned)
}

/// Concatène deux chaînes dans une nouvelle `String`.
pub fn ft_strjoin(s1: &str, s2: &str) -> String {
    let mut resultat = String::with_capacity(s1.len() + s2.len());
    resultat.push_str(s1);
    resultat.push_str(s2);
    resultat
}

/// Retire les caractères présents dans `set` aux deux extrémités de `s1`.
///
/// Les caractères situés à l'intérieur sont conservés. Cette version accepte
/// les caractères Unicode, y compris dans `set`.
pub fn ft_strtrim(s1: &str, set: &str) -> String {
    s1.trim_matches(|c| set.contains(c)).to_owned()
}

/// Découpe `s` selon `separateur` et ignore les champs vides.
pub fn ft_split(s: &str, separateur: char) -> Vec<String> {
    s.split(separateur)
        .filter(|partie| !partie.is_empty())
        .map(str::to_owned)
        .collect()
}

/// Construit une chaîne en appliquant `f` à chaque caractère.
///
/// L'index transmis est la position du caractère en octets. La fonction peut
/// changer la longueur UTF-8 de la chaîne, contrairement à son équivalent C.
pub fn ft_strmapi<F>(s: &str, mut f: F) -> String
where
    F: FnMut(usize, char) -> char,
{
    let mut resultat = String::with_capacity(s.len());
    for (index, c) in s.char_indices() {
        resultat.push(f(index, c));
    }
    resultat
}

/// Applique `f` à chaque caractère de `s` et remplace la chaîne par le résultat.
///
/// L'index transmis est la position du caractère en octets dans la chaîne
/// d'origine. La modification d'un caractère peut changer sa taille en UTF-8.
pub fn ft_striteri<F>(s: &mut String, mut f: F)
where
    F: FnMut(usize, &mut char),
{
    let mut resultat = String::with_capacity(s.len());
    for (index, mut c) in s.char_indices() {
        f(index, &mut c);
        resultat.push(c);
    }
    *s = resultat;
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn mesure_et_duplique_les_chaines() {
        assert_eq!(ft_strlen("Bonjour"), 7);
        assert_eq!(ft_strlen("é"), 2);
        assert_eq!(ft_strdup("Rust"), "Rust");
        assert_eq!(ft_strdup(""), "");
    }

    #[test]
    fn copie_avec_terminaison_et_troncature() {
        let mut destination = [0xaa; 5];
        assert_eq!(ft_strlcpy(&mut destination, "Rust"), 4);
        assert_eq!(&destination, b"Rust\0");
        assert_eq!(ft_strlcpy(&mut destination, "Bonjour"), 7);
        assert_eq!(&destination, b"Bonj\0");
        assert_eq!(ft_strlcpy(&mut [], "abc"), 3);
    }

    #[test]
    fn concatene_dans_la_capacite_disponible() {
        let mut destination = *b"Salut\0\0\0\0\0\0";
        assert_eq!(ft_strlcat(&mut destination, " !"), 7);
        assert_eq!(&destination[..7], b"Salut !");
        assert_eq!(destination[7], 0);

        let mut petit = *b"abc\0\0";
        assert_eq!(ft_strlcat(&mut petit, "def"), 6);
        assert_eq!(&petit, b"abcd\0");

        let mut sans_zero = *b"abcd";
        assert_eq!(ft_strlcat(&mut sans_zero, "ef"), 6);
        assert_eq!(&sans_zero, b"abcd");
    }

    #[test]
    fn recherche_des_caracteres_et_des_sous_chaines() {
        assert_eq!(ft_strchr("bonjour", 'j'), Some(3));
        assert_eq!(ft_strrchr("aba", 'a'), Some(2));
        assert_eq!(ft_strchr("été", 't'), Some(2));
        assert_eq!(ft_strchr("abc", 'z'), None);
        assert_eq!(ft_strnstr("un deux trois", "deux", 13), Some(3));
        assert_eq!(ft_strnstr("un deux trois", "deux", 5), None);
        assert_eq!(ft_strnstr("abc", "", 0), Some(0));
        assert_eq!(ft_strnstr("abc", "abc", 2), None);
    }

    #[test]
    fn compare_comme_strncmp() {
        assert_eq!(ft_strncmp("abc", "abd", 2), 0);
        assert!(ft_strncmp("abc", "abd", 3) < 0);
        assert!(ft_strncmp("abd", "abc", 3) > 0);
        assert_eq!(ft_strncmp("a\0b", "a\0c", 3), 0);
        assert_eq!(ft_strncmp("abc", "abc", 0), 0);
        assert!(ft_strncmp("a", "ab", 2) < 0);
    }

    #[test]
    fn extrait_joint_et_nettoye() {
        assert_eq!(ft_substr("Bonjour", 2, 3).as_deref(), Some("njo"));
        assert_eq!(ft_substr("abc", 8, 2).as_deref(), Some(""));
        assert_eq!(ft_substr("été", 1, 2), None);
        assert_eq!(ft_substr("été", 0, 1), None);
        assert_eq!(ft_substr("été", 0, 3).as_deref(), Some("ét"));
        assert_eq!(ft_strjoin("Bon", "jour"), "Bonjour");
        assert_eq!(ft_strtrim("..,Bonjour,...", ",."), "Bonjour");
        assert_eq!(ft_strtrim("aaaa", "a"), "");
        assert_eq!(ft_strtrim("éàtéàé", "éà"), "t");
    }

    #[test]
    fn decoupe_en_ignorant_les_champs_vides() {
        assert_eq!(ft_split("un,deux,,trois", ','), ["un", "deux", "trois"]);
        assert_eq!(ft_split(",,,", ','), Vec::<String>::new());
        assert_eq!(ft_split("", ','), Vec::<String>::new());
        assert_eq!(ft_split("un🦀deux", '🦀'), ["un", "deux"]);
    }

    #[test]
    fn transforme_avec_ou_sans_copie_initiale() {
        let resultat = ft_strmapi("aéb", |index, c| if index == 0 { 'A' } else { c });
        assert_eq!(resultat, "Aéb");

        let mut texte = String::from("abc");
        ft_striteri(&mut texte, |index, c| {
            if index == 1 {
                *c = 'é';
            } else {
                *c = c.to_ascii_uppercase();
            }
        });
        assert_eq!(texte, "AéC");
    }
}

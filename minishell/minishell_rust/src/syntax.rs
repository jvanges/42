#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum Citation {
    Aucune,
    Simple,
    Double,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct Symbole {
    pub caractere: char,
    pub citation: Citation,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct Mot {
    pub symboles: Vec<Symbole>,
    pub contient_citation: bool,
}

impl Mot {
    pub fn nouveau() -> Self {
        Self {
            symboles: Vec::new(),
            contient_citation: false,
        }
    }

    pub fn texte_litteral(&self) -> String {
        self.symboles.iter().map(|s| s.caractere).collect()
    }

    pub fn delimiteur_cite(&self) -> bool {
        self.contient_citation
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum TypeRedirection {
    Entree,
    Sortie,
    Ajout,
    Heredoc,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct Redirection {
    pub type_: TypeRedirection,
    pub cible: Mot,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct CommandeSimple {
    pub mots: Vec<Mot>,
    pub redirections: Vec<Redirection>,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum Commande {
    Simple(CommandeSimple),
    Groupe {
        expression: Expression,
        redirections: Vec<Redirection>,
    },
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum Expression {
    Pipeline(Vec<Commande>),
    Et(Box<Expression>, Box<Expression>),
    Ou(Box<Expression>, Box<Expression>),
}

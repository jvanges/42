use std::io;

use libft_rust::{
    ft_atoi, ft_itoa, ft_lstadd_back, ft_lstmap, ft_lstnew, ft_lstsize, ft_putendl_fd, ft_split,
    ft_strjoin,
};

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let stdout = io::stdout();
    let mut sortie = stdout.lock();

    ft_putendl_fd(
        &ft_strjoin("Bonjour depuis ", "la libft Rust !"),
        &mut sortie,
    )?;

    let mots = ft_split("apprendre,,Rust,en,s'amusant", ',');
    ft_putendl_fd(&format!("Mots découpés : {mots:?}"), &mut sortie)?;

    let nombre = ft_atoi("  -42abc")?;
    ft_putendl_fd(&format!("Conversion : {}", ft_itoa(nombre)), &mut sortie)?;

    let mut liste = None;
    ft_lstadd_back(&mut liste, ft_lstnew(1));
    ft_lstadd_back(&mut liste, ft_lstnew(2));
    ft_lstadd_back(&mut liste, ft_lstnew(3));
    let carres = ft_lstmap(&liste, |n| n * n);
    ft_putendl_fd(
        &format!("{} carrés : {carres:?}", ft_lstsize(&carres)),
        &mut sortie,
    )?;

    Ok(())
}

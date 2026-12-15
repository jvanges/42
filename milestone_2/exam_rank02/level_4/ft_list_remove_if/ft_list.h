/*
** ft_list.h
** Auteur : jvan-ges
** Structure de liste chaînée imposée par le sujet.
*/

#ifndef FT_LIST_H
# define FT_LIST_H

typedef struct s_list
{
	struct s_list	*next;
	void			*data;
}	t_list;

#endif

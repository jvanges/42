/*
** ft_list.h
** Auteur : jvan-ges
** Définition de la structure de liste chaînée demandée par le sujet.
*/

#ifndef FT_LIST_H
# define FT_LIST_H

typedef struct		s_list
{
	struct s_list	*next;
	void			*data;
}					t_list;

#endif

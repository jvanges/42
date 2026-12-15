/*
** list.h
** Auteur : jvan-ges
** Type t_list fourni par le sujet (ne pas rendre à l'examen).
*/

#ifndef LIST_H
# define LIST_H

typedef struct s_list
{
	struct s_list	*next;
	int				data;
}	t_list;

t_list	*sort_list(t_list *lst, int (*cmp)(int, int));

#endif

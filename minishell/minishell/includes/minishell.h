/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:10:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:10:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_signal;

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_REDIR_APPEND,
	T_HEREDOC
}	t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}	t_token;

typedef struct s_redir
{
	t_token_type	type;
	char			*target;
	char			*expanded;
	int				fd;
	int				error;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	t_list			*words;
	char			**argv;
	t_redir			*redirs;
	int				redir_error;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	*env;
	int		last_status;
	int		interactive;
	int		must_exit;
}	t_shell;

typedef struct s_buffer
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_buffer;

typedef struct s_builder
{
	t_buffer	buffer;
	t_list		*fields;
	int			present;
}	t_builder;

t_token		*tokenize(const char *line);
char		*read_word(const char *line, size_t *index);
void		free_tokens(t_token *tokens);
t_cmd		*parse_tokens(t_token *tokens);
t_cmd		*new_command(void);
void		add_command(t_cmd **commands, t_cmd *cmd);
void		add_word(t_cmd *cmd, const char *word);
void		add_redirection(t_cmd *cmd, t_token_type type,
				const char *target);
void		free_commands(t_cmd *commands);

int			expand_commands(t_shell *shell, t_cmd *commands);
char		**expand_word(t_shell *shell, const char *word);
char		*expand_heredoc(t_shell *shell, const char *line);
char		*strip_quotes(const char *str);
int			has_quotes(const char *str);

void		buffer_init(t_buffer *buffer);
void		buffer_char(t_buffer *buffer, char c);
void		buffer_string(t_buffer *buffer, const char *str);
char		*buffer_take(t_buffer *buffer);
void		builder_init(t_builder *builder);
void		builder_char(t_builder *builder, char c);
void		builder_string(t_builder *builder, const char *str, int split);
void		builder_field(t_builder *builder);
char		**builder_done(t_builder *builder);

t_env		*env_init(char **envp);
t_env		*new_env(const char *key, const char *value, int has_value);
char		*env_get(t_env *env, const char *key);
int			env_set(t_shell *shell, const char *key, const char *value,
				int has_value);
void		env_unset(t_shell *shell, const char *key);
char		**env_to_array(t_env *env);
void		free_env(t_env *env);

int			prepare_heredocs(t_shell *shell, t_cmd *commands);
int			open_heredoc_files(t_redir *redir, int fds[2]);
int			finish_heredoc(t_redir *redir, pid_t pid, int read_fd);
int			execute_commands(t_shell *shell, t_cmd *commands);
int			launch_pipeline(t_shell *shell, t_cmd *commands);
int			wait_children(int count, pid_t last_pid);
int			apply_redirections(t_cmd *cmd);
void		exec_external(t_shell *shell, char **argv);
char		*find_path(t_shell *shell, const char *command);
char		**split_path(const char *path);
int			is_builtin(const char *name);
int			run_builtin(t_shell *shell, char **argv);

int			builtin_echo(char **argv);
int			builtin_cd(t_shell *shell, char **argv);
int			builtin_pwd(void);
int			builtin_env(t_shell *shell, char **argv);
int			builtin_export(t_shell *shell, char **argv);
int			print_export(t_shell *shell);
int			builtin_unset(t_shell *shell, char **argv);
int			builtin_exit(t_shell *shell, char **argv);

void		setup_interactive_signals(void);
void		setup_child_signals(void);
void		setup_parent_signals(void);
int			signal_exit_status(int status);

void		*xmalloc(size_t size);
char		*read_input(int interactive);
char		*read_heredoc_input(int interactive);
char		*xstrdup(const char *str);
char		*xstrjoin(const char *s1, const char *s2);
void		free_array(char **array);
size_t		array_len(char **array);
char		**list_to_array(t_list *list);
char		**append_arrays(char **first, char **second);
int			is_identifier(const char *str);
int			is_space(char c);

void		error_message(const char *command, const char *message);
void		error_syntax(const char *token);
void		error_command(const char *command, const char *message);

#endif

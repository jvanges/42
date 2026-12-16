NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iincludes -Ilibft
LDFLAGS = -Llibft
LDLIBS = -lft -lreadline
LIBFT = libft/libft.a

SRCS = src/main.c \
	src/lexer/lexer.c src/lexer/lexer_utils.c \
	src/parser/parser.c src/parser/parser_utils.c src/parser/parser_free.c \
	src/expansion/expansion.c src/expansion/expansion_utils.c \
	src/expansion/builder.c src/expansion/buffer.c \
	src/expansion/quotes.c \
	src/env/env.c src/env/env_utils.c \
	src/builtins/builtins.c src/builtins/echo.c src/builtins/cd.c \
	src/builtins/pwd_env.c src/builtins/export.c \
	src/builtins/export_print.c src/builtins/unset.c src/builtins/exit.c \
	src/exec/execute.c src/exec/pipeline.c src/exec/pipeline_wait.c \
	src/exec/redirections.c src/exec/heredoc.c src/exec/heredoc_wait.c \
	src/exec/heredoc_file.c \
	src/exec/path.c src/exec/path_search.c src/exec/path_split.c \
	src/signals/signals.c \
	src/utils/memory.c src/utils/arrays.c src/utils/errors.c \
	src/utils/strings.c src/utils/input.c
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(LIBFT):
	$(MAKE) -C libft

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	$(MAKE) -C libft clean
	rm -f $(OBJS) $(DEPS)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re

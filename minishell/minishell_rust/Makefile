NAME = minishell
CARGO = cargo
PATH := $(HOME)/.cargo/bin:$(PATH)

.PHONY: all $(NAME) clean fclean re test check bonus

all: $(NAME)

$(NAME):
	+$(CARGO) build --release
	cp target/release/$(NAME) $(NAME)

clean:
	$(CARGO) clean

fclean: clean
	rm -f $(NAME)

re: fclean all

test:
	+$(CARGO) test

check:
	+$(CARGO) fmt --check
	+$(CARGO) clippy --all-targets -- -D warnings

bonus: all

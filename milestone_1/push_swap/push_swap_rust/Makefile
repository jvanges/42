NAME = push_swap
BONUS_NAME = checker
CARGO = $(HOME)/.cargo/bin/cargo
SOURCES = $(shell find src -type f -name '*.rs') Cargo.toml Cargo.lock

all: $(NAME)

$(NAME): $(SOURCES)
	$(CARGO) build --release --bin push_swap
	cp target/release/push_swap $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(SOURCES)
	$(CARGO) build --release --bin checker
	cp target/release/checker $(BONUS_NAME)

test:
	$(CARGO) test

clean:
	$(CARGO) clean

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus test clean fclean re

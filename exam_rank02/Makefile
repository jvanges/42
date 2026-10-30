# **************************************************************************** #
#                                                                              #
#   Makefile — exam_rank02                                                     #
#                                                                              #
#   Compile tous les exercices avec les flags de l'examen 42.                  #
#                                                                              #
#   Usage :                                                                    #
#     make        -> compile tout (programmes et tests des fonctions)          #
#     make test   -> compile, puis execute les tests des fonctions             #
#     make clean  -> supprime les binaires generes                             #
#                                                                              #
# **************************************************************************** #

CC		= cc
CFLAGS	= -Wall -Wextra -Werror

all:
	@err=0; \
	for dir in level_*/*/; do \
		ex=$${dir%/}; \
		name=$$(basename $$ex); \
		if [ -f "$$ex/main_test.c" ]; then \
			if $(CC) $(CFLAGS) -I$$ex "$$ex/main_test.c" "$$ex/$$name.c" -o "$$ex/.test_$$name" 2>/tmp/compile_err.txt; then \
				echo "OK   (test)   $$ex"; \
			else \
				echo "FAIL (test)   $$ex"; cat /tmp/compile_err.txt; err=1; \
			fi; \
		elif [ -f "$$ex/$$name.c" ]; then \
			if $(CC) $(CFLAGS) -I$$ex "$$ex/$$name.c" -o "$$ex/.prog_$$name" 2>/tmp/compile_err.txt; then \
				echo "OK   (prog)   $$ex"; \
			else \
				echo "FAIL (prog)   $$ex"; cat /tmp/compile_err.txt; err=1; \
			fi; \
		fi; \
	done; \
	exit $$err

test: all
	@echo "--- Execution des tests des fonctions ---"; \
	for dir in level_*/*/; do \
		ex=$${dir%/}; \
		name=$$(basename $$ex); \
		if [ -f "$$ex/.test_$$name" ]; then \
			echo "== $$ex =="; \
			"$$ex/.test_$$name"; \
			echo; \
		fi; \
	done

clean:
	@find . -type f \( -name ".test_*" -o -name ".prog_*" \) -delete
	@echo "Binaires de test supprimes."

.PHONY: all test clean

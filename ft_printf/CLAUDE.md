# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project context

42 school project (`jvan-ges`, 42 Belgium): recode `printf()` as a static library `libftprintf.a`. Educational AI policy applies — the student must be able to explain and modify every line during peer-evaluation; prefer explaining concepts over silently rewriting code.

## Commands

```sh
make            # build libftprintf.a (cc -Wall -Wextra -Werror, ar rcs)
make re         # full rebuild (no unnecessary relinking is required)
norminette *.c *.h   # 42 Norm check — mandatory, any error = grade 0
```

Norminette is installed in a throwaway venv: `/tmp/normenv/bin/norminette` (recreate with `python3 -m venv /tmp/normenv && /tmp/normenv/bin/pip install norminette`).

Manual test program lives outside the repo at `/tmp/ft_printf_test/main.c` (do NOT commit it; the subject only allows Makefile, *.h, *.c and README.md):

```sh
cc -Wall -Wextra -I. /tmp/ft_printf_test/main.c libftprintf.a -o /tmp/test && stdbuf -o0 /tmp/test
```

It interleaves `ft_printf` and real `printf` calls — verify both the output AND the return value match. `stdbuf -o0` is needed because libc printf buffers while ft_printf writes directly.

## Architecture

`ft_printf(format, ...)` walks the format string once. A `static ft_convert()` dispatcher maps `%cspdiuxX%` to one small function per conversion family.

**Key invariant**: every conversion function (`ft_print_char`, `ft_print_str`, `ft_print_nbr`, `ft_print_unbr`, `ft_print_hex`, `ft_print_ptr`) returns the number of characters it wrote, and `ft_printf` accumulates the sum as its return value — this must stay exact, evaluators compare it with real `printf`. Any new conversion must follow the same contract, including error propagation from `write()`.

Design choices to preserve:
- **No heap allocation, no buffer**: digits are emitted by recursive divide-and-print; this keeps the code leak-proof by construction.
- `INT_MIN` is handled by widening to `long` before negation in `ft_print_nbr`.
- glibc edge cases that testers compare against: `%s NULL` → `(null)`, `%p NULL` → `(nil)`, `%p` uses `unsigned long` cast of the address.
- `%c` reads `va_arg(args, int)` (default argument promotion), then writes a `char`.

## Hard constraints (subject)

- Only external functions allowed: `malloc`, `free`, `write`, `va_start`, `va_arg`, `va_copy`, `va_end`. Even `strlen` must be reimplemented (see `ft_strlen_pf` in `ft_printf_char.c`).
- Library is `ar`-created at repo root; header must be `ft_printf.h` with the prototype.
- libft is allowed but intentionally NOT used — the project is fully standalone.

## Bonus part (not implemented yet)

Flags `-0.`, minimum field width, and `# +space`. Bonus must live in separate `_bonus.{c,h}` files with a `bonus` Makefile rule; mandatory and bonus are evaluated separately and bonus only counts if mandatory is perfect. Implementing it requires restructuring `ft_convert` into flag parsing (a spec struct) — do not bolt flags onto the current chain without discussing the design first.

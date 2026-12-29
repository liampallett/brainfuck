CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
         -Wimplicit-fallthrough
SANITIZE = -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer

bf: main.c machine.c machine.h
	clang $(CFLAGS) $(SANITIZE) main.c machine.c -o bf

bf_fast: main.c machine.c machine.h
	clang $(CFLAGS) -O2 main.c machine.c -o bf_fast

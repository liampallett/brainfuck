CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
         -Wimplicit-fallthrough -g -O0 \
         -fsanitize=address,undefined -fno-omit-frame-pointer

bf: bf.c
	clang $(CFLAGS) bf.c -o bf

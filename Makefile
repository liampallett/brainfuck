CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
         -Wimplicit-fallthrough
SANITIZE = -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer

bf: main.c machine.c machine.h
	clang $(CFLAGS) $(SANITIZE) main.c machine.c -o bf

bf_fast: main.c machine.c machine.h
	clang $(CFLAGS) -O2 main.c machine.c -o bf_fast

web/bf.js: web.c machine.c machine.h
	emcc -std=c17 -O2 web.c machine.c -o web/bf.js -sMODULARIZE -sEXPORT_ES6 \
		-sSINGLE_FILE -sENVIRONMENT=web -sEXPORTED_RUNTIME_METHODS=ccall,HEAPU8

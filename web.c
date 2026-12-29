#include <emscripten.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "machine.h"

static Machine machine;
static char *source = NULL;
static bool loaded = false;

EMSCRIPTEN_KEEPALIVE bool bf_load(const char *text) {
    size_t length = strlen(text);
    if (loaded) {
        machine_free(&machine);
        loaded = false;
    }

    free(source);
    source = malloc(length + 1);
    if (source == NULL) {
        perror("malloc");
        return false;
    }

    size_t count = 0;
    for (size_t i = 0; i < length; i++) {
        if (is_command(text[i])) {
            source[count] = text[i];
            count++;
        }
    }

    source[count] = '\0';

    loaded = machine_init(&machine, source, count);
    return loaded;
}

EMSCRIPTEN_KEEPALIVE size_t bf_ip(void) { return machine.ip; }

EMSCRIPTEN_KEEPALIVE size_t bf_dp(void) { return machine.dp; }

EMSCRIPTEN_KEEPALIVE uint8_t *bf_tape(void) { return machine.tape; }

EMSCRIPTEN_KEEPALIVE int bf_step(void) {
    if (!loaded) {
        return STEP_ERROR;
    }
    StepResult result = step(&machine);
    fflush(stdout);
    return (int)result;
}

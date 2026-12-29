#include "machine.h"

#include <stdio.h>
#include <stdlib.h>

bool is_command(char c) {
    switch (c) {
        case '>':
        case '<':
        case '+':
        case '-':
        case '.':
        case ',':
        case '[':
        case ']':
            return true;
        default:
            return false;
    }
}

static size_t *match_brackets(const char *source, size_t length) {
    size_t *jump = malloc((length + 1) * sizeof *jump);
    size_t *stack = malloc((length + 1) * sizeof *stack);
    if (jump == NULL || stack == NULL) {
        free(jump);
        free(stack);
        perror("malloc");
        return NULL;
    }
    size_t depth = 0;

    for (size_t i = 0; i < length; i++) {
        switch (source[i]) {
            case '[':
                stack[depth] = i;
                depth++;
                break;
            case ']':
                if (depth == 0) {
                    fprintf(stderr, "unmatched ']' at command %zu\n", i);
                    free(jump);
                    free(stack);
                    return NULL;
                }

                depth--;
                size_t top = stack[depth];
                jump[i] = top;
                jump[top] = i;
                break;
            default:
                break;
        }
    }

    if (depth != 0) {
        fprintf(stderr, "unmatched '[' at command %zu\n", stack[depth - 1]);
        free(jump);
        free(stack);
        return NULL;
    }

    free(stack);
    return jump;
}

StepResult step(Machine *m) {
    if (m->ip >= m->length) {
        return STEP_COMPLETE;
    }

    char command = m->source[m->ip];

    switch (command) {
        case '>':
            if (m->dp == TAPE_SIZE - 1) {
                fprintf(stderr, "tape overflow at command %zu\n", m->ip);
                return STEP_ERROR;
            }

            m->dp++;
            break;
        case '<':
            if (m->dp == 0) {
                fprintf(stderr, "tape underflow at command %zu\n", m->ip);
                return STEP_ERROR;
            }

            m->dp--;
            break;
        case '+':
            m->tape[m->dp]++;
            break;
        case '-':
            m->tape[m->dp]--;
            break;
        case '.':
            putchar(m->tape[m->dp]);
            break;
        case ',': {
            fflush(stdout);
            int key = getchar();
            if (key == EOF) {
                m->tape[m->dp] = 0;
            } else {
                m->tape[m->dp] = (uint8_t)key;
            }
            break;
        }
        case '[':
            if (m->tape[m->dp] == 0) {
                m->ip = m->jump[m->ip];
            }
            break;
        case ']':
            if (m->tape[m->dp] != 0) {
                m->ip = m->jump[m->ip];
            }
            break;
    }

    m->ip++;

    return STEP_CONTINUE;
}

bool machine_init(Machine *m, const char *source, size_t length) {
    m->source = source;
    m->length = length;

    size_t *jump = match_brackets(source, length);
    if (jump == NULL) {
        return false;
    }
    m->jump = jump;

    uint8_t *tape = calloc(TAPE_SIZE, sizeof *m->tape);
    if (tape == NULL) {
        free(jump);
        perror("calloc");
        return false;
    }
    m->tape = tape;

    m->dp = 0;
    m->ip = 0;

    return true;
}

bool run(Machine *m) {
    StepResult now = STEP_CONTINUE;
    while (now == STEP_CONTINUE) {
        now = step(m);
    }
    return now == STEP_COMPLETE;
}

void machine_free(Machine *m) {
    free(m->jump);
    free(m->tape);
}

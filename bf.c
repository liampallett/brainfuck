#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define TAPE_SIZE 30000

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

char *read_program(const char *path, size_t *out_len) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        perror(path);
        return NULL;
    }

    int seek = fseek(file, 0, SEEK_END);
    if (seek != 0) {
        perror(path);
        fclose(file);
        return NULL;
    }

    long length = ftell(file);
    if (length == -1) {
        perror(path);
        fclose(file);
        return NULL;
    }

    rewind(file);
    char *buf = malloc((size_t)length + 1);
    if (buf == NULL) {
        perror(path);
        fclose(file);
        return NULL;
    }

    int ch;
    size_t count = 0;
    while ((ch = fgetc(file)) != EOF) {
        if (is_command((char)ch)) {
            buf[count] = (char)ch;
            count++;
        }
    }

    buf[count] = '\0';
    *out_len = count;

    fclose(file);
    return buf;
}

size_t *match_brackets(const char *source, size_t length) {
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

bool run(const char *source, size_t length, const size_t *jump) {
    uint8_t *tape = calloc(TAPE_SIZE, sizeof *tape);
    if (tape == NULL) {
        perror("calloc");
        return false;
    }
    size_t dp = 0;

    for (size_t ip = 0; ip < length; ip++) {
        char command = source[ip];
        switch (command) {
            case '>':
                if (dp == TAPE_SIZE - 1) {
                    fprintf(stderr, "tape overflow at command %zu\n", ip);
                    free(tape);
                    return false;
                }

                dp++;
                break;
            case '<':
                if (dp == 0) {
                    fprintf(stderr, "tape underflow at command %zu\n", ip);
                    free(tape);
                    return false;
                }

                dp--;
                break;
            case '+':
                tape[dp]++;
                break;
            case '-':
                tape[dp]--;
                break;
            case '.':
                putchar(tape[dp]);
                break;
            case ',': {
                fflush(stdout);
                int key = getchar();
                if (key == EOF) {
                    tape[dp] = 0;
                } else {
                    tape[dp] = (uint8_t)key;
                }
                break;
            }
            case '[':
                if (tape[dp] == 0) {
                    ip = jump[ip];
                }
                break;
            case ']':
                if (tape[dp] != 0) {
                    ip = jump[ip];
                }
                break;
        }
    }

    free(tape);
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: ./bf <file.bf>\n");
        return 1;
    }

    size_t length = 0;
    char *source = read_program(argv[1], &length);
    if (source == NULL) {
        return 1;
    }

    size_t *jump = match_brackets(source, length);
    if (jump == NULL) {
        free(source);
        return 1;
    }

    bool success = run(source, length, jump);
    free(source);
    free(jump);

    if (!success) {
        fprintf(stderr, "program execution failed\n");
        return 1;
    }

    return 0;
}

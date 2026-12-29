#include "machine.h"

#include <stdio.h>
#include <stdlib.h>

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

    Machine m;
    bool machine_success = machine_init(&m, source, length);
    if (!machine_success) {
        fprintf(stderr, "machine construction failed\n");
        free(source);
        return 1;
    }

    bool run_success = run(&m);
    machine_free(&m);
    free(source);
    if (!run_success) {
        fprintf(stderr, "run failed\n");
        return 1;
    }

    return 0;
}

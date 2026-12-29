#ifndef MACHINE_H
#define MACHINE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TAPE_SIZE 30000

typedef struct {
    const char *source;
    size_t length;
    size_t *jump;
    uint8_t *tape;
    size_t dp;
    size_t ip;
} Machine;

typedef enum { STEP_CONTINUE, STEP_COMPLETE, STEP_ERROR } StepResult;

bool is_command(char c);
StepResult step(Machine *m);
bool machine_init(Machine *m, const char *source, size_t length);
bool run(Machine *m);
void machine_free(Machine *m);

#endif


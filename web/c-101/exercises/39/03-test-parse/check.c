// Chapter 39 example: the check module. The two counters are private to
// this file.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "check.h"

static int checks_run = 0;
static int checks_failed = 0;

void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

int check_summary(void) {
    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}

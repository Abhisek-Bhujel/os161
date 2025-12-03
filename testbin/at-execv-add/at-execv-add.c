/*
 * at-execv-add - Tests that execv is able to correctly pass arguments to child
 * processes, by computing several sums.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>
#include <errno.h>

#include "../at-helpers/at-helpers.h"

#define ARG_COUNT 8

char progname[] = "/testbin/at-add";

char summands[ARG_COUNT][8] = {
    "7",
    "15",
    "21",
    "42",
    "112",
    "262",
    "367",
    "471"
};

/* plus 2: one for progname at the beginning, one for NULL at the end .*/
char *args[ARG_COUNT + 2] = { 0 };

int
do_add(int arg_count) {
    args[0] = progname;
    for(int i = 0; i < arg_count; ++i) {
        args[i + 1] = summands[i];
    }
    args[arg_count + 1] = NULL;

    pid_t child = fork();
    if(child < 0 || errno != 0) {
        at_fatal_error("fork()");
        return 1;
    }

    if(child) {
        /* If we're the parent, wait for the child */
        waitpid(child, NULL, 0);
        return 0;
    }

    /* If we're the child, then perform the add. */
    int err = execv("/testbin/at-add", args);
    if(err < 0 || errno != 0) {
        at_fatal_error("execv()");
        _exit(0);
        return 1; /* child always returns non-zero */
    }

    /* Also as the child, be sure to exit. */
    _exit(0);

    /* If we're the child, and _exit doesn't work, signal to main() to
     * break the loop. */
    return 1;
}

int
main() {
    for(int i = 1; i < ARG_COUNT; ++i) {
        int err = do_add(i);
        /* Exit the loop early if we run into an error. */
        if(err) return 0;
    }

    return 0;
}

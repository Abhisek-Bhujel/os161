/*
 * at-execv-simple - Does a simple call to execv() to check that we can
 * successfully pass arguments to a child program.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

#include "../at-helpers/at-helpers.h"

int
main() {
    const char *args[] = {
        "hello",
        "world",
        "execv",
        "is",
        "working",
        "now?"
    };

    int err = execv("/testbin/at-args", (char**)args);
    if(err < 0 || errno != 0) {
        at_fatal_error("execv()");
    }
}

/*
 * at-exit-exits - Makes sure that _exit actually exits the program.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

int
main() {
    /* Note: In some broken implementations of _exit, we will see this message
     * appear more than once, which is also an error. */
    printf("EXPECTED\n");

    _exit(0);

    printf("UNEXPECTED\n");
}

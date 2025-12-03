/*
 * at-args - Simple program that prints out its arguments. Not directly run as
 * a test, but used for testing execv.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

int
main(int argc, char **argv) {
    for(int i = 0; i < argc; ++i) {
        printf("ARG %d: %s\n", i, argv[i]);
    }
}

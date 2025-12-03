/*
 * at-args-noargv0 - Simple program that prints its arguments, except for
 * argv[0], as we don't care what argv[0] is that much for the parameter passing
 * part of the project.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

int
main(int argc, char **argv) {
    /* skip argv[0] */
    for(int i = 1; i < argc; ++i) {
        printf("ARG %d: %s\n", i, argv[i]);
    }
}

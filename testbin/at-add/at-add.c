/*
 * at-add - Adds all the arguments up as numbers. This is not tested directly
 * but is used to test execv.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

int
main(int argc, char **argv) {
    int sum = 0;

    for(int i = 1; i < argc; ++i) {
        sum += atoi(argv[i]);
    }

    printf("SUM: %d\n", sum);
}

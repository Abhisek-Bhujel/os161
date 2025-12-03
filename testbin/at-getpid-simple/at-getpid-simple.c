/*
 * at-getpid-simple: check that getpid always returns the same value.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

int
main() {
    for(int i = 0; i < 5; ++i) {
        printf("CALLED getpid(): %d\n", getpid());
    }
}
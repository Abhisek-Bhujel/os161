/*
 * at-getppid-stable - Ensures that getppid() is stable while the parent process
 * is still alive.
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
    pid_t pid = fork();

    if(pid < 0 || errno != 0) {
        at_fatal_error("fork()");
        return 0;
    }

    /* As the child, we will print out getppid() several times to make sure
     * it stays the same. */
    if(!pid) {
        for(int i = 0; i < 5; ++i) {
            printf("CALLED getppid(): %d\n", getppid());
        }
    }
    else {
        /* As the parent, we will make sure we stay alive long enough for the
         * child to print its messages. */
        waitpid(pid, NULL, 0);
    }
}

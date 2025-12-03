/*
 * at-fork-pidagree - checks whether child and parent agree on what each other's
 * PID values are.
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

    if(pid) {
        /* Parent code */
        printf("PARENT: getpid  = %d fork   = %d\n", getpid(), pid);
    }
    else {
        /* Child code */
        printf("CHILD:  getppid = %d getpid = %d\n", getppid(), getpid());
    }
}

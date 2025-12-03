/*
 * at-waitpid-waits - Checks that waitpid is able to actually wait for the
 * child process.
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
        /* Parent waits for the child, then prints out a message. */
        int code = waitpid(pid, NULL, 0);
        if(code < 0) {
            at_fatal_error("waitpid()");
            return 0;
        }
        printf("PARENT\n");
     
         /* The parent message should appear after the child message. */
    }
    else {
        /* Child waits, then prints out a message. */
        sleep(3);
        printf("CHILD\n");
    }

    return 0;
}

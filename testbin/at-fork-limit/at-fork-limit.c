/*
 * at-fork-limit - checks to make sure that fork() eventually returns an error
 * if called in a loop.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>
#include <errno.h>

int
main() {
    int success = 0;

    for(;;) {
        pid_t pid = fork();
        if(pid == 0) {
            /* Child process -- print a message, then exit.
             * Until the parent reaps us, we should at least be taking up
             * space in the process table, so we should exhaust the PID resource
             * if nothing else. */
            printf("CHILD\n");
            return 0;
        }
        else {
            /* Parent process. Keep looping, or, if we got an error, print
             * the error and exit. */
            if(pid < 0 || errno != 0) {
                printf("PARENT: success = %d\n", success);
                printf("PARENT: fork error = %d - %s\n", errno, strerror(errno));
                break;
            }

            /* If we didn't get an error, we got a success, so update the
             * success counter. */
            success += 1;
        }
    }
}

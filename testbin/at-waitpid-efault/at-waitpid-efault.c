/*
 * at-waitpid-efault - Checks that waitpid will return EFAULT when we pass a
 * pointer to kernel space as the status argument.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>
#include <errno.h>

#include "../at-helpers/at-helpers.h"

int
main() {
    pid_t pid = fork();
    if(pid < 0 || errno != 0) {
        at_fatal_error("fork()");
        return 0;
    }

    /* Parent code */
    if(pid) {
        /* On MIPS, this is in kernel space */
        int *status = (int*)0xF00DF00D;

        int err = waitpid(pid, status, 0);
        
        at_expect_error(err);
    }
}

/*
 * at-waitpid-exitcodes - Makes sure that we can get the correct exit code from
 * each child process.
 */

/* Include some standard headers (add more as needed) */
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>

#include "../at-helpers/at-helpers.h"

int
do_computation(int input_value) {
    int value = input_value * 3 + 4;
    /* We only require you support exit codes 0-255. */
    value &= 0xFF;
    return value;
}

#define CHILD_COUNT 8

static int global_data = 0;

void
child() {
    /* Make the child wait slightly */
    sleep(1);

    /* Communicate do_computation through _exit */
    _exit(do_computation(global_data));
}

int
main() {
    pid_t pids[CHILD_COUNT];
    /* Used to keep track of exit codes */
    int input_values[CHILD_COUNT];

    /* Create several child processes, have them do a computation, and then
     * communicate that to us through the return code. */
    for(int i = 0; i < CHILD_COUNT; ++i) {
        /* Create somewhat interesting input values for the computation */
        global_data += 1;
        global_data *= 5;
        input_values[i] = global_data;

        pids[i] = fork();
        
        if(pids[i] < 0 || errno != 0) {
            /* This fork() MUST succeed for the test. The OS should be able to
             * support at least ~10 processes so this shouldn't be a burden. */
            at_fatal_error("fork()");
            return 0;
        }

        if(pids[i] == 0) {
            /* Child process--run child logic */
            child();
            /* If we get to this return, the _exit wasn't called properly, 
             * and test will end up failed. */
            return 0;
        }

        /* If we're the parent, we'll just loop around again. */
    }

    /* Now that all the children are created, we can waitpid() all of them
     * and make sure that the data is correct. */
    for(int i = 0; i < CHILD_COUNT; ++i) {
        int status;
        int err = waitpid(pids[i], &status, 0);
        if(err < 0 || errno != 0) {
            /* This waitpid() MUST succeed for the test. There is no real
             * reason it should fail. */
            at_fatal_error("waitpid()");
            return 0;
        }

        /* Assume that the lower 8 bits of status are the exit code. */
        status &= 0xFF;

        int compare = do_computation(input_values[i]);
        printf("CHILD %d: status: %3d, correct: %3d\n", i, status, compare);
    }
}

/*
 * at-waitpid-nochild - Tests that waitpid returns some error code if we wait
 * on a nonsense PID.
 * 
 * This test is not very specific. waitpid() is supposed to be somewhat open
 * ended. So the only thing we test is the following: If we waitpid() on a PID
 * that does not exist at all in the system, then SOME error code should be 
 * returned. We don't care which errno, just that it is non-zero.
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
    /* We need to fabricate a PID that definitely doesn't exist in the system.
     *
     * If we are being run by the automated tester, the only processes that
     * exist in the system are:
     * 1) Ourselves
     * 2) Possibly our parent, if the OS menu thread is considered a "process"
     *    in your implementation.
     * 
     * So the only 2 VALID pids in the entire system should be getpid() and
     * getppid(), and as long as the pid we try to use doesn't match those,
     * it should be fine. */

    pid_t invalid = 0xF00D;
    for(;;) {
        /* Mutate the PID until it doesn't match getpid() or getppid(). */
        if(invalid == getpid()) { invalid += 1; continue; }
        if(invalid == getppid()) { invalid += 1; continue; }
        break;
    }

    /* Now, we can perform the waitpid. */
    int err = waitpid(invalid, NULL, 0);
    /* It should return an error. */
    at_expect_error(err);

    return 0;
}

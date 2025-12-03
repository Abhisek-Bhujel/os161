#ifndef AT_HELPERS_H
#define AT_HELPERS_H

/* This header file defines some static inline helper functions for use in the
 * automated test code.
 *
 * Essentially, we will just compile a copy of each function into all of the
 * test programs that use it. This isn't the most sophisticated library
 * function strategy--but it does work, and helps make the automated tests
 * have more consistent messaging. */

#include <errno.h>

/**
 * Helper function for printing fatal error messages in a consistent format.
 * 
 * If we print one of these, then we essentially ran into a problem where a
 * syscall failed in a situation where it really has no reason to fail for
 * that test case. This usually means that that syscall is either unimplemented,
 * or is partially broken, and that it will need to be either implemented or
 * fixed so that the rest of the test case can run.
 */
static inline void
at_fatal_error(const char *function) {
    printf("FATAL: %s had error %d - %s\n", function, errno, strerror(errno));
}

/**
 * Prints a message based on a function that we expect to fail.
 * 
 * We pass the return value from the function, which should be negative. Then,
 * this function prints out either that we did get an error, and the associated
 * errno and error string, or that we got no error.
 */
static inline void
at_expect_error(int retval) {
    /* Check both of these. Otherwise, we did not actually *correctly* receive
     * an error. */
    if(retval < 0 && errno != 0) {
        printf("GOT ERROR: %d - %s\n", errno, strerror(errno));
    }
    else {
        printf("GOT NO ERROR\n");
    }
}

#endif
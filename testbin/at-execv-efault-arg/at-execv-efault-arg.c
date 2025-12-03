/*
 * at-execv-efault-arg - Checks that execv() will return EFAULT when we pass a
 * pointer to kernel space as one of the points inside argv.
 * 
 * Note that execv() should also return EFAULT in other cases, such as when
 * the argv array itself points inside kernel space.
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
    /* On MIPS, this is in kernel space */
    char *invalid = (char*)0xF00DF00D;

    const char *args[] = {
        "hello",
        "world",
        "execv",
        "is",
        "faulting",
        invalid
    };

    int err = execv("/testbin/at-args", (char**)args);
    
    at_expect_error(err);
}

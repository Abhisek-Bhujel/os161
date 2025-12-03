#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*
 * Nonstandard (hence the __) version of puts that doesn't append
 * a newline.
 *
 * Returns the length of the string printed.
 */

int
__puts(const char *str)
{
	int count = strlen(str);

	/* Perform the __puts as a single write call. This is both more efficient
	 * and helps with the interleaving aspect, etc. */
	write(STDOUT_FILENO, str, count);

	return count;
}

#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*
 * C standard I/O function - print a string and a newline.
 */

int
puts(const char *s)
{
	/* Very annoying:
	 * GCC will optimize e.g. printf("thing\n") to puts, which breaks our
	 * non-interleaving logic inside printf, because we're no longer calling
	 * printf. GCC also won't just call our __puts, because it doesn't know
	 * about that. So, to provide at least some non-interleaving here, we print
	 * in up to two chunks: the last 63 bytes of the string, plus '\n', and then
	 * the rest of the string before that. */

	char last_chunk[64];
	size_t len = strlen(s);

	size_t last_chunk_len = 0;
	size_t last_chunk_idx = 0;

	if(len > 63) {
		/* Print first chunk */
		size_t first_len = len - 63;
		write(STDOUT_FILENO, s, first_len);

		last_chunk_len = 63;
		last_chunk_idx = len - 63;
	}
	else {
		last_chunk_len = len;
	}
	
	/* Copy remaining len to last_chunk. */
	memcpy(last_chunk, s + last_chunk_idx, last_chunk_len);
	last_chunk[last_chunk_len] = '\n'; /* Include the newline */

	/* At this point, last_chunk_len is at most 63, while the buffer length
	 * is at most 64; i.e. we need to add 1 to the length to include the
	 * newline. */
	write(STDOUT_FILENO, last_chunk, last_chunk_len + 1);
	return 0;
}

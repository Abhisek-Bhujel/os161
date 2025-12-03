#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>

/*
 * printf - C standard I/O function.
 */

/* Slightly buffer input before SYS_write'ing it out. This is helpful when
 * writing test programs, as it makes the output less interleaved (or, maybe
 * more accurately, interleaved in a more useful way). */
#define PRINTF_BUF_SIZE 64

struct __printf_buf {
	char buf[PRINTF_BUF_SIZE];
	size_t buflen;
};

static
void
__printf_send_byte(struct __printf_buf *p, char byte) {
	/* Invariant: buflen is not yet at the PRINTF_BUF_SIZE, because we flush
	 * at the end of this function if we fill the buffer. */
	p->buf[p->buflen++] = byte;

	/* If we fill the buffer, flush it using write syscall and reset. */
	if(p->buflen >= PRINTF_BUF_SIZE) {
		write(STDOUT_FILENO, p->buf, p->buflen);
		p->buflen = 0;
	}
}

/*
 * Function passed to __vprintf to do the actual output.
 */
static
void
__printf_send(void *mydata, const char *data, size_t len)
{
	/* Our mydata is the buffer */
	struct __printf_buf *p = mydata;

	for (size_t i = 0; i < len; ++i) {
		__printf_send_byte(p, data[i]);
	}
}

/* printf: hand off to vprintf */
int
printf(const char *fmt, ...)
{
	int chars;
	va_list ap;
	va_start(ap, fmt);
	chars = vprintf(fmt, ap);
	va_end(ap);
	return chars;
}

/* vprintf: call __vprintf to do the work. */
int
vprintf(const char *fmt, va_list ap)
{
	/* stack allocated buf */
	struct __printf_buf buf;
	buf.buflen = 0;

	int result = __vprintf(__printf_send, &buf, fmt, ap);

	/* Flush any unprinted data in the buffer. */
	if(buf.buflen > 0) {
		write(STDOUT_FILENO, buf.buf, buf.buflen);
	}

	return result;
}

# testbins ideally SHOULD recompile whenever we change libc. This is annoying,
# though, because that means they need to be aware that we changed the source
# files, which means they need to know all of the source files to libc.
#
# So, we provide a helper makefile that makes it easy to learn the names of
# the source files for libc.
#
# NOTE: You should have included .config before including this.

# Printf implementation
LIBC_SRCS+=__printf.c snprintf.c printf.c

# C files for standard string operations
LIBC_SRCS+=atoi.c bzero.c \
      memcmp.c memcpy.c memmove.c memset.c \
      strcat.c strchr.c strcmp.c strcpy.c strlen.c strrchr.c \
      strtok.c strtok_r.c

# Standard I/O functions
LIBC_SRCS+=__assert.c __puts.c err.c getchar.c putchar.c puts.c 

# Other stuff
LIBC_SRCS+=abort.c errno.c exit.c getcwd.c random.c strerror.c system.c time.c

# Machine-dependent setjmp implementation
LIBC_SRCS+=$(PLATFORM)-setjmp.S

LIBC_SRCS_OSTREE=$(addprefix $(OSTREE)/lib/libc/,$(LIBC_SRCS))
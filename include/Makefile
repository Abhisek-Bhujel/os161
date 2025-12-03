# Install our "include" files into the compiled kernel root.
#
# If we had a C compiler installed on our compiled kernel, this would be
# necessary so that the compiler could find the system headers and standard C
# headers. Unfortunately for GMU we do not quite get to the point where we can
# run a C compiler on the compiled kernel -- we would need to support the
# read/write/open/close system calls at a minimum.

HEADERS= \
	assert.h \
	err.h \
	errno.h \
	fcntl.h \
	limits.h \
	setjmp.h \
	stdarg.h \
	stdio.h \
	stdlib.h \
	string.h \
	time.h \
	unistd.h \
	sys/ioctl.h \
	sys/reboot.h \
	sys/stat.h \
	sys/types.h \
	sys/wait.h 

include ../mk/install-headers.mk
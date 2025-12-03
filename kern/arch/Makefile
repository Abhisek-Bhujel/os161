include ../../.config # For PLATFORM

# This Makefile only has one responsibility: Installing machine-dependent headers.
# See the Makefile under 'kern' for the actual kernel compilation.

# Install the "machine" headers that we want.
# These should always be the same for all architectures, so just switch the
# HEADERS_SRC_DIR based on PLATFORM.
HEADERS= \
	asmdefs.h \
	setjmp.h \
	types.h
# The headers are coming from this directory...
HEADERS_SRC_DIR=$(PLATFORM)/include/machine
# And are installed into $(OSTREE)/root/include/<this directory> (machine)
HEADERS_TARGET_DIR=machine

include ../../mk/install-headers.mk
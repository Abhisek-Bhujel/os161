# Before include'ing .config, we error check it ourselves.
# This is so we can generate a helpful error in the case
# that it doesn't exist.
ifeq (,$(wildcard .config))
  $(error Could not find .config -- try running ./configure to generate a .config)
endif

include .config

# Arguments: <directory> [args]
# Assumes that we're calling Makefile. If not, provide -f to args
do-mk=$(MAKE) -C $(1) -s $(2) || exit $$?

# Argument: <what> e.g. make, make clean
do-mk-everything= \
	$(call do-mk,kern/,$(1)); \
	$(call do-mk,kern/arch,$(1)); \
	$(call do-mk,lib/libc/,$(1)); \
	$(call do-mk,lib/crt0/,$(1)); \
	$(call do-mk,./,-f userspace-programs.mk $(1)); \
	$(call do-mk,include,$(1));

all:
# Double check that the module is loaded. This makes sure we exit out
# early if the compilation won't work at all.
	@if ! cs161-gcc -v >/dev/null 2>&1; then echo "$$(tput setaf 1)ERROR:$$(tput sgr0) cs161-gcc not found. Please run module load sys161/2.0.8"; exit 1; fi
	+@$(call do-mk-everything,)

# Include the core-fns for do-show-clean, do-clean and do-clean-symlink
include mk/core-fns.mk

# Main clean rule: Delete all the compiled files. This calls 'make clean'
# all the other makefiles, but also handles all of the .o and .d in the tree.
clean::
# Automatically use -j8 for the inner make clean. This seems a bit silly,
# but it does speed it up.
	+@$(call do-mk-everything,clean -j8)
# Delete files recursively with rm -r. No -f needed because all the directories
# are clean.
	@if [ -d compile ]; then rm -r compile; fi

.PHONY: all clean

# Check the error conditions, so that the makefile fails fast in case something is wrong.
include mk/mk-check-detailed.mk
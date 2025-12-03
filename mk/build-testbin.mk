THIS_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

# We let build-testbin.mk work for sbin and bin executables as well, as
# long as they specify the install directory. This makes it simpler to
# maintain--fewer nested "include"s.
INSTALL_DIR?=testbin

# IMPORTANT: crt0 must come become libc

# Note that these implicitly become dependencies, which is good, because we
# want to rebuild if libc changes.
EXTRA_OBJS += $(OSTREE)/compile/lib/crt0/crt0.o $(OSTREE)/compile/lib/libc/libc.a 

include $(THIS_DIR)build-linked.mk

# Fetch the libc sources for our dependencies below.
include $(OSTREE)/lib/libc/libc-src.mk

$(OSTREE)/compile/lib/libc/libc.a: $(LIBC_SRCS_OSTREE)
	+make -C $(OSTREE)/lib/libc

$(OSTREE)/compile/lib/crt0/crt0.o: $(OSTREE)/lib/crt0/$(PLATFORM)-crt0.S
	+make -C $(OSTREE)/lib/crt0

$(OSTREE)/root/$(INSTALL_DIR)/$(TARGET_NAME): $(TARGET_PATH)
	@mkdir -p $(OSTREE)/root/$(INSTALL_DIR)
# Install this file in the $(INSTALL_DIR) directory.
	$(call do-install,$(TARGET_PATH),$@)

# For the top-level makefile to automatically detect that we want to rebuild,
# we need to indirectly show it our output files (our $(TARGET_PATH), and also
# the installed target), as it doesn't have a direct way to get that.
#
# Essentially, this list should include any file that, if it is out of date,
# we want it to be rebuilt for sure.
#
# That way the top-level makefile works as expected.
DESIRED_TARGETS=$(TARGET_PATH) $(OSTREE)/root/$(INSTALL_DIR)/$(TARGET_NAME)

DEPEND_MK=$(dir $(TARGET_PATH))depend.mk

# Important: We depend on the DEP paths to make sure we don't actually build
# depend.mk until the dependency files are ready.
$(DEPEND_MK): $(C_SRC_PATHS) | $(OBJ_DIR_REQ)
	$(call do-show-gen,$@)
# Truncate the file using >. The main recipe is the $(DESIRED_TARGETS), as those
# are what we actually want to buid.
	@echo ".SUFFIXES:" > $(DEPEND_MK)
	@echo >> $(DEPEND_MK)

# Create a special rule just for depend.mk: It depends on the executable,
# but doesn't actually depend directly on libc, etc. But it does depend on the
# .o's -- it is essentially the "entry point" into making sure Make cares about
# the rebuild.
	@echo -n "$(DEPEND_MK): $(DESIRED_TARGETS)" >> $(DEPEND_MK)
	# Generate the .o preqequisites.
	@$(foreach obj,$(C_OBJ_PATHS),echo -n " $(obj)" >> $(DEPEND_MK) ; )
	@echo -e "\n" >> $(DEPEND_MK)

# The core idea with the makefile is that, any of $(DESIRED_TARGETS), or any of
# the object files, require us to execute this rule in depend.mk for things to
# be recompiled. Then, the .d fragments that we -include tell make how to check
# whether the .o files are up to date or not.
#
# We make depend.mk rely on both the $(DESIRED_TARGETS) and the .o files,
# so that if either are out of date, they will be rebuilt.
#
# The way to actually do this is as follows: We say that the rule that we make
# rebuilds ALL the object files. Then, we have each of the things we also want
# to rebuild depend on the object file.
#
# That way, Make knows that to build a given .o file, it has to execute our
# "rebuild" instructions. Then, it knows that the .o is out of date due to the
# -includes. Finally, it knows that if we're trying to build e.g. $(TARGET_PATH),
# then that depends on the .o files, and so it needs to make sure the .o files
# are up to date, which results in the rebuild command as discussed.
#
# One particularly subtle note: The way the top-level build script detects to
# RELINK if the link step fails is that depend.mk will be newer (because we
# regenerated it based on the C files) and so depend.mk, seeing that it is newer
# than the old executable, will rebuild.
	@echo -n "$(DESIRED_TARGETS)" >> $(DEPEND_MK)
# Manually add a libc dependency and crt0 dependency.
# This will helpfully rebuild the testbins correctly if we do "make" from the
# top-level directory. It won't if we do make -f userspace-programs.mk, but it
# doesn't seem worth adding all the extra .c files to every depend.mk just for
# that one case.
	@echo -n ": $(OSTREE)/compile/lib/libc/libc.a $(OSTREE)/compile/lib/crt0/crt0.o" >> $(DEPEND_MK)
# we generate a copy of the "rebuild" recipe here to handle the libc case. In
# particular, we need to trigger the rebuild, but with respect to the things
# that will actually be updated when libc updates.
ifeq ($(MAKEFILE_COLORS),y)
	@echo -e "\n\t@echo -e \"\$$\$$(tput setaf 3)REBUILD \$$\$$(tput sgr0)$(TARGET_PATH)\"" >> $(DEPEND_MK)
else
	@echo -e "\n\t@echo -e \"REBUILD $(TARGET_PATH)\"" >> $(DEPEND_MK)
endif
	@echo -e "\t+@$(MAKE) -C $(dir $(TARGET_ORIGINAL_PATH)) -s all" >> $(DEPEND_MK)

	@echo >> $(DEPEND_MK)

# Now create the rule where all object files will be rebuilt.
	@$(foreach obj,$(C_OBJ_PATHS),echo -n " $(obj)" >> $(DEPEND_MK) ; )
	@echo -n ": " >> $(DEPEND_MK)
# Generate the actual recipe.
ifeq ($(MAKEFILE_COLORS),y)
	@echo -e "\n\t@echo -e \"\$$\$$(tput setaf 3)REBUILD \$$\$$(tput sgr0)$(TARGET_PATH)\"" >> $(DEPEND_MK)
else
	@echo -e "\n\t@echo -e \"REBUILD $(TARGET_PATH)\"" >> $(DEPEND_MK)
endif
	@echo -e "\t+@$(MAKE) -C $(dir $(TARGET_ORIGINAL_PATH)) -s all" >> $(DEPEND_MK)

	@echo >> $(DEPEND_MK)

# We -include every dependency file that we might generate.
# This solves all our issues with jank -- it's possible that the .d files aren't
# available yet in the filesystem, but that won't matter because we're just
# -include'ing them.
	@$(foreach dep,$(C_DEP_PATHS),echo "-include $(dep)" >> $(DEPEND_MK) ; )

# Files that we install.
install:: $(OSTREE)/root/$(INSTALL_DIR)/$(TARGET_NAME) $(DEPEND_MK)

clean::
	$(call do-clean,$(DEPEND_MK))
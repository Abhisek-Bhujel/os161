TARGET_NAME=$(abspath crt0.o)
SRCS-y=$(abspath $(PLATFORM)-crt0.S)

include ../../mk/core.mk

# Assemble the crt0 for the current platform. Depend on .config in case
# the platform gets changed.
$(TARGET_PATH): $(SRCS-y) ../../.config | $(OBJ_DIR_REQ)
	$(call do-cc,$@,$<,$(CFLAGS))

clean::
	$(call do-clean,crt0.o)
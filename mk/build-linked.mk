THIS_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

TARGET_PREFIX?=
EXTRA_OBJS?=

include $(THIS_DIR)core.mk

$(TARGET_PATH): $(C_OBJ_PATHS) $(S_OBJ_PATHS) $(EXTRA_OBJS)
	$(call do-link,$@,$^,$(LDFLAGS))




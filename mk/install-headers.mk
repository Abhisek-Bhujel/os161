THIS_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

HEADERS?=
HEADERS_SRC_DIR?=.
HEADERS_TARGET_DIR?=.

include $(THIS_DIR)core.mk

HEADERS_INSTALLED=$(HEADERS:%=$(OSTREE)/root/include/$(HEADERS_TARGET_DIR)/%)

# Depend on some directories created by core.mk.
$(HEADERS_INSTALLED): $(OSTREE)/root/include/$(HEADERS_TARGET_DIR)/%.h: $(HEADERS_SRC_DIR)/%.h | $(addsuffix ./,$(sort $(dir $(HEADERS_INSTALLED))))
	$(call do-install,$<,$@)

install:: $(HEADERS_INSTALLED)
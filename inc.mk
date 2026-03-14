MIDI64_DIR = $(dir $(lastword $(MAKEFILE_LIST)))

OBJS += $(BUILD_DIR)/$(MIDI64_DIR)src/midi64.o
CFLAGS += -I$(MIDI64_DIR)include/

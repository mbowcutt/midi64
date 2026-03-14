.PHONY: test clean

BUILD_DIR=build

include $(N64_INST)/include/n64.mk
include inc.mk

OBJS += $(BUILD_DIR)/test/main.o

test: test.z64

test.z64: N64_ROM_TITLE="MIDI64 TEST ROM"

$(BUILD_DIR)/test.elf: $(OBJS)

clean:
	rm -rf build
	rm *.z64


ROOT := $(abspath ..)

OO_PS4_TOOLCHAIN ?=
GOLDHEN_SDK ?=

CC := clang
LD := ld.lld
CREATE_FSELF := $(OO_PS4_TOOLCHAIN)/bin/linux/create-fself

BUILD_DIR := build
OUTPUT_DIR := bin
TARGET := $(OUTPUT_DIR)/NoahsModz.prx
ELF := $(BUILD_DIR)/NoahsModz.elf

COMMON_DIR := $(ROOT)/common
INCLUDE_DIR := $(ROOT)/include
SOURCE_DIR := source

DEFINES := \
	-D_BSD_SOURCE=1 \
	-D__BSD_VISIBLE=1 \
	-D__PS4__=1 \
	-DOO=1 \
	-D__OPENORBIS__=1 \
	-D__OOPS4__=1 \
	-D__FINAL__=1

CFLAGS := \
	--target=x86_64-pc-freebsd12-elf \
	-fPIC \
	-funwind-tables \
	-c \
	-isysroot $(OO_PS4_TOOLCHAIN) \
	-isystem $(OO_PS4_TOOLCHAIN)/include \
	-I$(GOLDHEN_SDK)/include \
	-I$(COMMON_DIR) \
	-I$(INCLUDE_DIR) \
	-I$(SOURCE_DIR) \
	$(DEFINES)

LDFLAGS := \
	-m elf_x86_64 \
	-pie \
	--script $(OO_PS4_TOOLCHAIN)/link.x \
	-e _init \
	--eh-frame-hdr \
	-L$(OO_PS4_TOOLCHAIN)/lib \
	-L$(GOLDHEN_SDK) \
	-lc \
	-lSceLibcInternal \
	-lGoldHEN_Hook \
	-lScePad \
	-lSceUserService \
	-lkernel \
	-lSceSysmodule

OBJECTS := \
	$(BUILD_DIR)/main.o \
	$(BUILD_DIR)/menu_draw_list.o \
	$(BUILD_DIR)/menu_render.o \
	$(BUILD_DIR)/plugin_common.o

.PHONY: all check clean

all: check $(TARGET)

check:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "OO_PS4_TOOLCHAIN is not set"; exit 1)
	@test -n "$(GOLDHEN_SDK)" || (echo "GOLDHEN_SDK is not set"; exit 1)
	@test -f "$(OO_PS4_TOOLCHAIN)/link.x" || (echo "OpenOrbis linker script not found"; exit 1)
	@test -f "$(GOLDHEN_SDK)/build/crtprx.o" || (echo "GoldHEN crtprx.o not found"; exit 1)
	@test -f "$(GOLDHEN_SDK)/libGoldHEN_Hook.a" || (echo "GoldHEN static library not found"; exit 1)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OUTPUT_DIR):
	mkdir -p $(OUTPUT_DIR)

$(BUILD_DIR)/main.o: $(SOURCE_DIR)/main.c $(SOURCE_DIR)/menu_draw_list.h $(SOURCE_DIR)/menu_render.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/menu_draw_list.o: $(SOURCE_DIR)/menu_draw_list.c $(SOURCE_DIR)/menu_draw_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/menu_render.o: $(SOURCE_DIR)/menu_render.c $(SOURCE_DIR)/menu_render.h $(SOURCE_DIR)/menu_draw_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/plugin_common.o: $(COMMON_DIR)/plugin_common.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(TARGET): $(OBJECTS) | $(OUTPUT_DIR)
	$(LD) \
		$(GOLDHEN_SDK)/build/crtprx.o \
		$(OBJECTS) \
		-o $(ELF) \
		$(LDFLAGS)

	$(CREATE_FSELF) \
		-in=$(ELF) \
		-out=$(BUILD_DIR)/NoahsModz.oelf \
		--lib=$(TARGET) \
		--paid 0x3800000000000011

clean:
	rm -rf $(BUILD_DIR) $(OUTPUT_DIR)

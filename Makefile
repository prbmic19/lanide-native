CC = gcc
CCFLAGS = -Wall -Wextra -Wpedantic
ASMSRC = rassembler.c
EMUSRC = rnat.c
ASMEXE = rassembler.exe
EMUEXE = rnat.exe

DEBUG ?= 0
ifeq ($(DEBUG), 1)
	CCFLAGS += -ggdb -g3 -fno-inline -O0
	BUILD_DIR = debug
else
	CCFLAGS += -s -O2
	BUILD_DIR = release
endif

all: $(BUILD_DIR) assembler emulator

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

assembler: $(ASMSRC)
	$(CC) $(CCFLAGS) $(ASMSRC) -o $(BUILD_DIR)/$(ASMEXE)

emulator: $(EMUSRC)
	$(CC) $(CCFLAGS) $(EMUSRC) -o $(BUILD_DIR)/$(EMUEXE)

clean:
	pwsh -Command Remove-Item -Recurse -Force $(BUILD_DIR)/*

.PHONY: all clean
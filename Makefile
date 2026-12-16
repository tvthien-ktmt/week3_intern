
CROSS = riscv64-unknown-elf-

CC = $(CROSS)gcc
OBJDUMP = $(CROSS)objdump

CFLAGS = -march=rv64imac -mabi=lp64 -mcmodel=medany \
         -ffreestanding -nostdlib -Wall -O0

LDFLAGS = -T linker/linker.ld -nostdlib -Wl,--build-id=none

SRC = src/start.S src/trap.S src/main.c src/uart.c src/timer.c src/interrupt.c
TARGET = build/firmware.elf

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf build/*

disasm: $(TARGET)
	$(OBJDUMP) -d $(TARGET)

.PHONY: all clean disasm

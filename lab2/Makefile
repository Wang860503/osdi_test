CC := aarch64-linux-gnu-gcc
LD := aarch64-linux-gnu-ld
OBJCOPY := aarch64-linux-gnu-objcopy

CFLAGS := -fno-stack-protector
LDFLAGS := -T linker.ld
TARGET := bootloader.img
ELF := bootloader.elf

SRC_S := $(wildcard *.S)
SRC_C := $(wildcard *.c)
OBJS := $(SRC_S:.S=.o) $(SRC_C:.c=.o)

.PHONY : all clean run 

all: $(TARGET)

$(TARGET): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(ELF): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.S
	@$(CC) $(CFLAGS) -c $< -o $@

%.c: %.S
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf *.o $(ELF) $(TARGET)

run:
	@qemu-system-aarch64 -M raspi3ap -kernel $(TARGET) -display none -serial null -serial pty

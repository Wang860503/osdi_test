CC := aarch64-linux-gnu-gcc
LD := aarch64-linux-gnu-ld
OBJCOPY := aarch64-linux-gnu-objcopy

CFLAGS := -fno-stack-protector
LDFLAGS := -T linker.ld
TARGET := kernel.img
ELF := kernel.elf

SRC_S := $(wildcard *.S)
SRC_C := $(wildcard *.c)
OBJS := $(SRC_S:.S=.o) $(SRC_C:.c=.o)

.PHONY : all clean run debug

all: $(TARGET)

$(TARGET): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(ELF): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.S
	@$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf *.o $(ELF) $(TARGET)

run: $(TARGET)
	@#qemu-system-aarch64 -M raspi3ap -kernel $(TARGET) -display none -d in_asm -serial null -serial stdio
	@qemu-system-aarch64 -M raspi3ap -kernel $(TARGET) -display none -serial null -serial stdio

debug: $(TARGET)
	@qemu-system-aarch64 -M raspi3ap -kernel $(TARGET) -display none -d in_asm -serial null -serial stdio -S s


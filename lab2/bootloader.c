#include "uart.h"
#include <stdint.h>

#define KERNEL_LOAD_ADDR 0x80000
#define BOOT_MAGIC 0x544F4F42 // "BOOT" Little-endian

void uart_boot_load(uint64_t dtb_addr) {
	uart_puts("UART Bootloader ready at 0x60000. Waiting for image...\n");

	uint32_t magic = 0;
	while(magic != BOOT_MAGIC) {
		magic = (magic >> 8) | ((uint32_t)uart_getc_raw() << 24);
	}

	uint32_t size = uart_read_u32();
	uint32_t expected_sum = uart_read_u32();

	uint8_t *dst = (uint8_t *)KERNEL_LOAD_ADDR;
	uint32_t calc_sum = 0;
	for (uint32_t i = 0; i < size; i++) {
		uint8_t b = uart_getc_raw();
		dst[i] = b;
		calc_sum += b;
	}

	if (calc_sum != expected_sum) {
		uart_puts("Checksum error! Expected: %d, Got: %d\n", expected_sum, calc_sum);
		return;
	}

	uart_puts("Image loaded(%d bytes). Jumping to 0x80000...\n", size);

	asm volatile(
		"ic iallu\n"
		"dsb sy\n"
		"isb\n"
	);

	void (*kernel_entry)(uint64_t) = (void (*)(uint64_t))KERNEL_LOAD_ADDR;
	kernel_entry(dtb_addr);
}

void main(int argc, char **argv) {
	uart_boot_load((uint64_t)argv[1]);
}

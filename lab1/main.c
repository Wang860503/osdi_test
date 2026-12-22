#include "uart.h"
#include "shell.h"
#include "cpio.h"

void main(int argc, char **argv) {
	uart_init();
	cpio_init();
	uart_puts("hello, Mini uart\n");

	shell_init();

	while(1) {
		asm volatile("wfe");
	}
}

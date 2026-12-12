#include "uart.h"
#include "shell.h"

void main(int argc, char **argv) {
	uart_init();
	uart_puts("hello, Mini uart\n");

	shell_init();

	while(1) {
		asm volatile("wfe");
	}
}

#include "uart.h"

void main(void) {
	uart_init();
	uart_puts("hello, Mini uart\n");

	while(1) {
		char c = uart_getc();
		if (c == '\r') {
			uart_puts("\n");
		} else {
			uart_send(c);
		}
	}
}

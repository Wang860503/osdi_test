#include "shell.h"
#include "uart.h"

static struct cmd_struct cmds[3];

static void help() {
	uart_puts("help\n");
}

static void hello() {
	uart_puts("hello\n");
}

cmd_struct cmd_help = {
	.cmd_num = CMD_HELP;
	.description = "show list of command\n";
	.func = &help;
}

cmd_struct cmd_hello = {
	.cmd_num = CMD_HELLO;
	.description = "print hello on screen\n";
	.func = &hello;
}

void shell_init(void) {
	cmds[0] = cmd_help;
	cmds[1] = cmd_hello;
}

void shell_wait(unsigned int s) {
	uart_puts("Press any key to enter shell..\n");
	while((s--) > 0) {
		char c = uart_getc();
		if(c != '\r') {
			stop = true;
		}
	}
}

#include "shell.h"
#include "uart.h"
#include "delay.h"

static cmd_struct cmds[3];

static void help() {
	uart_puts("help\n");
}

static void hello() {
	uart_puts("hello\n");
}

static void shell_run(void) {
	char c;
	uart_puts("\n# ");
	
	while(1) {
		c = uart_getc();
		uart_send(c);
	}
}

static void shell_wait(unsigned int s) {
	uart_puts("Press any key to enter shell.. %ds", s);
	char c;
	while((s--) > 0) {
		bool stop_now = uart_try_getc(&c);
		if(stop_now == true) {
			stop = stop_now;
			break;
		}
		delay(1);
		uart_puts("\rPress any key to enter shell.. %ds", s);
	}
}

cmd_struct cmd_help = {
	.cmd_num = CMD_HELP,
	.description = "show list of command\n",
	.func = help,
};

cmd_struct cmd_hello = {
	.cmd_num = CMD_HELLO,
	.description = "print hello on screen\n",
	.func = hello,
};

void shell_init(void) {
	cmds[0] = cmd_help;
	cmds[1] = cmd_hello;
	
	shell_wait(5);
	if (stop) {
		shell_run();
	} else {
		uart_puts("\nTimeout, booting default kernel...\n");
	}
}

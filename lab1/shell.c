#include "shell.h"
#include "uart.h"
#include "delay.h"

#define MAX_CMD_LEN 64

static void help() {
	uart_puts("help\n");
}

static void hello() {
	uart_puts("hello\n");
}

static const cmd_struct cmds[] = {
    {
        .cmd_num = CMD_HELP,
        .name = "help",
        .description = "show list of command\n",
        .func = help,
    },
    {
        .cmd_num = CMD_HELLO,
        .name = "hello",
        .description = "print hello on screen\n",
        .func = hello,
    },
};

static unsigned char my_strcmp(const char* str1, const char* str2) {
	while(*str1 && (*str1 == *str2)) {
		*str1++;
		*str2++;
	}
	return *(const unsigned char*)str1 - *(const unsigned char*)str2;
}

static void shell_execute(const char *cmd){
	if (my_strcmp(cmd, cmds[CMD_HELP].name) == 0) {
		cmds[CMD_HELP].func();
	} else if (my_strcmp(cmd, cmds[CMD_HELLO].name) == 0) {
		cmds[CMD_HELLO].func();
	}
}

static void shell_run(void) {
	char c;
	char cmd[MAX_CMD_LEN];
	unsigned int idx = 0;

	uart_puts("\n# ");
	
	while(1) {
		c = uart_getc();

		if (c == '\b' || c == 127) {
			if (idx > 0) {
				uart_puts("\b \b");
				idx--;
			}
		} else if(c == '\r' || c == '\n') {
			if (idx > 0) {
				uart_puts("\n");
				cmd[idx] = '\0';
				idx = 0;
				shell_execute(cmd);
			}
			uart_puts("\n# ");
		} else {
			uart_send(c);
			if ( idx >= (MAX_CMD_LEN - 1)) {
				idx = 0;
			}
			cmd[idx++] = c;
		}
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

void shell_init(void) {
	shell_wait(5);
	if (stop) {
		shell_run();
	} else {
		uart_puts("\nTimeout, booting default kernel...\n");
	}
}

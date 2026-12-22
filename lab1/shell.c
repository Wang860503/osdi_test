#include "shell.h"

#include "delay.h"
#include "uart.h"
#include "cpio.h"
#include "string.h"

#define MAX_CMD_LEN 64

static void help(const char *);
static void hello(const char *);
static void reboot(const char *);

static const cmd_struct cmds[] = {{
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
                                  {
                                      .cmd_num = CMD_REBOOT,
                                      .name = "reboot",
                                      .description = "reboot the system\n",
                                      .func = reboot,
                                  },
				  {
				      .cmd_num = CMD_LS,
				      .name = "ls",
				      .description = "show files name in rootfs\n",
				      .func = cpio_ls,
				  },
				  {
				      .cmd_num = CMD_CAT,
				      .name = "cat",
				      .description = "show the specific file content\n",
				      .func = cpio_cat,
				  }};

static void help(const char *arg) {
  if (arg && *arg != '\0') {
  	uart_puts("\n%s: does not take arguments", __func__);
	return;
  }

  uart_puts("\nAvailable commands:\n");
  for (unsigned int i = 0; i < CMD_MAX; i++) {
    uart_puts("%s - %s", cmds[i].name, cmds[i].description);
  }
}

static void hello(const char *arg) { 
	if (arg && *arg != '\0') {
    		uart_puts("\n%s: does not take arguments", __func__);
    		return;
  	}
	uart_puts("\nhello"); 
}

static void reboot(const char *arg) {
  if (arg && *arg != '\0') {
    	uart_puts("\n%s: does not take arguments", __func__);
    	return;
  }
  *((volatile unsigned int*)PM_RSTC) = PM_PASSWORD | 0x20;  // full_reset
  *((volatile unsigned int*)PM_WDOG) =
      PM_PASSWORD | 10;  // 10 ticks until reset
}

static void shell_execute(const char* cmd) {
  const char *arg = "";
  const char *p = cmd;

  while(*p != '\0') {
  	if (*p == ' ') {
		arg = ++p;
		break;
	}
	p++;
  }

  if (my_strncmp(cmd, cmds[CMD_HELP].name, 4) == 0) {
    cmds[CMD_HELP].func(arg);
  } else if (my_strncmp(cmd, cmds[CMD_HELLO].name, 5) == 0) {
    cmds[CMD_HELLO].func(arg);
  } else if (my_strncmp(cmd, cmds[CMD_REBOOT].name, 5) == 0) {
    cmds[CMD_REBOOT].func(arg);
  } else if (my_strncmp(cmd, cmds[CMD_LS].name, 2) == 0) {
    cmds[CMD_LS].func(arg);
  } else if (my_strncmp(cmd, cmds[CMD_CAT].name, 3) == 0) {
    cmds[CMD_CAT].func(arg);
  } else {
    uart_puts("\nUnknown command: %s", cmd);
  }
}

static void shell_run(void) {
  char c;
  char cmd[MAX_CMD_LEN];
  unsigned int idx = 0;

  uart_puts("\n# ");

  while (1) {
    c = uart_getc();

    if (c == '\b' || c == 127) {
      if (idx > 0) {
        uart_puts("\b \b");
        idx--;
      }
    } else if (c == '\r' || c == '\n') {
      if (idx > 0) {
        cmd[idx] = '\0';
        idx = 0;
        shell_execute(cmd);
      }
      uart_puts("\n# ");
    } else {
      uart_send(c);
      if (idx >= (MAX_CMD_LEN - 1)) {
        idx = 0;
      }
      cmd[idx++] = c;
    }
  }
}

static void shell_wait(unsigned int s) {
  uart_puts("Press any key to enter shell.. %ds", s);
  char c;
  while ((s--) > 0) {
    bool stop_now = uart_try_getc(&c);
    if (stop_now == true) {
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

#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>

static unsigned int stop = false;

#define PM_PASSWORD 0x5a000000
#define PM_RSTC 0x3F10001c
#define PM_WDOG 0x3F100024

enum cmd { CMD_HELP = 0, CMD_HELLO = 1, CMD_REBOOT = 2, CMD_MAX };

typedef struct {
  unsigned int cmd_num;
  char* name;
  char* description;
  void (*func)(void);
} cmd_struct;

void shell_init(void);

#endif

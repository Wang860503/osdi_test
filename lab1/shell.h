#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>
#include <stddef.h>

static unsigned int stop = false;

#define PM_PASSWORD 0x5a000000
#define PM_RSTC 0x3F10001c
#define PM_WDOG 0x3F100024

#define MAX_ARGS 16

enum cmd { CMD_HELP = 0, CMD_HELLO, CMD_REBOOT, CMD_LS, CMD_CAT, CMD_MAX };

typedef struct {
  unsigned int cmd_num;
  char* name;
  char* description;
  void (*func)(int argc, char *arg[]);
} cmd_struct;

void shell_init(void);

#endif

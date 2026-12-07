#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>

static unsigned int stop = false;

enum cmd {
	CMD_HELP = 0,
	CMD_HELLO = 1,
	CMD_REBOOT = 2,
	CMD_MAX
};

typedef struct {
	unsigned int cmd_num;
	char *description;
	void (*func)(void);
}cmd_struct;

void shell_init(void);
void shell_wait(unsigned int s);
void shell_exec(unsigned int cmd);

#endif

#ifndef _UART_H
#define _UART_H

#include <stdbool.h>
#include <stdarg.h>
#include <stdint.h>

void uart_init(void);
void uart_send(char c);
char uart_getc(void);
uint8_t uart_getc_raw(void);
uint32_t uart_read_u32(void);
void uart_puts(const char *s, ...);
bool uart_try_getc(char *c);

#endif

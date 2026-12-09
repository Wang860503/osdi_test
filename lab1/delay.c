#include "delay.h"

void delay(unsigned int s) {
	delay_ms(1000 * s);
}

void delay_ms(unsigned int ms) {
	unsigned long freq, start, now, target_ticks;
	asm volatile("mrs %0, cntfrq_el0" : "=r"(freq));
	if (freq == 0) {
		freq = 62500000;
	}
	target_ticks = (freq / 1000) * ms;

	asm volatile("mrs %0, cntpct_el0" : "=r"(start));
	do {
		asm volatile("mrs %0, cntpct_el0" : "=r"(now));
	}while((now - start) < target_ticks);
}

#include "uart.h"

#define PERIPHERAL_BASE	0x3F000000

// GPIO registers
#define GPFSEL1		(PERIPHERAL_BASE + 0x00200004) // GPIO Function Select 1
#define GPPUD		(PERIPHERAL_BASE + 0x00200094) // GPIO Pin Pull-up/down Enable
#define GPPUDCLK0	(PERIPHERAL_BASE + 0x0020009C) // GPIO Pin Pull-up/down enable clock 0

// Mini UART registers
#define AUX_ENABLES	(PERIPHERAL_BASE + 0x00215004) // Auxiliary enables
#define AUX_MU_IO_REG	(PERIPHERAL_BASE + 0x00215040) // Mini Uart I/O Data
#define AUX_MU_IER_REG	(PERIPHERAL_BASE + 0x00215044) // Mini Uart Interrupt Enable
#define AUX_MU_IIR_REG	(PERIPHERAL_BASE + 0x00215048) // Mini Uart Interrupt Identify
#define AUX_MU_LCR_REG	(PERIPHERAL_BASE + 0x0021504C) // Mini Uart Line Control
#define AUX_MU_MCR_REG	(PERIPHERAL_BASE + 0x00215050) // Mini Uart Modem Control
#define AUX_MU_LSR_REG  (PERIPHERAL_BASE + 0x00215054) // Mini Uart Line Status
#define AUX_MU_MSR_REG	(PERIPHERAL_BASE + 0x00215058) // Mini Uart Modem status
#define AUX_MU_SCRATCH	(PERIPHERAL_BASE + 0x0021505C) // Mini Uart scratch
#define AUX_MU_CNTL_REG	(PERIPHERAL_BASE + 0x00215060) // Mini Uart Extra Control
#define AUX_MU_STAT_REG (PERIPHERAL_BASE + 0x00215064) // Mini Uart Extra status
#define AUX_MU_BAUD_REG (PERIPHERAL_BASE + 0x00215068) // Mini Uart Baudrate

static inline void mmio_write(unsigned long reg, unsigned int val) {
	*(volatile unsigned int *)reg = val;
}

static inline unsigned int mmio_read(unsigned long reg) {
	return *(volatile unsigned int *)reg;
}

static inline void delay_cycles(int count) {
	while(--count) {
		asm volatile("nop");
	}
}

void uart_init(void) {
	unsigned int val = 0;

	val = mmio_read(GPFSEL1);
	val &= ~((7 << 12) | (7 << 15)); // bit 17-15 FSEL15, bit 14-12 FSEL14
	val |= ((2 << 12) | (2 << 15)); // bits 010 = alternate function 5
					// GPIO 14 ALT5 = TXD1
					// GPIO 15 ALT5 = RXD1
	mmio_write(GPFSEL1, val);
	mmio_write(GPPUD, 0x0); // bits 1-0 = 00 (disable pull-up/down)
	delay_cycles(150); // wait 150 cycles , the required set-up time for the control signal
	val &= ((1 << 14) | (1 << 15)); // 1 = Assert clock on line(n), n = (0..31)
	mmio_write(GPPUDCLK0, val);
	delay_cycles(150);	// required hold time for the control signal
	mmio_write(GPPUDCLK0, 0);

	// Mini Uart initialization	
	mmio_write(AUX_ENABLES, 1); 	// 1. enable Mini UART
	mmio_write(AUX_MU_CNTL_REG, 0); // 2. disable TX and RX between setting
	mmio_write(AUX_MU_IER_REG, 0);	// 3. disabled interrupt
	mmio_write(AUX_MU_LCR_REG, 3); 	// 4. 11:the UART works in 8-bit mode
	mmio_write(AUX_MU_MCR_REG, 0);	// 5. disable auto flow control
	mmio_write(AUX_MU_BAUD_REG, 270); // 6. 250MHz / (8 * (270 + 1)) ≈ 115200 bps
	mmio_write(AUX_MU_IIR_REG, 6); // 7. Writing with bit 1 set will clear the receive FIFO
				       //    Writing with bit 2 set will clear the transmit FIFO
	mmio_write(AUX_MU_CNTL_REG, 3); // 8. 0 bit : Receiver enable
					//    1 bit : Transmitter enable
}

void uart_send(char c) {
	// waiting for LSR bit 5 (transmit FIFO is full)
	while(!(mmio_read(AUX_MU_LSR_REG) & 0x20)) {
		asm volatile("nop");
	}
	mmio_write(AUX_MU_IO_REG, (unsigned int)c);
}

char uart_getc(void) {
	// waiting for LSR bit 0 (Data ready)
	while(!(mmio_read(AUX_MU_LSR_REG) & 0x01)) {
		asm volatile("nop");
	}
	// 31:8 reserved
	return (char)(mmio_read(AUX_MU_IO_REG) & 0xFF);
}

uint8_t uart_getc_raw(void) {
	// waiting for LSR bit 0 (Data ready)
	while(!(mmio_read(AUX_MU_LSR_REG) & 0x01)) {
		asm volatile("nop");
	}
	// 31:8 reserved
	return (uint8_t)(mmio_read(AUX_MU_IO_REG) & 0xFF);
}

void uart_puts(const char *s, ...) {
	va_list args;
	va_start(args, s);

	char ch;
	while (ch = *(s++)) {
		if (ch != '%') {
			uart_send(ch);
			continue;
		} 
		
		ch = *(s++);
		if (ch == '\0') {
			break;
		}

		
		switch (ch) {
			case 'd':
				int num = va_arg(args, int);
				unsigned int pos_num;
				if(num < 0) {
					uart_send('-');
					pos_num = -(unsigned int)num;
				} else {
					pos_num = (unsigned int)num;
				}
				
				char buf[12];
				int i = 0;
				do {
					buf[i++] = '0' + (pos_num % 10);
					pos_num /= 10;
				} while (pos_num > 0);

				while(i > 0) {
					uart_send(buf[--i]);
				}
				break;
			case 's':
				const char *str = va_arg(args, const char *);
				if(str) {
					while(*str) {
						uart_send(*str++);
					}	
				}
				break;
			default:
				uart_send(ch);
				break;
		};
	}

	va_end(args);
}

bool uart_try_getc(char *c) {
	if(mmio_read(AUX_MU_LSR_REG) & 0x01) {
		*c = (char)(mmio_read(AUX_MU_IO_REG) && 0xFF);
		return true;
	}
	return false;
}

uint32_t uart_read_u32(void) {
	uint32_t val = 0;
	val |= (uint32_t)uart_getc_raw();
	val |= (uint32_t)uart_getc_raw() << 8;
	val |= (uint32_t)uart_getc_raw() << 16;
	val |= (uint32_t)uart_getc_raw() << 24;
	return val;
}

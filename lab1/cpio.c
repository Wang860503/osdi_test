#include "cpio.h"
#include "uart.h"
#include "string.h"

#define ALIGN_UP(val, align) (((val) + ((align) - 1)) & ~((align) -1))

static uint32_t align4(uint32_t value) {
	value += 3U;
	value &= ~3U;
	return value;
}

static char* get_content(const char* file_name) {

}

void cpio_ls(const char *arg) {
	if (arg && *arg != '\0') {
    		uart_puts("\n%s: does not take arguments", __func__);
    		return;
  	}

	const cpio_newc_header *cpio_file = (const cpio_newc_header *)QEMU_CPIO_BASE;
	for(;;) {
		if (my_strncmp(cpio_file->c_magic, CPIO_MAGIC, 6) != 0) {
			uart_puts("\nInvalid Magic\n");
			return;
		}

		const char *file_name = (const char *)cpio_file + sizeof(cpio_newc_header);
		if (my_strcmp(file_name, CPIO_END) == 0) {
			break;
		}
		
		if (my_strcmp(file_name, ".") != 0) {
			uart_puts("\n%s", file_name);
		}
		
		unsigned int name_size = ALIGN_UP((uint32_t)sizeof(cpio_newc_header) + hex_to_u32(cpio_file->c_namesize,8), 4);
		unsigned int file_size = ALIGN_UP(hex_to_u32(cpio_file->c_filesize, 8), 4);
		cpio_file = (const cpio_newc_header *)((const char *)cpio_file + name_size + file_size);
	}	
}

void cpio_cat(const char *arg) {
	if (!arg || *arg == '\0') {
		uart_puts("\n%s: please input file name!", __func__);
		return;
	}	
}

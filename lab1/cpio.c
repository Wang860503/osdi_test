#include "cpio.h"
#include "uart.h"
#include "string.h"

#define ALIGN_UP(val, align) (((val) + ((align) - 1)) & ~((align) -1))

static uint32_t align4(uint32_t value) {
	value += 3U;
	value &= ~3U;
	return value;
}

static const char *strip_dot_slash(const char *s) {
	if(s[0] == '.' && s[1] == '/') {
		return s+2;
	}
	return s;
}

static uint32_t hash_str(const char *s) {
	uint32_t hash = 5381U;
	unsigned char c;
	while ((c = (unsigned char)*s++) != '\0') {
		hash = ((hash << 5) + hash) + c;
	}
	return hash;
}

void cpio_init() {
	file_count = 0;
	for(uint32_t i = 0; i < HASH_SIZE; i++) {
		hash_buckets[i] = NULL;
	}	

	const cpio_newc_header *hdr = (const cpio_newc_header *)QEMU_CPIO_BASE;

	for (;;) {
		if (my_strncmp(hdr->c_magic, CPIO_MAGIC, 6) != 0) {
			uart_puts("\nInvalid Magic");
			return ;
		}

		const char *raw_name = (const char *)hdr + sizeof(cpio_newc_header);
		if (my_strcmp(raw_name, CPIO_END) == 0) {
			break;
		}

		uint32_t raw_file_size = hex_to_u32(hdr->c_filesize, 8);
		uint32_t name_total = align4((uint32_t)sizeof(cpio_newc_header) + hex_to_u32(hdr->c_namesize, 8));
		const char *data = (const char *)hdr + name_total;

		if (my_strcmp(raw_name, ".") != 0) {
			if (file_count >= MAX_CPIO_FILES) {
				uart_puts("\nfile pool full");
				break;
			}	

			const char *clean_name = strip_dot_slash(raw_name);
			uint32_t h = hash_str(clean_name);
			uint32_t idx = h & (HASH_SIZE - 1U);

			struct cpio_file *node = &file_pool[file_count++];
			node->file_name = clean_name;
			node->content = data;
			node->content_size = raw_file_size;
			node->name_hash = h;

			node->next = hash_buckets[idx];
			hash_buckets[idx] = node;
		}

		hdr = (const cpio_newc_header *)(data + ALIGN_UP(raw_file_size, 4));
	}
}

void cpio_ls(int argc, char *argv[]) {
	if (argc > 1) {
    		uart_puts("\n%s: does not take arguments", __func__);
    		return;
  	}
	for(uint32_t i = 0; i < file_count; i++) {
		uart_puts("\n%s", file_pool[i].file_name);
	}
}

void cpio_cat(int argc, char *argv[]) {
	if (argc == 1) {
		uart_puts("\n%s: please input file name!", __func__);
		return;
	}	

	for (uint32_t i = 1; i < argc; i++) {
		const char *target = strip_dot_slash(argv[i]);
		uint32_t h = hash_str(target);
		uint32_t idx = h & (HASH_SIZE - 1U);
		bool found = false;
		
		for (const struct cpio_file *node = hash_buckets[idx];
				node != NULL; node = node->next) {
			if (node->name_hash == h && my_strcmp(node->file_name, target) == 0) {
				uart_puts("\n");
				for(uint32_t j = 0; j < node->content_size; j++) {
					uart_send(node->content[j]);
				}
				found = true;
				break;
			}
		}

		if(!found) {
			uart_puts("\ncat: %s not found!", argv[i]);
		}
	}
}

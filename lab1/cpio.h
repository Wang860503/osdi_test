#ifndef CPIO_H
#define CPIO_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define QEMU_CPIO_BASE 0x8000000

#define CPIO_MAGIC "070701"
#define CPIO_END "TRAILER!!!"

#define MAX_CPIO_FILES 64
#define HASH_SIZE 64U

static uint32_t file_count = 0;

struct cpio_newc_header {
	char c_magic[6]; 
	char c_ino[8];	   
	char c_mode[8];
	char c_uid[8];
	char c_gid[8];
	char c_nlink[8];
	char c_mtime[8];
	char c_filesize[8];
	char c_devmajor[8];
	char c_devminor[8];
	char c_rdevmajor[8];
	char c_rdevminor[8];
	char c_namesize[8];
	char c_check[8];
}__attribute__((packed));

struct cpio_file {
	const char *file_name;
	const char *content;
	struct cpio_file *next;
	uint32_t content_size;
	uint32_t name_hash;
};

static struct cpio_file file_pool[MAX_CPIO_FILES];
static struct cpio_file *hash_buckets[HASH_SIZE];

typedef struct cpio_newc_header cpio_newc_header;

void cpio_init(void);
void cpio_ls(int, char**);
void cpio_cat(int, char**);

#endif

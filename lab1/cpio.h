#ifndef CPIO_H
#define CPIO_H

#include <stdbool.h>

#define QEMU_CPIO_BASE 0x8000000

#define CPIO_MAGIC "070701"
#define CPIO_END "TRAILER!!!"

static bool cpio_init = false;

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

typedef struct cpio_newc_header cpio_newc_header;

void cpio_ls(const char*);
void cpio_cat(const char*);

#endif

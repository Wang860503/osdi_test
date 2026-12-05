SECTIONS
{
	. = 0x80000;

	.text : {
	        KEEP(*(.text.boot))	
		*(.text*) 
	}

	.rodata : {
		*(.rodata*)
	}

	.data : {
		*(.data*)
	}
	
	. = ALIGN(8);

	__bss_start = .;
	.bss (NOLOAD) : {
		*(.bss*)
		*(COMMON)
	}
	. = ALIGN(8);
	__bss_end = .;
}

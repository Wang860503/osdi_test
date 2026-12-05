.section ".text.boot"
.global _start

_start:
	// read core num, only core 0 running
	mrs	x0, mpidr_el1
	and	x0, x0, #0xff
	cbz 	x0, master

proc_hang:
	wfe
	b	proc_hang

master:
	// set sp to 0x80000, grow down
	ldr	x0, =_start
	mov	sp, x0
	// clear 0 between __bss_start and __bss_end
	ldr	x0, =__bss_start
	ldr	x1, =__bss_end
bss_loop:
	cmp	x0, x1
	b.hs	bss_done
	str	xzr, [x0], #8
	b	bss_loop
bss_done:
	// goto C entry point
	bl	main
	b	proc_hang


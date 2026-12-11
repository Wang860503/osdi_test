.section ".text.boot"
.global _start

_start:
	mov x19, x0
	mrs x1, mpidr_el1
	and x1, x1, #0xff
	cbz x1, master

hang:
	wfe
	b hang

master:
	adr x1, _start
	ldr x2, =_start
	cmp x1, x2
	b.eq clear_bss

	ldr x3 ,=__bss_start
	sub x3, x3, x2
reloc_loop:
	cbz x3, reloc_done
	ldr x4, [x1], #8
	str x4, [x2], #8
	sub x3, x3, #8
	b reloc_loop

reloc_done:
	ldr x2, =clear_bss
	br x2

clear_bss:
	ldr x1, =_start
	mov sp, x1
	ldr x1, =__bss_start
	ldr x2, =__bss_end
bss_loop:
	cmp x1, x2
	b.hs run_main
	str xzr, [x1], #8
	b bss_loop

run_main:
	mov x0, x19
	bl main
	b hang

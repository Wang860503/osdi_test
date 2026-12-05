# Initialize rpi3 after booted by bootloader
```
ubuntu@kernel-dev:~/pi3$ qemu-system-aarch64 -M raspi3ap -kernel kernel.img -display none -d in_asm
----------------
IN: 
0x00000300:  
OBJD-T: 051b80d2a60038d5c60440925f2003d5a47866f8c4ffffb4

----------------
IN: 
0x0000030c:  
OBJD-T: 5f2003d5a47866f8c4ffffb4

----------------
IN: 
0x00000000:  
OBJD-T: c0000058e1031faae2031faae3031faa8400005880001fd6

----------------
IN: 
0x00080000:  
OBJD-T: a00038d5001c4092600000b4

----------------
IN: 
0x00080014:  
OBJD-T: 600100581f00009160010058810100581f0001eb62000054

----------------
IN: 
0x00080034:  
OBJD-T: 09000094

----------------
IN: 
0x00080058:  
OBJD-T: 1f2003d5c0035fd6

----------------
IN: 
0x00080038:  
OBJD-T: f5ffff17

----------------
IN: 
0x0008000c:  
OBJD-T: 5f2003d5ffffff17

^Cqemu-system-aarch64: terminating on signal 2
ubuntu@kernel-dev:~/pi3$ aarch64-linux-gnu-objdump -d kernel.elf 

kernel.elf:     file format elf64-littleaarch64


Disassembly of section .text:

0000000000080000 <_start>:
   80000:	d53800a0 	mrs	x0, mpidr_el1
   80004:	92401c00 	and	x0, x0, #0xff
   80008:	b4000060 	cbz	x0, 80014 <master>

000000000008000c <proc_hang>:
   8000c:	d503205f 	wfe
   80010:	17ffffff 	b	8000c <proc_hang>

0000000000080014 <master>:
   80014:	58000160 	ldr	x0, 80040 <bss_done+0xc>
   80018:	9100001f 	mov	sp, x0
   8001c:	58000160 	ldr	x0, 80048 <bss_done+0x14>
   80020:	58000181 	ldr	x1, 80050 <bss_done+0x1c>

0000000000080024 <bss_loop>:
   80024:	eb01001f 	cmp	x0, x1
   80028:	54000062 	b.cs	80034 <bss_done>  // b.hs, b.nlast
   8002c:	f800841f 	str	xzr, [x0], #8
   80030:	17fffffd 	b	80024 <bss_loop>

0000000000080034 <bss_done>:
   80034:	94000009 	bl	80058 <main>
   80038:	17fffff5 	b	8000c <proc_hang>
   8003c:	00000000 	udf	#0
   80040:	00080000 	.word	0x00080000
   80044:	00000000 	.word	0x00000000
   80048:	00080088 	.word	0x00080088
   8004c:	00000000 	.word	0x00000000
   80050:	00080088 	.word	0x00080088
   80054:	00000000 	.word	0x00000000

0000000000080058 <main>:
   80058:	d503201f 	nop
   8005c:	d65f03c0 	ret

```

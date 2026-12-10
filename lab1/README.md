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

# Mini UART Initilation
```
ubuntu@kernel-dev:~/pi3$ make run 
qemu-system-aarch64 -M raspi3ap -kernel kernel.img -display none -d in_asm -serial null -serial stdio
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
OBJD-T: fd7bbea9fd0300912d000094

----------------
IN: 
0x00080114:  
OBJD-T: fd7bbea9fd030091ff1f00b9800080d200e4a7f2e7ffff97

----------------
IN: 
0x000800c4:  
OBJD-T: ff4300d1e00700f9e00740f9000040b9ff430091c0035fd6

----------------
IN: 
0x000800d0:  
OBJD-T: 000040b9

----------------
IN: 
0x000800d4:  
OBJD-T: ff430091c0035fd6

----------------
IN: 
0x0008012c:  
OBJD-T: e01f00b9e01f40b900640e12e01f00b9e11f40b9000084522000a0722000002a
OBJD-T: e01f00b9e11f40b9800080d200e4a7f2d1ffff97

----------------
IN: 
0x000800a0:  
OBJD-T: ff4300d1e00700f9e10700b9e00740f9e10740b9010000b91f2003d5ff430091
OBJD-T: c0035fd6

----------------
IN: 
0x000800b4:  
OBJD-T: 010000b9

----------------
IN: 
0x000800b8:  
OBJD-T: 1f2003d5ff430091c0035fd6

----------------
IN: 
0x00080160:  
OBJD-T: 01008052801280d200e4a7f2cdffff97

----------------
IN: 
0x00080170:  
OBJD-T: c0128052daffff97

----------------
IN: 
0x000800dc:  
OBJD-T: ff4300d1e00f00b902000014

----------------
IN: 
0x000800ec:  
OBJD-T: e00f40b900040051e00f00b9e00f40b91f00007141ffff54

----------------
IN: 
0x000800e8:  
OBJD-T: 1f2003d5e00f40b900040051e00f00b9e00f40b91f00007141ffff54

----------------
IN: 
0x00080104:  
OBJD-T: 1f2003d51f2003d5ff430091c0035fd6

----------------
IN: 
0x00080178:  
OBJD-T: e01f40b900041212e01f00b9e11f40b9801380d200e4a7f2c4ffff97

----------------
IN: 
0x00080194:  
OBJD-T: c0128052d1ffff97

----------------
IN: 
0x0008019c:  
OBJD-T: 01008052801380d200e4a7f2beffff97

----------------
IN: 
0x000801ac:  
OBJD-T: 2100805280008ad220e4a7f2baffff97

----------------
IN: 
0x000801bc:  
OBJD-T: 01008052000c8ad220e4a7f2b6ffff97

----------------
IN: 
0x000801cc:  
OBJD-T: 0100805280088ad220e4a7f2b2ffff97

----------------
IN: 
0x000801dc:  
OBJD-T: 6100805280098ad220e4a7f2aeffff97

----------------
IN: 
0x000801ec:  
OBJD-T: 01008052000a8ad220e4a7f2aaffff97

----------------
IN: 
0x000801fc:  
OBJD-T: c1218052000d8ad220e4a7f2a6ffff97

----------------
IN: 
0x0008020c:  
OBJD-T: c100805200098ad220e4a7f2a2ffff97

----------------
IN: 
0x0008021c:  
OBJD-T: 61008052000c8ad220e4a7f29effff97

----------------
IN: 
0x0008022c:  
OBJD-T: 1f2003d5fd7bc2a8c0035fd6

----------------
IN: 
0x00080064:  
OBJD-T: 0000009000800c9196000094

----------------
IN: 
0x000802c4:  
OBJD-T: fd7bbea9fd030091e00f00f90c000014

----------------
IN: 
0x00080300:  
OBJD-T: e00f40f9000040391f00007141feff54

----------------
IN: 
0x000802d4:  
OBJD-T: e00f40f9000040391f28007161000054

----------------
IN: 
0x000802ec:  
OBJD-T: e00f40f901040091e10f00f900004039cfffff97

----------------
IN: 
0x00080238:  
OBJD-T: fd7bbea9fd030091e07f003902000014

----------------
IN: 
0x0008024c:  
OBJD-T: 800a8ad220e4a7f29cffff97

----------------
IN: 
0x00080258:  
OBJD-T: 00001b121f00007140ffff54

----------------
IN: 
0x00080264:  
OBJD-T: e07f4039e103002a00088ad220e4a7f28bffff97

h----------------
IN: 
0x00080278:  
OBJD-T: 1f2003d5fd7bc2a8c0035fd6

ello, Mini uart----------------
IN: 
0x000802e4:  
OBJD-T: a0018052d4ffff97


----------------
IN: 
0x00080310:  
OBJD-T: 1f2003d51f2003d5fd7bc2a8c0035fd6

----------------
IN: 
0x00080070:  
OBJD-T: 85000094

----------------
IN: 
0x00080284:  
OBJD-T: fd7bbfa9fd03009102000014

----------------
IN: 
0x00080294:  
OBJD-T: 800a8ad220e4a7f28affff97

----------------
IN: 
0x000802a0:  
OBJD-T: 000000121f00007140ffff54

----------------
IN: 
0x00080290:  
OBJD-T: 1f2003d5800a8ad220e4a7f28affff97
```

# Simple Shell
## help
```
hello, Mini uart
Press any key to enter shell.. 4s
# help
Available commands:
help - show list of command
hello - print hello on screen
reboot - reboot the system

#
```

## hello
```
# hello
hello
```

## reboot
```
# reboothello, Mini uart
Press any key to enter shell.. 3s
#
```
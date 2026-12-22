# UART Bootloader
## QEMU
```
ubuntu@kernel-dev:~/pi3/osdi_test/lab2$ make run
char device redirected to /dev/pts/3 (label serial1)

```

## Using python script to load kernel.img
```
ubuntu@kernel-dev:~/pi3/osdi_test/lab2$ python3 load_kernel.py /dev/pts/3 ../lab1/kernel.img 
Sending ../lab1/kernel.img (3600 bytes, checksum=0x0004dc89) to /dev/pts/3
Transfer complete. Interactive console ready (Ctrl+] to exit):

Image loaded(3600 bytes). Jumping to 0x80000...
hello, Mini uart
Press any key to enter shell.. 3s
# hello
hello
# 

```
# CPIO 
## ls
```
ubuntu@kernel-dev:~/pi3/osdi_test/lab2$ python3 load_kernel.py /dev/pts/3 ../lab1/kernel.img 
Sending ../lab1/kernel.img (4672 bytes, checksum=0x000613a7) to /dev/pts/3
Transfer complete. Interactive console ready (Ctrl+] to exit):

Image loaded(4672 bytes). Jumping to 0x80000...
hello, Mini uart
Press any key to enter shell.. 4s
# ls
hello
help
# 

```
## cat
```
ubuntu@kernel-dev:~/pi3/osdi_test/lab2$ python3 load_kernel.py /dev/pts/3 ../lab1/kernel.img 
Sending ../lab1/kernel.img (6272 bytes, checksum=0x000840b1) to /dev/pts/3
Transfer complete. Interactive console ready (Ctrl+] to exit):

Image loaded(6272 bytes). Jumping to 0x80000...
hello, Mini uart
Press any key to enter shell.. 4s
# cat hello
hello

# 
Unknown command: 
# cat hello cat
hello

cat: cat not found!
# ls           
hello
help
# cat help
help

# 
```

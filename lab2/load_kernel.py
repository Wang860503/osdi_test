#!/usr/bin/env python3

import os
import select
import struct
import sys
import termios
import time
import tty

def send_kernel(tty_path, img_path):
    with open(img_path, "rb") as f:
        data = f.read()

    size = len(data)
    checksum = sum(data) & 0xffffffff
    header = struct.pack("<4sII", b"BOOT", size, checksum)

    print(f"Sending {img_path} ({size} bytes, checksum={checksum:#010x}) to {tty_path}")

    tty_fd = os.open(tty_path, os.O_RDWR | os.O_NOCTTY)
    try:
        os.write(tty_fd, header)
        chunk_size = 1024
        for offset in range(0, size, chunk_size):
            os.write(tty_fd, data[offset:offset + chunk_size])
            time.sleep(0.005)

        print("Transfer complete. Interactive console ready (Ctrl+] to exit):\r\n")

        stdin_fd = sys.stdin.fileno()
        is_tty = sys.stdin.isatty()
        old_settings = termios.tcgetattr(stdin_fd) if is_tty else None

        try:
            if is_tty:
                tty.setraw(stdin_fd)

            while True:
                rlist, _, _ = select.select([stdin_fd, tty_fd], [], [])
                if stdin_fd in rlist:
                    user_input = os.read(stdin_fd, 64)
                    if not user_input or b"\x1d" in user_input:  # Ctrl+] 離開
                        break
                    os.write(tty_fd, user_input)

                if tty_fd in rlist:
                    dev_output = os.read(tty_fd, 256)
                    if not dev_output:
                        break
                    dev_output = dev_output.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
                    os.write(sys.stdout.fileno(), dev_output)
        finally:
            if old_settings is not None:
                termios.tcsetattr(stdin_fd, termios.TCSADRAIN, old_settings)
            print("\r\nConsole closed.")
    finally:
        os.close(tty_fd)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <tty_device> <kernel.img>")
        sys.exit(1)
    send_kernel(sys.argv[1], sys.argv[2])

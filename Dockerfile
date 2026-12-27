FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    nasm gcc make xorriso grub-pc-bin qemu-system-x86 mtools gdb \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
CMD ["make"]

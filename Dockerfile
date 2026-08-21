FROM ubuntu:22.04

RUN apt update && apt install -y \
    nasm \
    gcc \
    make \
    xorriso \
    grub-pc-bin \
    qemu-system-x86 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

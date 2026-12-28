# Omega-OS


Omega is a preemptively scheduled, microkernel operating system for microcontrollers
It took inspiration from Minix 3. It is designed to be modular, performative, and easily ported to a new platforms

## Supported Platforms
* RP2040 (pi pico)

## Boot Sequence (overview)
The kernel initializes all kernel subsystems, and then looks for and loads init from the **superblock**

The superblock contains **init** and foundational drivers for loading additional drivers and the shell from the SD card fat32 file system

## Kernel
The only responsibilities for the kernel post-boot are to schedule and create processes, allocate memory and gpio pins, pass messages to processes, and process kernel calls


## Inter-Process Communication
Processes will use **messages**, **notifications**, and **receive** to communicate to other processes very similar to the Minix 3 methods

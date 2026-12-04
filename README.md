# <KernelName>

A 64-bit x86_64 operating system kernel written from scratch in C and assembly, booted with the [Limine](https://github.com/Limine-Bootloader/Limine) bootloader and tested in QEMU.

Built as my **PFE (Projet de Fin d'Études)** for the **BTS Systèmes et Réseaux Informatiques (SRI)**, December 2026 – June 2027.

> **Status: work in progress.** The roadmap below shows what is done and what is planned. Features marked unchecked are not implemented yet.

## Goals

- Understand how an operating system works by building the core pieces myself: boot, interrupts, memory management, scheduling, and user space.
- Document every design choice (architecture, memory map, scheduler, syscall flow) in the written PFE report.
- Finish with a working system: an interactive shell, a preemptive scheduler, an initial RAM disk, and a program running in Ring 3.

## Planned features

| Area | Features |
|---|---|
| Boot and console | Limine boot, serial output, framebuffer text console, `kprintf` |
| CPU | Own 64-bit GDT and TSS, IDT with 256 entries, exception handling with a kernel panic screen |
| Drivers | 8259 PIC, PS/2 keyboard, PIT timer (100 Hz) |
| Memory | Physical memory manager (bitmap), 4-level paging, kernel heap (`kmalloc`, `kfree`, `krealloc`) |
| Multitasking | Round-robin preemptive scheduler, spinlocks, context switching |
| Shell | `help`, `meminfo`, `ps`, `uptime`, `clear`, `crash` |
| User space | USTAR initrd, ELF64 loader, `syscall`/`sysretq` interface, Ring 3 programs |

## Roadmap

- [x] **v0.1-serial**: toolchain, linker script, Makefile, serial output
- [ ] **v0.2-console** (Dec 2026): bitmap font, framebuffer console, string library, `kprintf`
- [ ] **v0.3-interrupts** (Jan 2027): GDT, IDT, panic handler, PIC, PS/2 keyboard
- [ ] **v0.4-memory** (Feb 2027): PMM, VMM (4-level paging), kernel heap
- [ ] **v0.5-april-prototype** (Mar – Apr 2027): PIT, spinlocks, scheduler, interactive shell
- [ ] **v1.0-pfe-release** (May 2027): initrd, ELF loader, system calls, Ring 3 user programs
- [ ] **Final deliverables** (Jun 2027): tests and benchmarks, PFE report, live demo

## Requirements

- An x86_64 cross-compiler toolchain (`x86_64-elf-gcc` and binutils)
- `make`
- `qemu-system-x86_64`
- `xorriso`
- [Limine](https://github.com/Limine-Bootloader/Limine) (use the documentation matching the version you install)

## Build and run

```sh
# Clone the repository
git clone https://github.com/Over0010/kernel_project.git
cd kernel_project/

# Build the kernel and bootable image
make

# Run in QEMU
make run
```

Serial output from the kernel is shown in the terminal that launches QEMU.

## Project structure

Planned layout (files are added as each phase is completed):

```
.
├── Makefile
├── linker.ld
├── limine.conf
├── src/
│   ├── io.h
│   ├── serial.h / serial.c
│   ├── core/       # string, kprintf, panic
│   ├── cpu/        # GDT, IDT, ISR stubs, syscalls
│   ├── drivers/    # framebuffer, font, PIC, PIT, keyboard
│   ├── mm/         # PMM, VMM, heap
│   ├── sched/      # tasks, context switch, spinlocks
│   ├── fs/         # initrd (USTAR), ELF loader
│   └── shell/      # interactive shell
├── user/           # Ring 3 programs (e.g. hello.c)
└── initrd/         # files packaged into initrd.tar
```

## Shell commands (planned)

| Command | Description |
|---|---|
| `help` | List available commands |
| `meminfo` | Show total, used and free physical frames |
| `ps` | List running kernel tasks and their PIDs |
| `uptime` | Show time elapsed since boot |
| `clear` | Clear the screen |
| `crash` | Trigger a page fault to demonstrate the panic handler |
| `ls`, `cat` | List and read files from the initrd |

## Documentation and references

- [OSDev Wiki](https://wiki.osdev.org)
- [Limine documentation](https://github.com/Limine-Bootloader/Limine)
- [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/)
- Intel® 64 and IA-32 Architectures Software Developer's Manual (Volume 3)

## Author

**Mohamed Walid Idrissi**, BTS SRI student.

## License

Add a license before publishing (for example MIT) and state it here.

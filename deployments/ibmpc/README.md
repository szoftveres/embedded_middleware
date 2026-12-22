## IBM-PC operating system

Bootable operating system, serving as a *small platform* reference build for [this Middleware](../../os).

![photo12](photo12.jpg)

### Run

[1.44 Mbyte disk image](./diskimg/disk144.img), `qemu-system-i386 -fda disk144.img -boot a`
Then type `help` for available commands.


### Description

The OS uses a 512 kB section of the disk (using a [small file system](../../os/fatsmall_fs.c)) for permanent storage, under *drive letter* "A" (implementing a proper FAT12 would have been better, but it's also more work than what this project was aiming for). Also, a 16kB *RAM drive* (using the [same file system](../../os/fatsmall_fs.c)) is placed in an the adjacent memory segment, and it's accessible under *drive letter* "M". Its content get wiped out at each reboot.

The build results in a position-independent binary, packaged into a 64kByte file, which the boot sector loader finds on the boot disk, loads into the memory and runs. The boot sector loader source code is under [diskimg/bootsector](./diskimg/bootsector).

The memory model is *small*, i.e. everything (text, bss, data, heap, stack) fits into a single 64 kByte page (cs == ss == ds). This is not a technically necessary restriction, just simplifies the design as long as space is not an issue.

```
+----------+ - - - - - -
|  .text   |   0x0800
|  .data   |
|  .bss    |
|  brk__   |
|  heap    |
|  stack   |
+----------+ - - - - - -
|          |   0x1800
|  16 kB   |
| RAM drive|
|          |
+----------+ - - - - - -
```

The build doesn't use standard libraries, and is entirely freestanding/standalone; consequently, everything ([`malloc`/`free`](malloc.c), [`vsprintf`/`memcpy`](strlib.c), [assembly startup code](asmstart.S), [linker script](ls.ld), etc..) is written from scratch. Because the build is fully self-contained, the project can be built using any available gcc-ia16 toolchain that is able to compile and link source code into 8086 machine code binary (e.g. [tkchia/gcc-ia16](https://github.com/tkchia/gcc-ia16)).

![photo22](photo22.jpg)

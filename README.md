# Nova OS

Nova OS is a small x86 Multiboot research kernel, not a Linux distribution and
not a complete desktop operating system. The kernel is freestanding C and
assembly; GRUB is used only to load it. At boot it prints the CPU brand string
from CPUID and the approximate RAM value reported by the Multiboot loader.

This is deliberately a first bootable milestone. It does not include a
graphical desktop, GPU or other device drivers, live usage monitors, a browser,
Windows application execution, networking, or local AI. A browser-based UI
cannot directly access physical hardware or safely execute arbitrary Windows
binaries; those features require substantial OS and security work beyond this
prototype.

## Build

On Debian/Ubuntu, install the toolchain and ISO utilities:

```sh
sudo apt-get update
sudo apt-get install build-essential gcc-multilib grub-pc-bin grub-common xorriso
```

Then build and check the bootable ISO:

```sh
make clean all
```

The output is `build/nova-os.iso`. Boot it in a VM such as QEMU or on compatible
x86 hardware. The GitHub Actions workflow builds the ISO on pushes, pull
requests, and manual runs, then publishes it as the `nova-os-iso` workflow
artifact. It does not create repositories or push code.

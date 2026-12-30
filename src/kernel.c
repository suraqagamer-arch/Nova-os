#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002u
#define MULTIBOOT_INFO_MEMORY (1u << 0)
#define VGA_WIDTH 80u
#define VGA_HEIGHT 25u
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
#define VGA_COLOR 0x0Fu

typedef struct {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
} multiboot_info_t;

static size_t cursor;

static void put_char(char c)
{
    if (c == '\n') {
        cursor = ((cursor / VGA_WIDTH) + 1u) * VGA_WIDTH;
        return;
    }

    if (cursor >= VGA_WIDTH * VGA_HEIGHT) {
        cursor = 0;
    }
    VGA_MEMORY[cursor++] = (uint16_t)((VGA_COLOR << 8) | (uint8_t)c);
}

static void write(const char *text)
{
    while (*text != '\0') {
        put_char(*text++);
    }
}

static void write_u32(uint32_t value)
{
    char digits[10];
    size_t count = 0;

    if (value == 0) {
        put_char('0');
        return;
    }

    while (value > 0) {
        digits[count++] = (char)('0' + (value % 10u));
        value /= 10u;
    }
    while (count > 0) {
        put_char(digits[--count]);
    }
}

static void cpuid(uint32_t leaf, uint32_t subleaf,
                  uint32_t *eax, uint32_t *ebx,
                  uint32_t *ecx, uint32_t *edx)
{
    __asm__ volatile("cpuid"
                     : "=a"(*eax), "=b"(*ebx), "=c"(*ecx), "=d"(*edx)
                     : "a"(leaf), "c"(subleaf));
}

static void show_cpu_name(void)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    char name[49];

    cpuid(0x80000000u, 0, &eax, &ebx, &ecx, &edx);
    if (eax < 0x80000004u) {
        write("CPU: x86-compatible processor (brand string unavailable)\n");
        return;
    }

    for (uint32_t leaf = 0x80000002u; leaf <= 0x80000004u; ++leaf) {
        uint32_t words[4];
        cpuid(leaf, 0, &words[0], &words[1], &words[2], &words[3]);
        for (size_t word = 0; word < 4; ++word) {
            for (size_t byte = 0; byte < 4; ++byte) {
                name[(leaf - 0x80000002u) * 16u + word * 4u + byte] =
                    (char)(words[word] >> (byte * 8u));
            }
        }
    }
    name[48] = '\0';

    write("CPU: ");
    write(name);
    put_char('\n');
}

void kernel_main(uint32_t boot_magic, uint32_t info_address)
{
    cursor = 0;
    write("Nova OS - bare-metal research prototype\n");
    write("---------------------------------------\n");

    if (boot_magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        write("Boot error: unexpected Multiboot signature.\n");
        return;
    }

    show_cpu_name();

    const multiboot_info_t *info =
        (const multiboot_info_t *)(uintptr_t)info_address;
    if ((info->flags & MULTIBOOT_INFO_MEMORY) != 0u) {
        uint32_t memory_mib = (info->mem_upper / 1024u) + 1u;
        write("Reported RAM: approximately ");
        write_u32(memory_mib);
        write(" MiB\n");
    } else {
        write("Reported RAM: unavailable from bootloader\n");
    }

    write("\nThis prototype has no desktop, drivers, network, or userspace.\n");
    write("CPU and RAM values are boot-time information, not live monitors.\n");

    for (;;) {
        __asm__ volatile("hlt");
    }
}

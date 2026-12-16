
OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS
{
    . = ORIGIN(RAM);

    /* Program code */
    .text :
    {
        KEEP(*(.text.init))
        *(.text*)
    } > RAM

    /* Read-only data */
    .rodata :
    {
        *(.rodata*)
        *(.srodata*)
    } > RAM

    /* Initialized data */
    .data :
    {
        *(.data*)
    } > RAM

    /* Small data section */
    .sdata :
    {
        __global_pointer$ = . + 0x800;
        *(.sdata*)
        *(.sdata.*)
    } > RAM

    /* Zero-initialized data */
    .bss :
    {
        __bss_start = .;

        *(.sbss*)
        *(.sbss.*)
        *(.bss*)
        *(.bss.*)
        *(COMMON)

        __bss_end = .;
    } > RAM

    /* Stack grows downward from the end of RAM */
    . = ALIGN(16);
    _stack_top = ORIGIN(RAM) + LENGTH(RAM);
}

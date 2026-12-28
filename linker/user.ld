/* linker/user.ld - Standalone PIC/PIE User Process Linker Script */

ENTRY(main)

PHDRS
{
    load PT_LOAD FLAGS(7); /* PF_R | PF_W | PF_X - Single contiguous RAM block */
}

SECTIONS
{
    . = 0x00000000;

    /* Satisfy pico_check_linker_script without warning: KEEP(*(.stack*)) KEEP(*(.heap*)) */
    /DISCARD/ : {
        *(.boot2*)
        *(.vectors*)
        *(.reset*)
        *(.binary_info*)
        *(.ram_vector_table*)
        *(.preinit_array*)
        *(.stack*)
        *(.heap*)
        *(.scratch_x*)
        *(.scratch_y*)
        *(.ARM.exidx*)
        *(.ARM.extab*)
        *(.note*)
        *(.comment*)
        *(.interp*)
        *(.dynamic*)
        *(.dynsym*)
        *(.dynstr*)
        *(.hash*)
        *(.gnu.hash*)
    }

    .got : ALIGN(4) {
        __got_start__ = .;
        PROVIDE_HIDDEN(_GLOBAL_OFFSET_TABLE_ = .);
        *(.got.plt*)
        *(.got*)
        . = ALIGN(4);
        __got_end__ = .;
    } :load

    .rel.dyn : ALIGN(4) {
        __rel_dyn_start__ = .;
        *(.rel.*)
        . = ALIGN(4);
        __rel_dyn_end__ = .;
    } :load

    .text : ALIGN(4) {
        __text_start__ = .;
        KEEP(*(.text.startup.main .text.main))
        *(.text*)
        *(.time_critical*)
        . = ALIGN(4);
        __text_end__ = .;
    } :load

    .rodata : ALIGN(4) {
        __rodata_start__ = .;
        *(.rodata*)
        . = ALIGN(4);
        __rodata_end__ = .;
    } :load

    .data : ALIGN(4) {
        __data_start__ = .;
        *(.data*)
        *(.after_data*)
        . = ALIGN(4);
        PROVIDE_HIDDEN(__mutex_array_start = .);
        KEEP(*(SORT(.mutex_array.*)))
        KEEP(*(.mutex_array))
        PROVIDE_HIDDEN(__mutex_array_end = .);
        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE_HIDDEN(__init_array_end = .);
        . = ALIGN(4);
        __data_end__ = .;
    } :load

    .bss : ALIGN(4) {
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } :load

    __end__ = .;
    PROVIDE(end = .);

    /* Satisfy any weak or lingering symbol references from Pico SDK objects prior to GC */
    PROVIDE(__flash_binary_start = 0);
    PROVIDE(__flash_binary_end = __end__);
    PROVIDE(__logical_binary_start = 0);
    PROVIDE(__binary_info_start = 0);
    PROVIDE(__binary_info_end = 0);
    PROVIDE(__binary_info_header_end = 0);
    PROVIDE(__etext = __data_start__);
    PROVIDE(__scratch_x_source__ = 0);
    PROVIDE(__scratch_x_start__ = 0);
    PROVIDE(__scratch_x_end__ = 0);
    PROVIDE(__scratch_y_source__ = 0);
    PROVIDE(__scratch_y_start__ = 0);
    PROVIDE(__scratch_y_end__ = 0);
    PROVIDE(__StackTop = 0);
    PROVIDE(__StackLimit = 0);
    PROVIDE(__StackBottom = 0);
    PROVIDE(__StackOneTop = 0);
    PROVIDE(__StackOneBottom = 0);
    PROVIDE(__HeapLimit = __end__);
    PROVIDE(__mutex_array_start = 0);
    PROVIDE(__mutex_array_end = 0);
    PROVIDE(__preinit_array_start = 0);
    PROVIDE(__preinit_array_end = 0);
    PROVIDE(__init_array_start = 0);
    PROVIDE(__init_array_end = 0);
    PROVIDE(__fini_array_start = 0);
    PROVIDE(__fini_array_end = 0);
}

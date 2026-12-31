/* SPDX-FileCopyrightText: 2026 James Baldwin */
/* SPDX-License-Identifier: Apache-2.0 */

ENTRY(reset)
SECTIONS
{
    . = 0;
    .vectors : { KEEP(*(.vectors)) }
    .text : { *(.text*) *(.rodata*) }
    . = 0x20000000;
    .data : { *(.data*) }
    .bss : { *(.bss*) }
}

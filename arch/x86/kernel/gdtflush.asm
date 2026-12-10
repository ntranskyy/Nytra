; license: GPL-2.0-only
; Copyright (C) 2026, Nick Transkyy
;
; gdtflush.asm - loads the gdt

[bits 32]

codesel equ 0x08
datasel equ 0x10

section .text
global gdtflush

gdtflush:
    mov eax, [esp + 4]
    lgdt [eax]

    mov ax, datasel
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    push dword codesel
    push dword .reload
    retf
.reload:
    ret

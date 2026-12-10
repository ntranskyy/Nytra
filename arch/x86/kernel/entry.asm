; license: GPL-2.0-only
; Copyright (C) 2026, Nick Transkyy
;
; entry.asm - kernel entry
[bits 32]

section .text.entry
global entry
extern kmain
extern bssstart
extern bssend

entry:
    mov edi, bssstart
    mov ecx, bssend
    sub ecx, edi
    xor eax, eax
    rep stosb

    call kmain
.hang:
    cli
    hlt
    jmp .hang

; license: GPL-2.0-only
; Copyright (C) 2026, Nick Transkyy
;
; isr.asm - cpu exception stubs

[bits 32]

section .text
extern exhandler

%macro isrnoerr 1
global isr%1
isr%1:
    push dword 0
    push dword %1
    jmp isrcommon
%endmacro

%macro isrerr 1
global isr%1
isr%1:
    push dword %1
    jmp isrcommon
%endmacro

isrnoerr 0
isrnoerr 1
isrnoerr 2
isrnoerr 3
isrnoerr 4
isrnoerr 5
isrnoerr 6
isrnoerr 7
isrerr   8
isrnoerr 9
isrerr   10
isrerr   11
isrerr   12
isrerr   13
isrerr   14
isrnoerr 15
isrnoerr 16
isrerr   17
isrnoerr 18
isrnoerr 19
isrnoerr 20
isrnoerr 21
isrnoerr 22
isrnoerr 23
isrnoerr 24
isrnoerr 25
isrnoerr 26
isrnoerr 27
isrnoerr 28
isrnoerr 29
isrerr   30
isrnoerr 31

isrcommon:
    push esp
    call exhandler
.hang:
    cli
    hlt
    jmp .hang

section .data
global isrtable
isrtable:
    dd isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7
    dd isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15
    dd isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23
    dd isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31

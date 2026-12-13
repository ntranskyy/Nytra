; license: GPL-2.0-only
; Copyright (C) 2026, Nick Transkyy
;
; isr.asm - cpu exception and irq stubs

[bits 32]

section .text
extern isrhandler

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

%macro irqstub 2
global irq%1
irq%1:
    push dword 0
    push dword %2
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

irqstub 0, 32
irqstub 1, 33
irqstub 2, 34
irqstub 3, 35
irqstub 4, 36
irqstub 5, 37
irqstub 6, 38
irqstub 7, 39
irqstub 8, 40
irqstub 9, 41
irqstub 10, 42
irqstub 11, 43
irqstub 12, 44
irqstub 13, 45
irqstub 14, 46
irqstub 15, 47

isrcommon:
    pusha
    push ds
    push es
    push fs
    push gs
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    push esp
    call isrhandler
    add esp, 4
    pop gs
    pop fs
    pop es
    pop ds
    popa
    add esp, 8
    iretd

section .data
global isrtable
global irqtable
isrtable:
    dd isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7
    dd isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15
    dd isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23
    dd isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
irqtable:
    dd irq0, irq1, irq2, irq3, irq4, irq5, irq6, irq7
    dd irq8, irq9, irq10, irq11, irq12, irq13, irq14, irq15

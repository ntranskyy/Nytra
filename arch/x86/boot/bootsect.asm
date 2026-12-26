; license: GPL-2.0-only
; Copyright (C) 2026, Nick Transkyy
;
; bootsect.asm - boot sector

[org 0x7c00]
[bits 16]

loadaddr   equ 0x7c00
sectorsize equ 512
kernelseg  equ 0x1000
kerneladdr equ kernelseg * 16
stacktop   equ 0x90000
bootinfo   equ 0x7000
bootmagic  equ 0x4b455354
e820buf    equ 0x8000
e820max    equ 32
a20port    equ 0x92
codesel    equ 0x08
datasel    equ 0x10

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, loadaddr
    sti
    mov [drive], dl

    ; e820 memory map
    xor ebx, ebx
    mov di, e820buf
    xor bp, bp
e820:
    mov eax, 0xe820
    mov edx, 0x534d4150
    mov ecx, 24
    int 0x15
    jc e820end
    cmp eax, 0x534d4150
    jne e820end
    test ecx, ecx
    jz e820end
    inc bp
    cmp bp, e820max
    jae e820end
    add di, 24
    test ebx, ebx
    jnz e820
e820end:
    xor ax, ax
    mov ds, ax
    mov es, ax
    movzx eax, bp
    mov [bootinfo + 4], eax
    mov dword [bootinfo], bootmagic
    mov dword [bootinfo + 8], e820buf

    mov byte [spt], 18
    mov byte [heads], 2
    mov ah, 0x08
    mov dl, [drive]
    int 0x13
    jc .geom
    test cl, 0x3f
    jz .geom
    mov byte [spt], cl
    and byte [spt], 0x3f
    inc dh
    mov byte [heads], dh
.geom:

    mov ax, kernelseg
    mov es, ax
    xor bx, bx
    mov word [lba], 1
    mov cx, kernelsectors
load:
    call read
    add bx, sectorsize
    jnc .next
    mov ax, es
    add ax, 0x1000
    mov es, ax
.next:
    inc word [lba]
    loop load

    in al, a20port
    or al, 2
    and al, 0xfe
    out a20port, al

    cli
    lgdt [gdtdesc]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp codesel:pm

; read one sector at lba into es:bx
read:
    push ax
    push cx
    push dx
    push bx
    mov ax, [lba]
    xor dx, dx
    mov cx, [spt]
    div cx
    mov cl, dl
    inc cl
    xor dx, dx
    mov bx, [heads]
    div bx
    mov ch, al
    mov dh, dl
    mov al, ah
    and al, 3
    shl al, 6
    or cl, al
    pop bx
    mov byte [tries], 3
.try:
    mov ax, 0x0201
    mov dl, [drive]
    int 0x13
    jnc .done
    xor ax, ax
    mov dl, [drive]
    int 0x13
    dec byte [tries]
    jnz .try
    jmp fail
.done:
    pop dx
    pop cx
    pop ax
    ret

fail:
    cli
    hlt
    jmp fail

[bits 32]
pm:
    mov ax, datasel
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, stacktop
    jmp kerneladdr

align 8
gdt:
    dq 0
    dq 0x00cf9a000000ffff
    dq 0x00cf92000000ffff
gdtdesc:
    dw gdtdesc - gdt - 1
    dd gdt

drive db 0
lba   dw 0
tries db 0
spt   db 0
heads db 0

times 510 - ($ - $$) db 0
dw 0xaa55

/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * heap.c - block heap on top of the page allocator
 */

#include <nytra/types.h>
#include <nytra/mm/pmm.h>
#include <nytra/mm/heap.h>

#define gran 8

struct block {
    u32 size;
    u32 free;
    struct block *next;
} __attribute__((aligned(gran)));

static struct block *head;

static u32 alignup(u32 n)
{
    return (n + gran - 1) & ~(gran - 1);
}

static int addchunk(u32 size)
{
    u32 pages = (size + sizeof(struct block) + pagesize - 1) / pagesize;
    u32 addr = pagesalloc(pages);
    struct block *b, **pp;

    if (!addr)
        return 0;
    b = (struct block *)addr;
    b->size = pages * pagesize - sizeof(struct block);
    b->free = 1;

    pp = &head;
    while (*pp && (u32)*pp < addr)
        pp = &(*pp)->next;
    b->next = *pp;
    *pp = b;
    return 1;
}

void *kmalloc(u32 size)
{
    struct block *b;
    u32 need = alignup(size);

    for (;;) {
        for (b = head; b; b = b->next) {
            if (!b->free || b->size < need)
                continue;
            if (b->size >= need + sizeof(struct block) + gran) {
                struct block *nb = (struct block *)((u8 *)(b + 1) + need);

                nb->size = b->size - need - sizeof(struct block);
                nb->free = 1;
                nb->next = b->next;
                b->next = nb;
                b->size = need;
            }
            b->free = 0;
            return b + 1;
        }

        if (!addchunk(need))
            return 0;
    }
}

void kfree(void *ptr)
{
    struct block *b;

    if (!ptr)
        return;
    ((struct block *)ptr - 1)->free = 1;

    b = head;
    while (b && b->next) {
        if (b->free && b->next->free &&
            (u8 *)(b + 1) + b->size == (u8 *)b->next) {
            b->size += sizeof(struct block) + b->next->size;
            b->next = b->next->next;
        } else {
            b = b->next;
        }
    }
}

void *krealloc(void *ptr, u32 size)
{
    struct block *b;
    void *np;
    u8 *d, *s;
    u32 n;

    if (!ptr)
        return kmalloc(size);
    if (!size) {
        kfree(ptr);
        return 0;
    }

    b = (struct block *)ptr - 1;
    if (b->size >= size)
        return ptr;

    np = kmalloc(size);
    if (!np)
        return 0;

    d = np;
    s = ptr;
    n = b->size < size ? b->size : size;
    while (n--)
        *d++ = *s++;

    kfree(ptr);
    return np;
}

void *kcalloc(u32 n, u32 size)
{
    u32 total = n * size;
    void *p;
    u8 *q;

    if (n && total / n != size)
        return 0;
    p = kmalloc(total);
    if (!p)
        return 0;

    q = p;
    while (total--)
        *q++ = 0;
    return p;
}

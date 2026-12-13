/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * heap.h - kernel heap
 */

#pragma once

#include <nytra/types.h>

void *kmalloc(u32 size);
void kfree(void *ptr);
void *krealloc(void *ptr, u32 size);
void *kcalloc(u32 n, u32 size);

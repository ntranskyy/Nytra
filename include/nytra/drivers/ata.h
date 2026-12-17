/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * ata.h - ata pio
 */

#pragma once

#include <nytra/types.h>

int atainit(void);
int ataread(u32 lba, u8 *buf, u32 count);

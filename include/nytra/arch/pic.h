/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pic.h - 8259 pic
 */

#pragma once

#include <nytra/types.h>

void picremap(void);
void picunmask(u8 irq);
void piceoi(u8 irq);

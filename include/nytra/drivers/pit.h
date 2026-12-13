/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pit.h - programmable interval timer
 */

#pragma once

#include <nytra/types.h>

void pitinit(void);
void pithandler(void);
u32 pitgetticks(void);
u32 pituptime(void);
void pitsleep(u32 ms);

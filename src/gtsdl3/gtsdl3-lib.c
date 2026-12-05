/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: gtsdl3-lib.c
 *
 */

/* The driver of the library. This strong definition overrides the weak one in gtsdl3.c and pulls gtsdl3.c
   out of the archive also with the linker of gcc, which does not find a weak symbol in an archive */

#include "xdev-wtui-internal.h"

extern const GT_INIT gt_sdl3_driverInit;

const GT_INIT *const gtDriver = &gt_sdl3_driverInit;

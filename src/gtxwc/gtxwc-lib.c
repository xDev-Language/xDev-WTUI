/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: gtxwc-lib.c
 *
 */

/* The driver of the library. This strong definition overrides the weak one in gtxwc.c and pulls gtxwc.c
   out of the archive also with the linker of gcc, which does not find a weak symbol in an archive */

#include "xdev-wtui-internal.h"

extern const GT_INIT gt_xwc_driverInit;

const GT_INIT *const gtDriver = &gt_xwc_driverInit;

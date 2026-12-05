/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-getexit.h
 *
 */

#ifndef XDEV_WTUI_GETEXIT_H
#define XDEV_WTUI_GETEXIT_H

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   Get: the values of exitState
   --------------------------------------------------------------------------------------------- */

#define GE_NOEXIT        0   /* no exit attempted */
#define GE_UP            1
#define GE_DOWN          2
#define GE_TOP           3
#define GE_BOTTOM        4
#define GE_ENTER         5
#define GE_WRITE         6
#define GE_ESCAPE        7
#define GE_WHEN          8   /* the preBlock (when) refused */
#define GE_SHORTCUT      9
#define GE_MOUSEHIT     10

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_GETEXIT_H */

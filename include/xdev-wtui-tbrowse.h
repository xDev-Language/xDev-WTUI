/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-tbrowse.h
 *
 */

#ifndef XDEV_WTUI_TBROWSE_H
#define XDEV_WTUI_TBROWSE_H

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   TBrowse
   --------------------------------------------------------------------------------------------- */

#define TBR_EXIT        -1
#define TBR_CONTINUE     0
#define TBR_EXCEPTION    1

// TBrowse Styles
#define TBR_APPEND       1
#define TBR_APPENDING    2
#define TBR_MODIFY       3
#define TBR_MOVE         4
#define TBR_SIZE         5
#define TBR_CUSTOM       6

// TBColumn Styles
#define TBC_READWRITE    1
#define TBC_MOVE         2
#define TBC_SIZE         3
#define TBC_CUSTOM       4

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_TBROWSE_H */

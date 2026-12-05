/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-memoedit.h
 *
 */

#ifndef XDEV_WTUI_MEMOEDIT_H
#define XDEV_WTUI_MEMOEDIT_H

#ifdef __cplusplus
extern "C"
{
#endif

#define ME_IDLE            0
#define ME_UNKEY           1
#define ME_UNKEYX          2
#define ME_INIT            3

#define ME_DEFAULT         0
#define ME_IGNORE         32
#define ME_DATA           33
#define ME_TOGGLEWRAP     34
#define ME_TOGGLESCROLL   35
#define ME_WORDRIGHT     100
#define ME_BOTTOMRIGHT   101

#define ME_DISPLAY       ( ( MemoEditBlock ) 1 )

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_MEMOEDIT_H */

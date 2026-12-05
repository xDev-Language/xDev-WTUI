/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-achoice.h
 *
 */

#ifndef XDEV_WTUI_ACHOICE_H
#define XDEV_WTUI_ACHOICE_H

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   AChoice: the modes that the user function gets
   --------------------------------------------------------------------------------------------- */

#define AC_IDLE          0   /* no keys left to process */
#define AC_HITTOP        1   /* an attempt to move past the top of the list */
#define AC_HITBOTTOM     2   /* an attempt to move past the bottom of the list */
#define AC_EXCEPT        3   /* a key that AChoice() does not process */
#define AC_NOITEM        4   /* no item can be selected */

/* ---------------------------------------------------------------------------------------------
   AChoice: the values that the user function gives
   --------------------------------------------------------------------------------------------- */

#define AC_ABORT         0   /* end, AChoice() gives 0 */
#define AC_SELECT        1   /* end, AChoice() gives the current item */
#define AC_CONT          2   /* go on */
#define AC_GOTO          3   /* go to the next item that begins with the letter of the key */

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_ACHOICE_H */

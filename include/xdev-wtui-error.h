/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-error.h
 *
 */

#ifndef XDEV_WTUI_ERROR_H
#define XDEV_WTUI_ERROR_H

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   Error: the values of severity
   --------------------------------------------------------------------------------------------- */

#define ES_WHOCARES      0   /* not a failure; the error is informational */
#define ES_WARNING       1   /* further operations go on, a worse error may follow */
#define ES_ERROR         2   /* further operations need a correction first */
#define ES_CATASTROPHIC  3   /* the program must end at once */

/* ---------------------------------------------------------------------------------------------
   Error: the generic error codes of genCode
   --------------------------------------------------------------------------------------------- */

#define EG_ARG           1
#define EG_BOUND         2
#define EG_STROVERFLOW   3
#define EG_NUMOVERFLOW   4
#define EG_ZERODIV       5
#define EG_NUMERR        6
#define EG_SYNTAX        7
#define EG_COMPLEXITY    8
#define EG_MEM          11
#define EG_NOFUNC       12
#define EG_NOMETHOD     13
#define EG_NOVAR        14
#define EG_NOALIAS      15
#define EG_NOVARMETHOD  16
#define EG_BADALIAS     17
#define EG_DUPALIAS     18
#define EG_CREATE       20
#define EG_OPEN         21
#define EG_CLOSE        22
#define EG_READ         23
#define EG_WRITE        24
#define EG_PRINT        25
#define EG_UNSUPPORTED  30
#define EG_LIMIT        31
#define EG_CORRUPTION   32
#define EG_DATATYPE     33
#define EG_DATAWIDTH    34
#define EG_NOTABLE      35
#define EG_NOORDER      36
#define EG_SHARED       37
#define EG_UNLOCKED     38
#define EG_READONLY     39
#define EG_APPENDLOCK   40
#define EG_LOCK         41

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_ERROR_H */

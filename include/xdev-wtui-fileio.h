/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-fileio.h
 *
 */

#ifndef XDEV_WTUI_FILEIO_H
#define XDEV_WTUI_FILEIO_H

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   FOpen: the error
   --------------------------------------------------------------------------------------------- */

#define F_ERROR       ( -1 )   /* FOpen() could not open the file */

/* ---------------------------------------------------------------------------------------------
   FSeek: where the offset is counted from
   --------------------------------------------------------------------------------------------- */

#define FS_SET        0        /* from the beginning of the file */
#define FS_RELATIVE   1        /* from the current position */
#define FS_END        2        /* from the end of the file */

/* ---------------------------------------------------------------------------------------------
   FOpen: the access, one of them
   --------------------------------------------------------------------------------------------- */

#define FO_READ       0        /* for reading */
#define FO_WRITE      1        /* for writing */
#define FO_READWRITE  2        /* for reading and writing */

/* ---------------------------------------------------------------------------------------------
   FOpen: the sharing, added to the access; only on Windows, other systems have none
   --------------------------------------------------------------------------------------------- */

#define FO_COMPAT     0        /* others may read and write */
#define FO_EXCLUSIVE  16       /* others may not open the file */
#define FO_DENYWRITE  32       /* others may not write */
#define FO_DENYREAD   48       /* others may not read */
#define FO_DENYNONE   64       /* others may read and write */
#define FO_SHARED     64       /* the same as FO_DENYNONE */

/* ---------------------------------------------------------------------------------------------
   FCreate: the attributes, added together; hidden and system only on Windows
   --------------------------------------------------------------------------------------------- */

#define FC_NORMAL     0        /* read and write */
#define FC_READONLY   1        /* read only */
#define FC_HIDDEN     2        /* hidden */
#define FC_SYSTEM     4        /* system */

/* ---------------------------------------------------------------------------------------------
   Directory: the columns of a row of its array
   --------------------------------------------------------------------------------------------- */

#define F_NAME        1        /* the name, UTF-8 */
#define F_SIZE        2        /* the size in bytes */
#define F_DATE        3        /* the date of the last change */
#define F_TIME        4        /* the time of the last change, "hh:mm:ss" */
#define F_ATTR        5        /* the attributes, "RHSDA" letters: read only, hidden, system,
                                  directory, archive */

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_FILEIO_H */

#ifndef XDEV_WTUI_CLASSES_INTERNAL_H
#define XDEV_WTUI_CLASSES_INTERNAL_H

#include "xdev-wtui-internal.h"
#include "xdev-classes.h"

#include "xdev-classes-internal.h"

xBool classesSetKey( int key );

struct ButtonBar
{
   char      *colorSpec;
   int        current;
   int        pressed;
   void      *cargo;
   MenuItem **items;
   int        itemCount;
   int        capacity;
};

struct Error
{
   ITEM *args;
   xBool canDefault;
   xBool canRetry;
   xBool canSubstitute;
   void *cargo;
   char *description;
   char *filename;
   int   genCode;
   char *operation;
   int   osCode;
   int   severity;
   int   subCode;
   char *subSystem;
   int   tries;
};

typedef enum
{
   GET_CONTROL_NONE,
   GET_CONTROL_CHECKBOX,
   GET_CONTROL_LISTBOX,
   GET_CONTROL_PUSHBUTTON,
   GET_CONTROL_RADIOGROUP,
   GET_CONTROL_TBROWSE
} GetControl;

struct Get
{
   union
   {
      char   *c;
      int    *d;
      xBool  *l;
      double *n;
   } value;

   int            size;
   char           type;
   int            row;
   int            col;
   char          *name;
   char          *picture;
   char          *colorSpec;
   GetBlock       preBlock;
   GetBlock       postBlock;
   char          *caption;
   int            capRow;
   int            capCol;
   char          *message;
   void          *cargo;
   int            exitState;
   GetReaderBlock reader;
   void          *control;
   GetControl     controlType;
   xBool          changed;
   xBool          clear;
   int            decPos;
   xBool          hasFocus;
   xBool          minus;
   int            pos;
   xBool          rejected;
   xBool          typeOut;
   xBool          badDate;

   union
   {
      char  *c;
      int    d;
      xBool  l;
      double n;
   } original;

   char     *buffer;
   uint32_t *chars;
   int       length;
   int       capacity;
   int       maxEdit;
   uint32_t *mask;
   int       maskLength;
   char      functions[ TRANSFORM_FUNCTIONS ];
   int       width;
   int       dispLen;
   int       oldDisp;
   xBool     suppress;
   xBool     complex;
   xBool     blankZero;
   xBool     edit;
   xBool     minus2;
   xBool     minusPrinted;
};

int getControlPosition( Get *get );

xBool getsysMenuAccel( Get *getList[], int count, int key );
xBool getsysMenuHit( Get *getList[], int count, int row, int col );

struct Sidebar
{
   int        row;
   int        col;
   int        width;
   char      *title;
   char      *colorSpec;
   int        current;
   int        pressed;
   int        active;
   int        first;
   void      *cargo;
   MenuItem **items;
   xBool     *open;
   int        itemCount;
   int        capacity;
};

#endif

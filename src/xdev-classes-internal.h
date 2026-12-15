#ifndef XDEV_CLASSES_INTERNAL_H
#define XDEV_CLASSES_INTERNAL_H

#include "xdev-internal.h"
#include "xdev-classes.h"

char        classesAltLetter( int key );
xBool       classesBoxValid( const char *box );
int         classesCaptionLength( const char *caption );
xBool       classesCaptionHit( const char *caption, int capRow, int capCol, int row, int col );
void        classesCharAt( const char *text, int index, char *out );
const char *classesColor( const char *spec, int index, char *color, size_t size );
char       *classesDefaultColor( const char *standard, const int *parts, int count );
void        classesDrawCaption( int row, int col, const char *caption, const char *color, const char *accelColor );
char       *classesFit( const char *text, xBool accel, int width );
int         classesFrameHit( int top, int left, int bottom, int right, int row, int col );
xBool       classesIsAccel( const char *caption, int key );
int         classesLength( const char *text );
void        classesText( char **field, const char *text, const char *standard );
void        classesWrite( int row, int col, const char *text, const char *color );

#include "xdev-scrollbar.h"

struct ScrollBar
{
   int            start;
   int            end;
   int            offset;
   int            orient;
   char          *colorSpec;
   char          *style;
   int            barLength;
   int            current;
   int            total;
   int            thumbPos;
   ScrollBarBlock sBlock;
   void          *cargo;
};

#include "xdev-popupmenu.h"
#include "xdev-topbarmenu.h"

struct MenuItem
{
   char         *caption;
   char         *message;
   char         *style;
   int           shortcut;
   int           id;
   xBool         checked;
   xBool         enabled;
   MenuItemBlock block;
   PopUpMenu    *popUp;
   void         *cargo;
};

struct PopUpMenu
{
   int        top;
   int        left;
   int        bottom;
   int        right;
   char      *border;
   char      *colorSpec;
   int        current;
   xBool      isOpen;
   void      *cargo;
   MenuItem **items;
   int        itemCount;
   int        capacity;
   char      *screen;
   int        screenTop;
   int        screenLeft;
   int        screenBottom;
   int        screenRight;
};

struct TopBarMenu
{
   int        row;
   int        left;
   int        right;
   char      *colorSpec;
   int        current;
   void      *cargo;
   MenuItem **items;
   int        itemCount;
   int        capacity;
};

#include "xdev-listbox.h"

typedef struct
{
   char *text;
   char *data;
} ListBoxEntry;

struct ListBox
{
   int           top;
   int           left;
   int           bottom;
   int           right;
   char         *caption;
   int           capRow;
   int           capCol;
   char         *colorSpec;
   char         *coldBox;
   char         *hotBox;
   char         *message;
   int           buffer;
   int           topItem;
   xBool         dropDown;
   xBool         isOpen;
   xBool         hasFocus;
   xBool         typeOut;
   ListBoxBlock  fBlock;
   ListBoxBlock  sBlock;
   void         *cargo;
   ScrollBar    *vScroll;
   ListBoxEntry *items;
   int           itemCount;
   int           capacity;
   char         *screen;
   int           screenTop;
   int           screenLeft;
   int           screenBottom;
   int           screenRight;
   int           cursor;
};

#include "xdev-tbcolumn.h"

struct TBColumn
{
   union
   {
      TBColumnBlockC c;
      TBColumnBlockD d;
      TBColumnBlockL l;
      TBColumnBlockN n;
   } block;

   char               type;
   char              *heading;
   char              *footing;
   char              *colSep;
   char              *headSep;
   char              *footSep;
   char              *picture;
   int                width;
   int                defColor[ 4 ];
   void              *cargo;
   TBColumnColorBlock colorBlock;
   GetBlock           preBlock;
   GetBlock           postBlock;
   xBool             *styles;
   int                styleCount;
};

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

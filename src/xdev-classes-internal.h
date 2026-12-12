#ifndef XDEV_CLASSES_INTERNAL_H
#define XDEV_CLASSES_INTERNAL_H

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

#endif

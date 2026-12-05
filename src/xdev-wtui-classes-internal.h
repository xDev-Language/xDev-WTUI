/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-classes-internal.h
 *
 */

/* The full structures of the objects: only the files of the library see them */

#ifndef XDEV_WTUI_CLASSES_INTERNAL_H
#define XDEV_WTUI_CLASSES_INTERNAL_H

#include "xdev-wtui-internal.h"
#include "xdev-wtui-classes.h"

/* ---------------------------------------------------------------------------------------------
   Classes: the helpers that the objects share (xdev-wtui-classes.c)
   --------------------------------------------------------------------------------------------- */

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
xBool       classesSetKey( int key );
int         classesLength( const char *text );
void        classesText( char **field, const char *text, const char *standard );
void        classesWrite( int row, int col, const char *text, const char *color );

/* ---------------------------------------------------------------------------------------------
   ButtonBar
   --------------------------------------------------------------------------------------------- */

struct ButtonBar
{
   char      *colorSpec;   /* button, button under the mouse, key label, key label under the mouse,
                              disabled */
   int        current;     /* the button under the mouse, from 1; 0: none */
   int        pressed;     /* the button where the left mouse button went down, from 1; 0: none */
   void      *cargo;
   MenuItem **items;       /* the ButtonBar owns them, ButtonBarFree() releases them */
   int        itemCount;
   int        capacity;    /* the room in items */
};

/* ---------------------------------------------------------------------------------------------
   CheckBox
   --------------------------------------------------------------------------------------------- */

struct CheckBox
{
   int           row;
   int           col;
   char         *caption;
   int           capRow;
   int           capCol;
   char         *colorSpec;   /* unselected, enhanced, caption, accelerator */
   char         *message;
   char         *style;       /* left delimiter, checked, unchecked, right delimiter */
   xBool         buffer;      /* T: checked */
   xBool         hasFocus;
   xBool         typeOut;     /* always F */
   CheckBoxBlock fBlock;      /* called when the focus changes */
   CheckBoxBlock sBlock;      /* called when the state changes */
   void         *cargo;
   int           cursor;      /* the cursor shape before CheckBoxSetFocus() */
};

/* ---------------------------------------------------------------------------------------------
   Error
   --------------------------------------------------------------------------------------------- */

struct Error
{
   ITEM  *args;            /* NULL: NIL; else an ItemNew() of the Error, the array by reference */
   xBool  canDefault;
   xBool  canRetry;
   xBool  canSubstitute;
   void  *cargo;
   char  *description;
   char  *filename;
   int    genCode;         /* EG_... */
   char  *operation;
   int    osCode;
   int    severity;        /* ES_... */
   int    subCode;
   char  *subSystem;
   int    tries;
};

/* ---------------------------------------------------------------------------------------------
   Get
   --------------------------------------------------------------------------------------------- */

/* The kind of the control of a Get */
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
   } value;                     /* the variable that the Get edits */
   int            size;         /* 'C': the size of the buffer of the variable, with the 0 */
   char           type;         /* 'C', 'D', 'L' or 'N': the pointer of the union */
   int            row;
   int            col;
   char          *name;
   char          *picture;      /* NULL: none */
   char          *colorSpec;
   GetBlock       preBlock;
   GetBlock       postBlock;
   char          *caption;
   int            capRow;
   int            capCol;
   char          *message;
   void          *cargo;
   int            exitState;    /* GE_... */
   GetReaderBlock reader;       /* NULL: GetReader() */
   void          *control;      /* the CheckBox, ListBox... of controlType; the Get owns it */
   GetControl     controlType;
   xBool          changed;
   xBool          clear;
   int            decPos;       /* NIL: no focus or not a number */
   xBool          hasFocus;
   xBool          minus;
   int            pos;          /* NIL: no focus */
   xBool          rejected;
   xBool          typeOut;
   xBool          badDate;
   union
   {
      char  *c;
      int    d;
      xBool  l;
      double n;
   } original;                  /* the value when the Get got the focus */
   char          *buffer;       /* the editing buffer as UTF-8; NULL: no focus */
   uint32_t      *chars;        /* the editing buffer */
   int            length;       /* the characters in chars */
   int            capacity;     /* the room of chars */
   int            maxEdit;      /* the last place that can be edited, from 1 */
   uint32_t      *mask;         /* the template of the picture */
   int            maskLength;
   char           functions[ TRANSFORM_FUNCTIONS ];  /* the letters after "@" */
   int            width;        /* @S<n>; 0: the whole buffer */
   int            dispLen;      /* the characters shown */
   int            oldDisp;      /* the first character shown last time, from 1 */
   xBool          suppress;     /* T: the next GetDisplay() draws only when it scrolls */
   xBool          complex;      /* T: the template has characters that are not slots */
   xBool          blankZero;    /* @Z */
   xBool          edit;         /* T: a number has been typed into */
   xBool          minus2;       /* T: the number was negative when the Get got the focus */
   xBool          minusPrinted; /* T: the buffer shows a negative number */
};

/* ---------------------------------------------------------------------------------------------
   GetSys: the helpers of READ that MenuModal() uses (xdev-wtui-getsys.c)
   --------------------------------------------------------------------------------------------- */

xBool getsysMenuAccel( Get *getList[], int count, int key );
xBool getsysMenuHit( Get *getList[], int count, int row, int col );

/* ---------------------------------------------------------------------------------------------
   ListBox
   --------------------------------------------------------------------------------------------- */

/* An item of a ListBox: the text shown and the data; both are copies owned by the ListBox */
typedef struct
{
   char *text;
   char *data;            /* NULL: none */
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
   char         *colorSpec;    /* 7 colors; 8 for a drop-down list, the last for its button */
   char         *coldBox;      /* the box without the focus */
   char         *hotBox;       /* the box with the focus */
   char         *message;
   int           buffer;       /* the selected item, from 1; 0: none */
   int           topItem;      /* the first item shown, from 1; 0: no items */
   xBool         dropDown;     /* T: a drop-down list */
   xBool         isOpen;       /* T: the list is shown; always T without dropDown */
   xBool         hasFocus;
   xBool         typeOut;      /* T: no items */
   ListBoxBlock  fBlock;       /* called when the focus changes */
   ListBoxBlock  sBlock;       /* called when the selected item changes */
   void         *cargo;
   ScrollBar    *vScroll;      /* NULL: none; the ListBox owns it, ListBoxFree() releases it */
   ListBoxEntry *items;
   int           itemCount;
   int           capacity;     /* the room in items */
   char         *screen;       /* the screen under the list, for ListBoxClose() */
   int           screenTop;
   int           screenLeft;
   int           screenBottom;
   int           screenRight;
   int           cursor;       /* the cursor shape before ListBoxSetFocus() */
};

/* ---------------------------------------------------------------------------------------------
   MenuItem
   --------------------------------------------------------------------------------------------- */

struct MenuItem
{
   char          *caption;     /* '&' marks the accelerator key; MENU_SEPARATOR: a separator */
   char          *message;
   char          *style;       /* 2 characters: the check mark and the mark of a submenu */
   int            shortcut;    /* the key that selects the item from anywhere in the menu */
   int            id;
   xBool          checked;
   xBool          enabled;
   MenuItemBlock  block;       /* called when the item is selected; NULL with a submenu */
   PopUpMenu     *popUp;       /* the submenu, owned by the item; NULL with a block */
   void          *cargo;
};

/* ---------------------------------------------------------------------------------------------
   PopUpMenu
   --------------------------------------------------------------------------------------------- */

struct PopUpMenu
{
   int            top;          /* NIL: placed by the first display */
   int            left;         /* NIL: placed by the first display */
   int            bottom;       /* NIL: placed by the first display */
   int            right;        /* NIL: placed by the first display */
   char          *border;       /* "" or 11 characters: the box and the separator */
   char          *colorSpec;    /* unselected, selected, accelerator, selected accelerator,
                                   disabled, border */
   int            current;      /* the selected item, from 1; 0: none, always when closed */
   xBool          isOpen;       /* T: after PopUpOpen() and before PopUpClose() */
   void          *cargo;
   MenuItem     **items;        /* the PopUpMenu owns them, PopUpFree() releases them */
   int            itemCount;
   int            capacity;     /* the room in items */
   char          *screen;       /* the screen under the open menu */
   int            screenTop;
   int            screenLeft;
   int            screenBottom;
   int            screenRight;
};

/* ---------------------------------------------------------------------------------------------
   PushButton
   --------------------------------------------------------------------------------------------- */

struct PushButton
{
   int             row;
   int             col;
   char           *caption;
   char           *colorSpec;   /* unselected, enhanced, pushed, accelerator */
   char           *message;
   char           *style;       /* "": the caption only; 2 characters: the delimiters;
                                   8 characters: a box of 3 rows */
   xBool           buffer;      /* T: being pushed */
   xBool           hasFocus;
   xBool           typeOut;     /* always F */
   PushButtonBlock fBlock;      /* called when the focus changes */
   PushButtonBlock sBlock;      /* called when the button is pushed */
   void           *cargo;
   int             cursor;      /* the cursor shape before PushButtonSetFocus() */
};

/* ---------------------------------------------------------------------------------------------
   RadioButto
   --------------------------------------------------------------------------------------------- */

struct RadioButto
{
   int             row;
   int             col;
   char           *caption;
   int             capRow;
   int             capCol;
   char           *colorSpec;   /* unselected, selected, unselected with focus, selected with focus,
                                   caption, accelerator, accelerator with focus */
   char           *style;       /* left delimiter, selected, unselected, right delimiter */
   xBool           buffer;      /* T: selected */
   xBool           hasFocus;
   RadioButtoBlock fBlock;      /* called when the focus changes */
   RadioButtoBlock sBlock;      /* called when the state changes */
   void           *cargo;
};

/* ---------------------------------------------------------------------------------------------
   RadioGroup
   --------------------------------------------------------------------------------------------- */

struct RadioGroup
{
   int             top;
   int             left;
   int             bottom;
   int             right;
   char           *caption;
   int             capRow;
   int             capCol;
   char           *colorSpec;   /* border, caption, accelerator */
   char           *coldBox;     /* the box without the focus */
   char           *hotBox;      /* the box with the focus */
   char           *message;
   int             buffer;      /* the selected radio button, from 1; 0: none */
   xBool           hasFocus;
   xBool           typeOut;     /* T: no radio buttons, or buffer past them */
   RadioGroupBlock fBlock;      /* called when the focus changes */
   void           *cargo;
   RadioButto    **items;       /* the RadioGroup owns them, RadioGroupFree() releases them */
   int             itemCount;
   int             capacity;    /* the room in items */
   int             cursor;      /* the cursor shape before RadioGroupSetFocus() */
};

/* ---------------------------------------------------------------------------------------------
   ScrollBar
   --------------------------------------------------------------------------------------------- */

struct ScrollBar
{
   int            start;       /* the row (vertical) or column (horizontal) of the previous arrow */
   int            end;         /* the row or column of the next arrow */
   int            offset;      /* the column (vertical) or row (horizontal) of the scroll bar */
   int            orient;      /* SCROLL_VERTICAL or SCROLL_HORIZONTAL */
   char          *colorSpec;   /* client area, arrows and thumb */
   char          *style;       /* previous arrow, client area, thumb, next arrow */
   int            barLength;   /* the positions of the client area: end - start - 1 */
   int            current;     /* the current item, from 1 */
   int            total;       /* the number of items */
   int            thumbPos;    /* the place of the thumb in the client area, from 1 */
   ScrollBarBlock sBlock;      /* called by ScrollBarUpdate() before the thumb moves */
   void          *cargo;
};

/* ---------------------------------------------------------------------------------------------
   Sidebar
   --------------------------------------------------------------------------------------------- */

struct Sidebar
{
   int        row;         /* the top row; the sidebar reaches down to MaxRow() */
   int        col;         /* the left column */
   int        width;       /* the columns */
   char      *title;       /* shown above the line; the items never scroll over it */
   char      *colorSpec;   /* item, item under the mouse or the cursor, item held down, title and
                              line, disabled */
   int        current;     /* the line under the mouse or the cursor, from 1; 0: none */
   int        pressed;     /* the line held down by the left mouse button, from 1; 0: none */
   int        active;      /* the last chosen item, counted with the items of the groups; 0: none */
   int        first;       /* the first visible line, from 1 */
   void      *cargo;
   MenuItem **items;       /* the Sidebar owns them, SidebarFree() releases them */
   xBool     *open;        /* T for a group whose items are shown, one for each item */
   int        itemCount;
   int        capacity;    /* the room in items and open */
};

/* ---------------------------------------------------------------------------------------------
   TBColumn
   --------------------------------------------------------------------------------------------- */

struct TBColumn
{
   union
   {
      TBColumnBlockC c;
      TBColumnBlockD d;
      TBColumnBlockL l;
      TBColumnBlockN n;
   } block;
   char   type;        /* 'C', 'D', 'L' or 'N': the block of the union */
   char  *heading;
   char  *footing;
   char  *colSep;      /* NULL: the one of the TBrowse */
   char  *headSep;     /* NULL: the one of the TBrowse */
   char  *footSep;     /* NULL: the one of the TBrowse */
   char  *picture;     /* NULL: none */
   int    width;       /* NIL: from the heading, footing and values */
   int    defColor[ 4 ];
   void  *cargo;
   TBColumnColorBlock colorBlock;  /* NULL: defColor */
   GetBlock    preBlock;
   GetBlock    postBlock;
   xBool      *styles;      /* the dictionary of TBColumnSetStyle() */
   int         styleCount;
};

/* ---------------------------------------------------------------------------------------------
   TBrowse
   --------------------------------------------------------------------------------------------- */

/* A key of the dictionary of TBrowseSetKey() */
typedef struct
{
   int             key;
   TBrowseKeyBlock block;
} TBrowseKey;

/* A cell of the browse as read from the data source: the text and its two colors */
typedef struct
{
   char *text;
   int   standard;    /* the number of the color in the colorSpec */
   int   selected;
} TBrowseCell;

struct TBrowse
{
   int    nTop;
   int    nLeft;
   int    nBottom;
   int    nRight;
   char  *colorSpec;
   char  *border;
   char  *colSep;
   char  *headSep;
   char  *footSep;
   char  *message;
   int    freeze;
   void  *cargo;
   xBool  autoLite;
   int    rowPos;
   int    colPos;
   TBColumn **columns;  /* the TBrowse owns them, TBrowseFree() releases them */
   int    colCount;
   int    capacity;     /* the room in columns */
   TBrowseSkipBlock skipBlock;
   TBrowseGoBlock   goTopBlock;
   TBrowseGoBlock   goBottomBlock;
   xBool  stable;       /* read only, from here on: the stabilization sets them */
   xBool  hitTop;
   xBool  hitBottom;
   int    rowCount;
   int    leftVisible;
   int    rightVisible;
   int    mRowPos;
   int    mColPos;
   TBrowseKey *keys;    /* the dictionary of TBrowseSetKey() */
   int    keyCount;
   xBool *styles;       /* the dictionary of TBrowseSetStyle() */
   int    styleCount;

   /* The state of the stabilization */
   xBool  configured;   /* F: the layout must be computed again */
   xBool  framesShown;  /* F: border, headings, footings and separators must be drawn again */
   xBool  reread;       /* T: every row must be read again from the top */
   int    areaTop;      /* the browse without the border */
   int    areaLeft;
   int    areaBottom;
   int    areaRight;
   int    headRows;     /* the lines of the headings */
   int    headSepRows;  /* 1: a heading separator line */
   int    footSepRows;  /* 1: a footing separator line */
   int    footRows;     /* the lines of the footings */
   int    dataTop;      /* the screen row of the first data row */
   int    layout;       /* the number of columns of the computed layout */
   int   *colWidth;     /* for each column: the width of the column */
   int   *cellWidth;    /* the width of the value */
   int   *cellPos;      /* the place of the value in the column */
   int   *colX;         /* the screen column of the column; -1: not visible */
   int   *sepX;         /* the screen column of its separator; -1: none */
   int    rows;         /* the number of rows of cells, rowCount */
   TBrowseCell *cells;  /* rows * layout */
   xBool *rowRead;      /* for each row: read from the data source */
   xBool *rowShown;     /* drawn on the screen */
   int    dataRows;     /* the rows that hold data */
   int    bufPos;       /* the row where the data source is */
   int    rowMove;      /* the rows to move, from TBrowseUp(), TBrowseDown()... */
   int    jumpTo;       /* -1: TBrowseGoTop(); 1: TBrowseGoBottom() */
   int    panning;      /* -1: TBrowsePanLeft(); 1: TBrowsePanRight() */
   int    litRow;       /* the highlighted cell; 0: none */
   int    litCol;
};

/* ---------------------------------------------------------------------------------------------
   TopBarMenu
   --------------------------------------------------------------------------------------------- */

struct TopBarMenu
{
   int            row;
   int            left;
   int            right;
   char          *colorSpec;    /* unselected, selected, accelerator, selected accelerator,
                                   disabled, border */
   int            current;      /* the selected item, from 1; 0: none */
   void          *cargo;
   MenuItem     **items;        /* the TopBarMenu owns them, TopBarFree() releases them */
   int            itemCount;
   int            capacity;     /* the room in items */
};

#endif /* XDEV_WTUI_CLASSES_INTERNAL_H */

/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-listbox.c
 *
 */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-box.h"
#include "xdev-wtui-inkey.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected three times, enhanced, border, standard, background and, for a
   drop-down list, standard), and the character of the drop-down button */
#define LISTBOX_COLOR          "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N"
#define LISTBOX_COLOR_DROPDOWN "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N,W/N"
#define LISTBOX_DROPSTYLE      "▼"

static const int listboxParts[ 8 ] = { 5, 5, 5, 2, 3, 1, 4, 1 };

/* ---------------------------------------------------------------------------------------------
   ListBox: helpers
   --------------------------------------------------------------------------------------------- */

// T when the list box has a box: coldBox or hotBox is not ""
static xBool listboxHasBox( const ListBox *listBox )
{
   return *listBox->coldBox || *listBox->hotBox;
}

// The rows that show items: the list box without its box and without the row of a drop-down list
static int listboxVisibleRows( const ListBox *listBox )
{
   return listBox->bottom - listBox->top + 1 - IIF( listboxHasBox( listBox ), 2, 0 ) - IIF( listBox->dropDown, 1, 0 );
}

// typeOut, and the total and current of the scroll bar from itemCount and topItem, as xBase does
static void listboxSync( ListBox *listBox )
{
   int size = listboxVisibleRows( listBox );
   int length;

   listBox->typeOut = listBox->itemCount == 0;
   if( !listBox->vScroll )
      return;

   length = listBox->vScroll->barLength;
   listBox->vScroll->total = listBox->itemCount - size + 1;
   if( listBox->itemCount <= size )
      listBox->vScroll->current = 1;
   else
      listBox->vScroll->current = ( int )round( ( ( double )( listBox->itemCount - length ) * listBox->topItem + length - size ) / ( listBox->itemCount - size ) );
}

// T when the text of an item matches text: the same characters at its start, or the whole text
// with exact; caseSensitive F compares the upper case letters
static xBool listboxMatches( const char *item, const char *text, xBool caseSensitive, xBool exact )
{
   size_t   itemLength = strlen( item );
   size_t   textLength = strlen( text );
   size_t   itemOffset = 0;
   size_t   textOffset = 0;
   uint32_t left;
   uint32_t right;

   while( textOffset < textLength )
   {
      if( itemOffset >= itemLength )
         return F;

      utf8Decode( item, itemLength, &itemOffset, &left );
      utf8Decode( text, textLength, &textOffset, &right );
      if( caseSensitive ? left != right : transformUpper( left ) != transformUpper( right ) )
         return F;
   }

   return !exact || itemOffset >= itemLength;
}

/* ---------------------------------------------------------------------------------------------
   ListBox: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a ListBox object, its texts, its items, its scroll bar and the saved screen
void ListBoxFree( ListBox *listBox )
{
   if( !listBox )
      return;

   for( int i = 0; i < listBox->itemCount; ++i )
   {
      xfree( listBox->items[ i ].text );
      xfree( listBox->items[ i ].data );
   }

   xfree( listBox->items );
   ScrollBarFree( listBox->vScroll );
   xfree( listBox->screen );
   xfree( listBox->caption );
   xfree( listBox->coldBox );
   xfree( listBox->colorSpec );
   xfree( listBox->hotBox );
   xfree( listBox->message );
   xfree( listBox );
}

// Create a new ListBox object with the box top, left, bottom, right and no items; a drop-down
// list (dropDown T) starts closed, ListBoxOpen() saves the screen under it; instance NULL, or
// its NULL texts and blocks, keep the defaults (a box not of 0, 8 or 9 characters gives the
// default box); NULL when a coordinate is NIL
ListBox *ListBoxNew( int top, int left, int bottom, int right, int dropDown, const ListBoxInstance *instance )
{
   static const ListBoxInstance standard;
   ListBox                     *listBox;

   if( top == NIL || left == NIL || bottom == NIL || right == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   listBox = xgrabz( sizeof( ListBox ) );
   listBox->top = top;
   listBox->left = left;
   listBox->bottom = bottom;
   listBox->right = right;
   listBox->caption = xstrdup( IIF( instance->caption, instance->caption, "" ) );
   listBox->capRow = top;
   listBox->capCol = left;
   listBox->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   listBox->coldBox = xstrdup( IIF( instance->coldBox && classesBoxValid( instance->coldBox ), instance->coldBox, B_SINGLE ) );
   listBox->hotBox = xstrdup( IIF( instance->hotBox && classesBoxValid( instance->hotBox ), instance->hotBox, B_DOUBLE ) );
   listBox->dropDown = dropDown != NIL && dropDown != F;
   listBox->isOpen = !listBox->dropDown;
   if( instance->colorSpec )
      listBox->colorSpec = xstrdup( instance->colorSpec );
   else
      listBox->colorSpec = classesDefaultColor( IIF( listBox->dropDown, LISTBOX_COLOR_DROPDOWN, LISTBOX_COLOR ), listboxParts, IIF( listBox->dropDown, 8, 7 ) );
   listBox->fBlock = instance->fBlock;
   listBox->sBlock = instance->sBlock;
   listBox->cargo = instance->cargo;
   listBox->typeOut = T;

   return listBox;
}

/* ---------------------------------------------------------------------------------------------
   ListBox: instance variables
   --------------------------------------------------------------------------------------------- */

// The bottom row of the list box; 0 with no list box
int ListBoxGetBottom( const ListBox *listBox )
{
   return listBox ? listBox->bottom : 0;
}

// The selected item, from 1; 0: none
int ListBoxGetBuffer( const ListBox *listBox )
{
   return listBox ? listBox->buffer : 0;
}

// The screen column of the caption; 0 with no list box
int ListBoxGetCapCol( const ListBox *listBox )
{
   return listBox ? listBox->capCol : 0;
}

// The screen row of the caption; 0 with no list box
int ListBoxGetCapRow( const ListBox *listBox )
{
   return listBox ? listBox->capRow : 0;
}

// The caption of the list box; '&' marks the accelerator key
const char *ListBoxGetCaption( const ListBox *listBox )
{
   return listBox ? listBox->caption : NULL;
}

// The cargo of the list box, a slot of the program
void *ListBoxGetCargo( const ListBox *listBox )
{
   return listBox ? listBox->cargo : NULL;
}

// The box drawn around the list box without the input focus
const char *ListBoxGetColdBox( const ListBox *listBox )
{
   return listBox ? listBox->coldBox : NULL;
}

// The colors of the list box: 7, or 8 for a drop-down list
const char *ListBoxGetColorSpec( const ListBox *listBox )
{
   return listBox ? listBox->colorSpec : NULL;
}

// T for a drop-down list box
xBool ListBoxGetDropDown( const ListBox *listBox )
{
   return listBox ? listBox->dropDown : F;
}

// The block called when the list box gets or loses the input focus
ListBoxBlock ListBoxGetFBlock( const ListBox *listBox )
{
   return listBox ? listBox->fBlock : NULL;
}

// T when the list box has the input focus
xBool ListBoxGetHasFocus( const ListBox *listBox )
{
   return listBox ? listBox->hasFocus : F;
}

// The box drawn around the list box with the input focus
const char *ListBoxGetHotBox( const ListBox *listBox )
{
   return listBox ? listBox->hotBox : NULL;
}

// T when the list is shown; always T for a list box that is not a drop-down list
xBool ListBoxGetIsOpen( const ListBox *listBox )
{
   return listBox ? listBox->isOpen : F;
}

// The number of items in the list box
int ListBoxGetItemCount( const ListBox *listBox )
{
   return listBox ? listBox->itemCount : 0;
}

// The left column of the list box; 0 with no list box
int ListBoxGetLeft( const ListBox *listBox )
{
   return listBox ? listBox->left : 0;
}

// The text shown on the message row of READ while the list box has the focus
const char *ListBoxGetMessage( const ListBox *listBox )
{
   return listBox ? listBox->message : NULL;
}

// The right column of the list box; 0 with no list box
int ListBoxGetRight( const ListBox *listBox )
{
   return listBox ? listBox->right : 0;
}

// The block called when the selected item changes
ListBoxBlock ListBoxGetSBlock( const ListBox *listBox )
{
   return listBox ? listBox->sBlock : NULL;
}

// The top row of the list box; 0 with no list box
int ListBoxGetTop( const ListBox *listBox )
{
   return listBox ? listBox->top : 0;
}

// The first item shown, from 1; 0: no items
int ListBoxGetTopItem( const ListBox *listBox )
{
   return listBox ? listBox->topItem : 0;
}

// T when the list box has no items
xBool ListBoxGetTypeOut( const ListBox *listBox )
{
   return listBox ? listBox->typeOut : F;
}

// The vertical scroll bar of the list box; NULL: none
ScrollBar *ListBoxGetVScroll( const ListBox *listBox )
{
   return listBox ? listBox->vScroll : NULL;
}

// Set the bottom row of the list box
xBool ListBoxSetBottom( ListBox *listBox, int bottom )
{
   if( !listBox )
      return F;

   listBox->bottom = bottom;

   return T;
}

// Set the screen column of the caption
xBool ListBoxSetCapCol( ListBox *listBox, int capCol )
{
   if( !listBox )
      return F;

   listBox->capCol = capCol;

   return T;
}

// Set the screen row of the caption
xBool ListBoxSetCapRow( ListBox *listBox, int capRow )
{
   if( !listBox )
      return F;

   listBox->capRow = capRow;

   return T;
}

// Set the caption; NULL: ""
xBool ListBoxSetCaption( ListBox *listBox, const char *caption )
{
   if( !listBox )
      return F;

   classesText( &listBox->caption, caption, "" );

   return T;
}

// Set the cargo of the list box
xBool ListBoxSetCargo( ListBox *listBox, void *cargo )
{
   if( !listBox )
      return F;

   listBox->cargo = cargo;

   return T;
}

// Set the box without the focus: "" none, 8 or 9 characters; NULL: B_SINGLE; F with another length
xBool ListBoxSetColdBox( ListBox *listBox, const char *coldBox )
{
   if( !listBox || ( coldBox && !classesBoxValid( coldBox ) ) )
      return F;

   classesText( &listBox->coldBox, coldBox, B_SINGLE );

   return T;
}

// Set the colors of the list box; NULL: the default from SetColor()
xBool ListBoxSetColorSpec( ListBox *listBox, const char *colorSpec )
{
   if( !listBox )
      return F;

   if( colorSpec )
      classesText( &listBox->colorSpec, colorSpec, NULL );
   else
   {
      xfree( listBox->colorSpec );
      listBox->colorSpec = classesDefaultColor( IIF( listBox->dropDown, LISTBOX_COLOR_DROPDOWN, LISTBOX_COLOR ), listboxParts, IIF( listBox->dropDown, 8, 7 ) );
   }

   return T;
}

// Set the block called when the list box gets or loses the input focus; NULL: none
xBool ListBoxSetFBlock( ListBox *listBox, ListBoxBlock fBlock )
{
   if( !listBox )
      return F;

   listBox->fBlock = fBlock;

   return T;
}

// Set the box with the focus: "" none, 8 or 9 characters; NULL: B_DOUBLE; F with another length
xBool ListBoxSetHotBox( ListBox *listBox, const char *hotBox )
{
   if( !listBox || ( hotBox && !classesBoxValid( hotBox ) ) )
      return F;

   classesText( &listBox->hotBox, hotBox, B_DOUBLE );

   return T;
}

// Set the left column of the list box
xBool ListBoxSetLeft( ListBox *listBox, int left )
{
   if( !listBox )
      return F;

   listBox->left = left;

   return T;
}

// Set the text of the message row; NULL: ""
xBool ListBoxSetMessage( ListBox *listBox, const char *message )
{
   if( !listBox )
      return F;

   classesText( &listBox->message, message, "" );

   return T;
}

// Set the right column of the list box
xBool ListBoxSetRight( ListBox *listBox, int right )
{
   if( !listBox )
      return F;

   listBox->right = right;

   return T;
}

// Set the block called when the selected item changes; NULL: none
xBool ListBoxSetSBlock( ListBox *listBox, ListBoxBlock sBlock )
{
   if( !listBox )
      return F;

   listBox->sBlock = sBlock;

   return T;
}

// Set the top row of the list box
xBool ListBoxSetTop( ListBox *listBox, int top )
{
   if( !listBox )
      return F;

   listBox->top = top;

   return T;
}

// Set the first item shown, from 1 to itemCount; the scroll bar follows and ListBoxDisplay()
// shows the list from it; F when topItem is not in the list
xBool ListBoxSetTopItem( ListBox *listBox, int topItem )
{
   if( !listBox || topItem < 1 || topItem > listBox->itemCount )
      return F;

   listBox->topItem = topItem;
   listboxSync( listBox );

   return T;
}

// Set the vertical scroll bar: from now on the list box owns it, the old one is released and the
// new one gets the total and current of the list; NULL: none; F when the scroll bar is
// horizontal, then nothing changes
xBool ListBoxSetVScroll( ListBox *listBox, ScrollBar *vScroll )
{
   if( !listBox || ( vScroll && vScroll->orient != SCROLL_VERTICAL ) )
      return F;

   if( vScroll != listBox->vScroll )
   {
      ScrollBarFree( listBox->vScroll );
      listBox->vScroll = vScroll;
   }

   listboxSync( listBox );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   ListBox: the items
   --------------------------------------------------------------------------------------------- */

// Put a copy of text and data into the items at index, from 0; the items grow when they are full
static void listboxInsert( ListBox *listBox, int index, const char *text, const char *data )
{
   if( listBox->itemCount >= listBox->capacity )
   {
      listBox->capacity += 8;
      listBox->items = xrealloc( listBox->items, ( size_t )listBox->capacity * sizeof( ListBoxEntry ) );
   }

   memmove( &listBox->items[ index + 1 ], &listBox->items[ index ], ( size_t )( listBox->itemCount - index ) * sizeof( ListBoxEntry ) );
   listBox->items[ index ].text = xstrdup( text );
   listBox->items[ index ].data = data ? xstrdup( data ) : NULL;
   ++listBox->itemCount;
   if( listBox->itemCount == 1 )
      listBox->topItem = 1;

   listboxSync( listBox );
}

// Append an item with its text and data (NULL: none); both are copied; F when text is NULL
xBool ListBoxAddItem( ListBox *listBox, const char *text, const char *data )
{
   if( !listBox || !text )
      return F;

   listboxInsert( listBox, listBox->itemCount, text, data );

   return T;
}

// Remove the item at position, from 1; the selected one after it moves up, so it stays selected;
// when the selected one itself goes, the item that takes its place is selected (the last one at
// the end); F when position is not in the list
xBool ListBoxDelItem( ListBox *listBox, int position )
{
   if( !listBox || position < 1 || position > listBox->itemCount )
      return F;

   xfree( listBox->items[ position - 1 ].text );
   xfree( listBox->items[ position - 1 ].data );
   memmove( &listBox->items[ position - 1 ], &listBox->items[ position ], ( size_t )( listBox->itemCount - position ) * sizeof( ListBoxEntry ) );
   --listBox->itemCount;
   if( position < listBox->buffer )
      --listBox->buffer;
   else if( listBox->buffer > listBox->itemCount )
      listBox->buffer = listBox->itemCount;

   if( listBox->topItem > listBox->itemCount )
      listBox->topItem = listBox->itemCount;

   listboxSync( listBox );

   return T;
}

// The position, from 1, of the first item from position whose text matches text, going on from
// the first item up to position - 1; caseSensitive NIL is T, exact NIL is Set( _SET_EXACT );
// without exact an item matches when it starts with text; 0: none
int ListBoxFindText( const ListBox *listBox, const char *text, int position, int caseSensitive, int exact )
{
   xBool sensitive;
   xBool whole;

   if( !listBox || !text )
      return 0;

   sensitive = caseSensitive == NIL || caseSensitive != F;
   whole = IIF( exact == NIL, Set( _SET_EXACT, NIL ) != F, exact != F );
   position = IIF( position == NIL || position < 1, 1, position );
   for( int i = position; i <= listBox->itemCount; ++i )
   {
      if( listboxMatches( listBox->items[ i - 1 ].text, text, sensitive, whole ) )
         return i;
   }

   for( int i = 1; i < position && i <= listBox->itemCount; ++i )
   {
      if( listboxMatches( listBox->items[ i - 1 ].text, text, sensitive, whole ) )
         return i;
   }

   return 0;
}

// The data of the item at position, from 1; NULL when it has none or position is not in the list
const char *ListBoxGetData( const ListBox *listBox, int position )
{
   if( !listBox || position < 1 || position > listBox->itemCount )
      return NULL;

   return listBox->items[ position - 1 ].data;
}

// The text and the data of the item at position, from 1; both NULL when position is not in the
// list
ListBoxItem ListBoxGetItem( const ListBox *listBox, int position )
{
   ListBoxItem item = { NULL, NULL };

   if( listBox && position >= 1 && position <= listBox->itemCount )
   {
      item.text = listBox->items[ position - 1 ].text;
      item.data = listBox->items[ position - 1 ].data;
   }

   return item;
}

// The text of the item at position, from 1; NULL when position is not in the list
const char *ListBoxGetText( const ListBox *listBox, int position )
{
   if( !listBox || position < 1 || position > listBox->itemCount )
      return NULL;

   return listBox->items[ position - 1 ].text;
}

// Insert an item with its text and data (NULL: none) at position, from 1 to itemCount; the items
// from there move down and the selected one stays selected; F when text is NULL or position is
// not in the list
xBool ListBoxInsItem( ListBox *listBox, int position, const char *text, const char *data )
{
   if( !listBox || !text || position < 1 || position > listBox->itemCount )
      return F;

   listboxInsert( listBox, position - 1, text, data );
   if( position <= listBox->buffer )
      ++listBox->buffer;

   return T;
}

// Set the data of the item at position, from 1; NULL: none; F when position is not in the list
xBool ListBoxSetData( ListBox *listBox, int position, const char *data )
{
   char *copy;

   if( !listBox || position < 1 || position > listBox->itemCount )
      return F;

   copy = data ? xstrdup( data ) : NULL;
   xfree( listBox->items[ position - 1 ].data );
   listBox->items[ position - 1 ].data = copy;

   return T;
}

// Replace the text and the data of the item at position, from 1; F when item.text is NULL or
// position is not in the list
xBool ListBoxSetItem( ListBox *listBox, int position, ListBoxItem item )
{
   if( !listBox || !item.text || position < 1 || position > listBox->itemCount )
      return F;

   ListBoxSetText( listBox, position, item.text );
   ListBoxSetData( listBox, position, item.data );

   return T;
}

// Set the text of the item at position, from 1; F when text is NULL or position is not in the list
xBool ListBoxSetText( ListBox *listBox, int position, const char *text )
{
   if( !listBox || !text || position < 1 || position > listBox->itemCount )
      return F;

   classesText( &listBox->items[ position - 1 ].text, text, NULL );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   ListBox: display, hit test, open and close
   --------------------------------------------------------------------------------------------- */

// A new copy of text cut or padded with spaces to width characters
static char *listboxPad( const char *text, int width )
{
   const unsigned char *p = ( const unsigned char * )text;
   char                *line = xgrab( strlen( text ) + ( size_t )IIF( width > 0, width, 0 ) + 1 );
   size_t               used = 0;
   int                  count = 0;

   while( *p && count < width )
   {
      do
         line[ used++ ] = ( char )*p++;
      while( ( *p & 0xC0 ) == 0x80 );

      ++count;
   }

   while( count++ < width )
      line[ used++ ] = ' ';

   line[ used ] = 0;

   return line;
}

// Write text cut or padded to width at row, col
static void listboxLine( int row, int col, const char *text, int width, const char *color )
{
   char *line = listboxPad( text, width );

   classesWrite( row, col, line, color );
   xfree( line );
}

// Draw the list box: a drop-down list first shows the selected item and its button (color 8) on
// the top row; an open list shows the box in color 5, the items from topItem (the selected one in
// color 2, the others in color 1; colors 4 and 3 with the focus), empty rows below the last item
// and the scroll bar; then the caption in color 6 with its accelerator letter in color 7
xBool ListBoxDisplay( ListBox *listBox )
{
   const char *box;
   char        normal[ CLRSTR_LEN ];
   char        selected[ CLRSTR_LEN ];
   char        current[ CLRSTR_LEN ];
   char        color[ CLRSTR_LEN ];
   int         top;
   int         left;
   int         bottom;
   int         width;
   int         item;

   if( !listBox )
      return F;

   box = IIF( listBox->hasFocus, listBox->hotBox, listBox->coldBox );
   if( !*box )
      box = IIF( listBox->hasFocus, listBox->coldBox, listBox->hotBox );

   if( listBox->hasFocus )
   {
      classesColor( listBox->colorSpec, 3, normal, sizeof( normal ) );
      classesColor( listBox->colorSpec, 4, selected, sizeof( selected ) );
      classesColor( listBox->colorSpec, IIF( listBox->isOpen, 2, 4 ), current, sizeof( current ) );
   }
   else
   {
      classesColor( listBox->colorSpec, 1, normal, sizeof( normal ) );
      classesColor( listBox->colorSpec, 2, selected, sizeof( selected ) );
      classesColor( listBox->colorSpec, 2, current, sizeof( current ) );
   }

   top = listBox->top;
   left = listBox->left;
   bottom = listBox->bottom;
   width = listBox->right - listBox->left + 1;
   listboxSync( listBox );

   DispBegin();
   if( listBox->dropDown )
   {
      listboxLine( top, left, IIF( listBox->buffer > 0, listBox->items[ listBox->buffer - 1 ].text, "" ), width - 1, current );
      classesWrite( top, left + width - 1, LISTBOX_DROPSTYLE, classesColor( listBox->colorSpec, 8, color, sizeof( color ) ) );
      ++top;
   }

   if( listBox->isOpen )
   {
      if( *box )
      {
         DispBox( top, left, bottom, listBox->right, box, classesColor( listBox->colorSpec, 5, color, sizeof( color ) ) );
         ++top;
         ++left;
         --bottom;
         width -= 2;
      }

      item = IIF( listBox->topItem > 1, listBox->topItem, 1 );
      for( int row = top; row <= bottom; ++row, ++item )
      {
         if( item <= listBox->itemCount )
            listboxLine( row, left, listBox->items[ item - 1 ].text, width, IIF( item == listBox->buffer, selected, normal ) );
         else
            listboxLine( row, left, "", width, normal );
      }

      if( listBox->vScroll )
         ScrollBarDisplay( listBox->vScroll );
   }

   if( *listBox->caption )
   {
      char accel[ CLRSTR_LEN ];

      classesDrawCaption( listBox->capRow, listBox->capCol, listBox->caption,
                          classesColor( listBox->colorSpec, 6, color, sizeof( color ) ),
                          classesColor( listBox->colorSpec, 7, accel, sizeof( accel ) ) );
   }

   DispEnd();

   return T;
}

// Close a drop-down list: the screen under it comes back and isOpen is F; nothing for a list box
// that is not a drop-down list or is not open
xBool ListBoxClose( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( !listBox->dropDown || !listBox->isOpen )
      return T;

   if( listBox->screen )
      RestScreen( listBox->screenTop, listBox->screenLeft, listBox->screenBottom, listBox->screenRight, listBox->screen );

   xfree( listBox->screen );
   listBox->screen = NULL;
   listBox->isOpen = F;

   return T;
}

// Where the screen position row, col is on the list box: HTCAPTION on the caption, the values of
// the scroll bar on it, the border values HTTOPLEFT... HTLEFT, the position of an item (> 0),
// HTCLIENT on an empty row or on the top row of a drop-down list, HTDROPBUTTON on its button,
// otherwise HTNOWHERE; a closed drop-down list has only its top row
int ListBoxHitTest( const ListBox *listBox, int row, int col )
{
   int top;
   int offset = 0;
   int hit;
   int item;

   if( !listBox )
      return HTNOWHERE;

   if( classesCaptionHit( listBox->caption, listBox->capRow, listBox->capCol, row, col ) )
      return HTCAPTION;

   if( listBox->dropDown && row == listBox->top && col >= listBox->left && col <= listBox->right )
      return IIF( col < listBox->right, HTCLIENT, HTDROPBUTTON );

   if( !listBox->isOpen )
      return HTNOWHERE;

   if( listBox->vScroll && ( hit = ScrollBarHitTest( listBox->vScroll, row, col ) ) != HTNOWHERE )
      return hit;

   top = listBox->top + IIF( listBox->dropDown, 1, 0 );
   if( listboxHasBox( listBox ) )
   {
      offset = 1;
      hit = classesFrameHit( top, listBox->left, listBox->bottom, listBox->right, row, col );
      if( hit != HTNOWHERE )
         return hit;
   }

   if( row < top + offset || row > listBox->bottom - offset || col < listBox->left + offset || col > listBox->right - offset )
      return HTNOWHERE;

   item = IIF( listBox->topItem > 1, listBox->topItem, 1 ) + row - ( top + offset );

   return IIF( item <= listBox->itemCount, item, HTCLIENT );
}

// Open a drop-down list: the screen under it is saved, isOpen is T and the list is drawn; nothing
// for a list that is open
xBool ListBoxOpen( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( listBox->isOpen )
      return T;

   xfree( listBox->screen );
   listBox->screenTop = listBox->top + 1;
   listBox->screenLeft = listBox->left;
   listBox->screenBottom = listBox->bottom;
   listBox->screenRight = listBox->right;
   listBox->screen = SaveScreen( listBox->screenTop, listBox->screenLeft, listBox->screenBottom, listBox->screenRight );
   listBox->isOpen = T;
   ListBoxDisplay( listBox );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   ListBox: focus, moving and scrolling
   --------------------------------------------------------------------------------------------- */

// Move topItem so that the selected item is in view
static void listboxShowSelected( ListBox *listBox )
{
   int last = listBox->buffer - listboxVisibleRows( listBox ) + 1;

   if( listBox->topItem > listBox->buffer )
      listBox->topItem = listBox->buffer;
   else if( listBox->topItem < last )
      listBox->topItem = last;
}

// Select the item at position, from 1: the list scrolls to show it, is drawn and sBlock is
// called; nothing when it is selected already
static void listboxChange( ListBox *listBox, int position )
{
   if( position == listBox->buffer )
      return;

   listBox->buffer = position;
   listboxShowSelected( listBox );
   listboxSync( listBox );
   ListBoxDisplay( listBox );
   if( listBox->sBlock )
      listBox->sBlock( listBox );
}

// Move the list by rows items (< 0: up); topItem stays from 1 to the last top item; the list is
// drawn when it moved
static void listboxMove( ListBox *listBox, int rows )
{
   int lastTop = listBox->itemCount - listboxVisibleRows( listBox ) + 1;
   int topItem = listBox->topItem + rows;

   topItem = IIF( topItem > lastTop, lastTop, topItem );
   topItem = IIF( topItem < 1, 1, topItem );
   if( listBox->itemCount == 0 || topItem == listBox->topItem )
      return;

   listBox->topItem = topItem;
   listboxSync( listBox );
   ListBoxDisplay( listBox );
}

// Move the list while the thumb of the scroll bar is dragged with the left mouse button, until the
// button goes up, as xBase does
static void listboxDrag( ListBox *listBox )
{
   ScrollBar *bar = listBox->vScroll;
   int        previous = MRow();
   int        key;
   int        row;
   int        wanted;

   while( ( key = Inkey( 0, INKEY_MOVE | INKEY_LUP ) ) != K_LBUTTONUP )
   {
      if( key != K_MOUSEMOVE )
         continue;

      row = MRow();
      row = IIF( row <= bar->start, bar->start + 1, row );
      row = IIF( row >= bar->end, bar->end - 1, row );
      if( row == previous || bar->barLength < 2 )
         continue;

      wanted = ( int )( ( ( double )( bar->thumbPos + row - previous ) * ( bar->total - bar->barLength - 2 ) + 2 * bar->barLength + 1 - bar->total ) / ( bar->barLength - 1 ) );
      wanted = IIF( wanted < 1, 1, IIF( wanted > bar->total, bar->total, wanted ) );
      for( int count = wanted - bar->current; count > 0; --count )
         listboxMove( listBox, 1 );

      for( int count = bar->current - wanted; count > 0; --count )
         listboxMove( listBox, -1 );

      previous = row;
   }
}

// Take the input focus away: fBlock is called, a drop-down list closes, the list box is drawn and
// the cursor shape comes back
xBool ListBoxKillFocus( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( !listBox->hasFocus )
      return T;

   listBox->hasFocus = F;
   if( listBox->fBlock )
      listBox->fBlock( listBox );

   DispBegin();
   ListBoxClose( listBox );
   ListBoxDisplay( listBox );
   DispEnd();
   SetCursor( listBox->cursor );

   return T;
}

// Select the item after the selected one (the first one when none is selected); at the last item
// nothing changes; only with the input focus
xBool ListBoxNextItem( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( listBox->hasFocus && listBox->itemCount > 0 && listBox->buffer < listBox->itemCount )
      listboxChange( listBox, IIF( listBox->buffer < 1, 1, listBox->buffer + 1 ) );

   return T;
}

// Select the item before the selected one (the first one when none is selected); at the first
// item nothing changes; only with the input focus
xBool ListBoxPrevItem( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( listBox->hasFocus && listBox->itemCount > 0 )
      listboxChange( listBox, IIF( listBox->buffer > 1, listBox->buffer - 1, 1 ) );

   return T;
}

// Scroll the list as ScrollBarHitTest() tells: HTSCROLLUNITDEC and HTSCROLLUNITINC one item up or
// down, HTSCROLLBLOCKDEC and HTSCROLLBLOCKINC one window, HTSCROLLTHUMBDRAG follows the mouse
// until the left button goes up; the selected item stays; other values do nothing
xBool ListBoxScroll( ListBox *listBox, int method )
{
   if( !listBox )
      return F;

   switch( method )
   {
   case HTSCROLLUNITDEC:
      listboxMove( listBox, -1 );
      break;

   case HTSCROLLUNITINC:
      listboxMove( listBox, 1 );
      break;

   case HTSCROLLBLOCKDEC:
      listboxMove( listBox, -listboxVisibleRows( listBox ) );
      break;

   case HTSCROLLBLOCKINC:
      listboxMove( listBox, listboxVisibleRows( listBox ) );
      break;

   case HTSCROLLTHUMBDRAG:
      if( listBox->vScroll )
         listboxDrag( listBox );
      break;

   default:
      break;
   }

   return T;
}

// Select the item at position, from 1: the list scrolls to show it, is drawn and sBlock is
// called; it works without the focus too; F when position is not in the list
xBool ListBoxSelect( ListBox *listBox, int position )
{
   if( !listBox || position < 1 || position > listBox->itemCount )
      return F;

   listboxChange( listBox, position );

   return T;
}

// Give the input focus: the cursor is hidden, the list box is drawn with the focus colors and
// fBlock is called
xBool ListBoxSetFocus( ListBox *listBox )
{
   if( !listBox )
      return F;

   if( listBox->hasFocus )
      return T;

   listBox->cursor = SetCursor( SC_NONE );
   listBox->hasFocus = T;
   ListBoxDisplay( listBox );
   if( listBox->fBlock )
      listBox->fBlock( listBox );

   return T;
}

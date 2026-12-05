/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-sidebar.c
 *
 */

/* A menu at the side of the screen, from its row down to the last screen row, MaxRow(): a title,
   a line under it, then the items, three rows each; a group opens its items under it; the list
   scrolls when it is longer than the screen; not in xBase */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"

/* The width when none is given */
#define SIDEBAR_WIDTH   23

/* The rows of the title, a blank row and the line above the items; the rows of one item */
#define SIDEBAR_HEADER  4
#define SIDEBAR_ROWS    3

/* The defaults: the colors with the first colors of SetColor(), the parts of SetColor() otherwise
   (unselected, enhanced, standard, unselected, background) */
#define SIDEBAR_COLOR   "W+/B,N/BG,B/W,W+/B,N+/B"

static const int sidebarParts[ 5 ] = { 5, 2, 1, 5, 4 };

/* ---------------------------------------------------------------------------------------------
   Sidebar: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a Sidebar object, its texts and its items with their submenus
void SidebarFree( Sidebar *sidebar )
{
   if( !sidebar )
      return;

   for( int i = 0; i < sidebar->itemCount; ++i )
      MenuItemFree( sidebar->items[ i ] );

   xfree( sidebar->items );
   xfree( sidebar->open );
   xfree( sidebar->title );
   xfree( sidebar->colorSpec );
   xfree( sidebar );
}

// Create a new Sidebar object at row, col, width columns wide (NIL: 23), with the title (NULL:
// none), without items; it reaches down to MaxRow() of the time of each display; instance NULL,
// or its NULL texts, keep the defaults; NULL when row or col is NIL or width is less than 1
Sidebar *SidebarNew( int row, int col, int width, const char *title, const SidebarInstance *instance )
{
   static const SidebarInstance standard;
   Sidebar                     *sidebar;

   if( width == NIL )
      width = SIDEBAR_WIDTH;

   if( row == NIL || col == NIL || width < 1 )
      return NULL;

   if( !instance )
      instance = &standard;

   sidebar = xgrabz( sizeof( Sidebar ) );
   sidebar->row = row;
   sidebar->col = col;
   sidebar->width = width;
   sidebar->title = xstrdup( IIF( title, title, "" ) );
   sidebar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( SIDEBAR_COLOR, sidebarParts, 5 ) );
   sidebar->cargo = instance->cargo;
   sidebar->first = 1;

   return sidebar;
}

/* ---------------------------------------------------------------------------------------------
   Sidebar: instance variables
   --------------------------------------------------------------------------------------------- */

// The last chosen item, from 1, counted with the items of the groups in their order; 0 when none
// was chosen or with no sidebar
int SidebarGetActive( const Sidebar *sidebar )
{
   return sidebar ? sidebar->active : 0;
}

// The cargo of the sidebar; NULL with no sidebar
void *SidebarGetCargo( const Sidebar *sidebar )
{
   return sidebar ? sidebar->cargo : NULL;
}

// The colors of the sidebar; NULL with no sidebar
const char *SidebarGetColorSpec( const Sidebar *sidebar )
{
   return sidebar ? sidebar->colorSpec : NULL;
}

// The line under the mouse or the cursor, from 1, counted with the open groups; 0 with none or
// no sidebar
int SidebarGetCurrent( const Sidebar *sidebar )
{
   return sidebar ? sidebar->current : 0;
}

// The title of the sidebar; NULL with no sidebar
const char *SidebarGetTitle( const Sidebar *sidebar )
{
   return sidebar ? sidebar->title : NULL;
}

// Set the cargo of the sidebar
xBool SidebarSetCargo( Sidebar *sidebar, void *cargo )
{
   if( !sidebar )
      return F;

   sidebar->cargo = cargo;

   return T;
}

// Set the colors of the sidebar; NULL: the default from SetColor()
xBool SidebarSetColorSpec( Sidebar *sidebar, const char *colorSpec )
{
   if( !sidebar )
      return F;

   if( colorSpec )
      classesText( &sidebar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( sidebar->colorSpec );
      sidebar->colorSpec = classesDefaultColor( SIDEBAR_COLOR, sidebarParts, 5 );
   }

   return T;
}

// Set the title of the sidebar; NULL: none; the sidebar is not drawn
xBool SidebarSetTitle( Sidebar *sidebar, const char *title )
{
   if( !sidebar )
      return F;

   classesText( &sidebar->title, title, "" );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   Sidebar: items
   --------------------------------------------------------------------------------------------- */

// Append a menu item to the sidebar; an item with a submenu is a group, closed at first, that
// shows the items of its submenu under it when it is open; from now on the sidebar owns the item
// and SidebarFree() releases it; F when item is NULL
xBool SidebarAddItem( Sidebar *sidebar, MenuItem *item )
{
   if( !sidebar || !item )
      return F;

   if( sidebar->itemCount >= sidebar->capacity )
   {
      sidebar->capacity += 8;
      sidebar->items = xrealloc( sidebar->items, ( size_t )sidebar->capacity * sizeof( MenuItem * ) );
      sidebar->open = xrealloc( sidebar->open, ( size_t )sidebar->capacity * sizeof( xBool ) );
   }

   sidebar->open[ sidebar->itemCount ] = F;
   sidebar->items[ sidebar->itemCount++ ] = item;

   return T;
}

// The menu item at position, from 1, without the items of the groups; the sidebar still owns it;
// NULL when position is not in the sidebar
MenuItem *SidebarGetItem( const Sidebar *sidebar, int position )
{
   if( !sidebar || position < 1 || position > sidebar->itemCount )
      return NULL;

   return sidebar->items[ position - 1 ];
}

// The number of items of the sidebar, without the items of the groups; 0 with no sidebar
int SidebarGetItemCount( const Sidebar *sidebar )
{
   return sidebar ? sidebar->itemCount : 0;
}

// The submenu items shown under the item at index, from 0: those of its submenu when it is an
// open group, 0 otherwise
static int sidebarOpenCount( const Sidebar *sidebar, int index )
{
   const MenuItem *item = sidebar->items[ index ];

   return sidebar->open[ index ] && item->popUp ? item->popUp->itemCount : 0;
}

// The number of lines shown now: every item and the items of the open groups
static int sidebarLineCount( const Sidebar *sidebar )
{
   int count = 0;

   for( int i = 0; i < sidebar->itemCount; ++i )
      count += 1 + sidebarOpenCount( sidebar, i );

   return count;
}

// What the line, from 1, shows: the item into item, from 1, and into sub the item of its
// submenu, from 1, or 0 for the item itself; F when line is not shown
static xBool sidebarLine( const Sidebar *sidebar, int line, int *item, int *sub )
{
   if( line < 1 )
      return F;

   for( int i = 0; i < sidebar->itemCount; ++i )
   {
      int open = sidebarOpenCount( sidebar, i );

      if( line <= 1 + open )
      {
         *item = i + 1;
         *sub = line - 1;
         return T;
      }

      line -= 1 + open;
   }

   return F;
}

// The menu item that the line, from 1, shows, with the item into index, from 1, and the item of
// its submenu into sub, from 1, or 0 for the item itself; NULL when line is not shown
static MenuItem *sidebarLineItem( const Sidebar *sidebar, int line, int *index, int *sub )
{
   MenuItem *item;

   if( !sidebarLine( sidebar, line, index, sub ) )
      return NULL;

   item = sidebar->items[ *index - 1 ];

   return *sub > 0 ? item->popUp->items[ *sub - 1 ] : item;
}

// T: the line, from 1, can be chosen (shown, enabled, not a separator)
static xBool sidebarSelectable( const Sidebar *sidebar, int line )
{
   int             index;
   int             sub;
   const MenuItem *item = sidebarLineItem( sidebar, line, &index, &sub );

   return item && item->enabled && strcmp( item->caption, MENU_SEPARATOR ) != 0;
}

/* ---------------------------------------------------------------------------------------------
   Sidebar: display
   --------------------------------------------------------------------------------------------- */

// How many lines fit between the line under the title and MaxRow() of this moment
static int sidebarVisible( const Sidebar *sidebar )
{
   int rows = MaxRow() - sidebar->row - SIDEBAR_HEADER + 1;

   return IIF( rows > 0, rows / SIDEBAR_ROWS, 0 );
}

// The first visible line, from 1: the one of the sidebar, moved back when the lines after it do
// not fill the place any more
static int sidebarFirst( const Sidebar *sidebar )
{
   int last = sidebarLineCount( sidebar ) - sidebarVisible( sidebar ) + 1;
   int first = IIF( sidebar->first < last, sidebar->first, last );

   return IIF( first > 1, first, 1 );
}

// Write text at row, col cut or filled with spaces to width characters, without the first '&'
// when accel is T; nothing below MaxRow() or with no width
static void sidebarWrite( int row, int col, const char *text, xBool accel, int width, const char *color )
{
   char *fit;

   if( width < 1 || row > MaxRow() )
      return;

   fit = classesFit( text, accel, width );
   classesWrite( row, col, fit, color );
   xfree( fit );
}

// The text repeated count times; xfree() releases it
static char *sidebarRepeat( const char *text, int count )
{
   size_t length = strlen( text );
   char  *repeat = xgrab( length * ( size_t )IIF( count > 0, count, 0 ) + 1 );

   for( int i = 0; i < count; ++i )
      memcpy( repeat + length * ( size_t )i, text, length );

   repeat[ length * ( size_t )IIF( count > 0, count, 0 ) ] = 0;

   return repeat;
}

// Draw the line, from 1, on the three rows from top: the item at col + 2, a group with "▾" when
// it is closed and "▴" when it is open, an item of a group at col + 3 after "▸ ", a separator as
// a line across the width; held down in color 3, under the mouse or the cursor in color 2, a
// disabled item in color 5, the others in color 1
static void sidebarDrawLine( const Sidebar *sidebar, int line, int top )
{
   const MenuItem *item;
   char            color[ CLRSTR_LEN ];
   int             index;
   int             sub;
   int             width = sidebar->width;
   int             colorIndex = 1;

   if( ( item = sidebarLineItem( sidebar, line, &index, &sub ) ) == NULL )
      return;

   if( strcmp( item->caption, MENU_SEPARATOR ) != 0 )
   {
      if( !item->enabled )
         colorIndex = 5;
      else if( line == sidebar->pressed )
         colorIndex = 3;
      else if( line == sidebar->current )
         colorIndex = 2;
   }

   classesColor( sidebar->colorSpec, colorIndex, color, sizeof( color ) );
   for( int row = top; row < top + SIDEBAR_ROWS; ++row )
      sidebarWrite( row, sidebar->col, "", F, width, color );

   if( strcmp( item->caption, MENU_SEPARATOR ) == 0 )
   {
      char *rule = sidebarRepeat( MENU_SEPARATOR, width );

      sidebarWrite( top + 1, sidebar->col, rule, F, width, color );
      xfree( rule );
   }
   else if( sub > 0 )
   {
      char *text = xgrab( strlen( item->caption ) + 8 );

      snprintf( text, strlen( item->caption ) + 8, "▸ %s", item->caption );
      sidebarWrite( top + 1, sidebar->col + 3, text, T, width - 4, color );
      xfree( text );
   }
   else if( item->popUp )
   {
      sidebarWrite( top + 1, sidebar->col + 2, item->caption, T, width - 5, color );
      if( width >= 4 )
         sidebarWrite( top + 1, sidebar->col + width - 3, IIF( sidebar->open[ index - 1 ], "▴", "▾" ), F, 1, color );
   }
   else
      sidebarWrite( top + 1, sidebar->col + 2, item->caption, T, width - 3, color );
}

// Draw the sidebar from its row down to MaxRow() of this moment: the title at col + 2 and the line
// under it in color 4, then the lines from the first visible one, three rows each, and below them
// the empty place in color 1; the list scrolls back when its end does not fill the place any more
xBool SidebarDisplay( Sidebar *sidebar )
{
   char  color[ CLRSTR_LEN ];
   char *rule;
   int   lines;
   int   last;

   if( !sidebar )
      return F;

   lines = sidebarLineCount( sidebar );
   if( sidebar->current > lines )
      sidebar->current = 0;

   if( sidebar->pressed > lines )
      sidebar->pressed = 0;

   sidebar->first = sidebarFirst( sidebar );
   last = sidebar->first + sidebarVisible( sidebar ) - 1;
   last = IIF( last < lines, last, lines );

   DispBegin();
   classesColor( sidebar->colorSpec, 4, color, sizeof( color ) );
   for( int row = sidebar->row; row < sidebar->row + SIDEBAR_HEADER - 1; ++row )
      sidebarWrite( row, sidebar->col, "", F, sidebar->width, color );

   sidebarWrite( sidebar->row + 1, sidebar->col + 2, sidebar->title, F, sidebar->width - 2, color );
   rule = sidebarRepeat( MENU_SEPARATOR, sidebar->width );
   sidebarWrite( sidebar->row + SIDEBAR_HEADER - 1, sidebar->col, rule, F, sidebar->width, color );
   xfree( rule );

   classesColor( sidebar->colorSpec, 1, color, sizeof( color ) );
   for( int row = sidebar->row + SIDEBAR_HEADER; row <= MaxRow(); ++row )
      sidebarWrite( row, sidebar->col, "", F, sidebar->width, color );

   for( int line = sidebar->first; line <= last; ++line )
      sidebarDrawLine( sidebar, line, sidebar->row + SIDEBAR_HEADER + ( line - sidebar->first ) * SIDEBAR_ROWS );

   DispEnd();

   return T;
}

// The line, from 1, counted with the open groups, shown at the screen position row, col of this
// moment; HTNOWHERE on the title, below the last line or outside the columns of the sidebar
int SidebarHitTest( const Sidebar *sidebar, int row, int col )
{
   int top;
   int line;

   if( !sidebar || col < sidebar->col || col >= sidebar->col + sidebar->width || row > MaxRow() )
      return HTNOWHERE;

   top = sidebar->row + SIDEBAR_HEADER;
   if( row < top || ( row - top ) / SIDEBAR_ROWS >= sidebarVisible( sidebar ) )
      return HTNOWHERE;

   line = sidebarFirst( sidebar ) + ( row - top ) / SIDEBAR_ROWS;

   return IIF( line <= sidebarLineCount( sidebar ), line, HTNOWHERE );
}

/* ---------------------------------------------------------------------------------------------
   Sidebar: the keys and the mouse
   --------------------------------------------------------------------------------------------- */

// The next line, from 1, that can be chosen after line in the direction step (1 or -1), from the
// other end after the last one; from line 0 the first one (step 1) or the last one (step -1); 0
// when there is none
static int sidebarStep( const Sidebar *sidebar, int line, int step )
{
   int count = sidebarLineCount( sidebar );

   for( int i = 0; i < count; ++i )
   {
      line += step;
      if( line < 1 )
         line = count;
      else if( line > count )
         line = 1;

      if( sidebarSelectable( sidebar, line ) )
         return line;
   }

   return 0;
}

// Scroll the list so that the current line is visible
static void sidebarShow( Sidebar *sidebar )
{
   int visible = sidebarVisible( sidebar );

   if( sidebar->current == 0 || visible == 0 )
      return;

   if( sidebar->current < sidebar->first )
      sidebar->first = sidebar->current;
   else if( sidebar->current > sidebar->first + visible - 1 )
      sidebar->first = sidebar->current - visible + 1;
}

// The line under the mouse becomes current (0 off the lines, on a disabled item or a separator);
// the sidebar is drawn again when current changes or draw is T
static void sidebarHover( Sidebar *sidebar, xBool draw )
{
   int line = SidebarHitTest( sidebar, MRow(), MCol() );
   int current = IIF( sidebarSelectable( sidebar, line ), line, 0 );

   if( current != sidebar->current || draw )
   {
      sidebar->current = current;
      SidebarDisplay( sidebar );
   }
}

// Choose the line, from 1, that can be chosen: a group opens or closes and gives F; an item
// becomes the active one, counted with the items of the groups, the sidebar is drawn, then the
// block of the item gets it and its id goes into id (may be NULL), T; the sidebar is not used
// after the block, which may change or release it
static xBool sidebarChoose( Sidebar *sidebar, int line, int *id )
{
   int       index;
   int       sub;
   int       itemId;
   MenuItem *item = sidebarLineItem( sidebar, line, &index, &sub );

   if( sub == 0 && item->popUp )
   {
      sidebar->open[ index - 1 ] = !sidebar->open[ index - 1 ];
      SidebarDisplay( sidebar );
      return F;
   }

   sidebar->active = IIF( sub > 0, sub, 1 );
   for( int i = 0; i < index - 1; ++i )
   {
      const MenuItem *before = sidebar->items[ i ];

      sidebar->active += before->popUp ? before->popUp->itemCount : 1;
   }

   SidebarDisplay( sidebar );

   itemId = item->id;
   if( item->block )
      item->block( item );

   if( id )
      *id = itemId;

   return T;
}

// Give a key of Inkey() to the sidebar, from the loop of the program: a move of the mouse lights
// the line under it; the left button down chooses the line under it at once and shows it held
// down until the button is up (the second click of a double click chooses an item again but does
// not open or close the group again); the wheel over the lines scrolls them; Up and Down move the
// light to the line before or after, from the other end after the last one, Home and End to the
// first and the last line, the list scrolls with it; Enter chooses the lit line; K_RESIZE draws
// the sidebar again for the new size of the screen. A group that is chosen opens or closes; an
// item that is chosen becomes the active one, calls its block and gives its id in id (may be NULL;
// 0 when no item was chosen); the sidebar is not drawn again after the block. T when an item was
// chosen. The mask of Inkey() must let K_MOUSEMOVE, K_LBUTTONDOWN, K_LBUTTONUP, the wheel and
// K_RESIZE through (INKEY_MOVE, INKEY_LDOWN, INKEY_LUP, INKEY_MWHEEL, INKEY_GTEVENT)
xBool SidebarApplyKey( Sidebar *sidebar, int key, int *id )
{
   int line;
   int index;
   int sub;

   if( id )
      *id = 0;

   if( !sidebar )
      return F;

   switch( key )
   {
   case K_RESIZE:
      sidebar->pressed = 0;
      SidebarDisplay( sidebar );
      return F;

   case K_MOUSEMOVE:
      sidebarHover( sidebar, F );
      return F;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      line = SidebarHitTest( sidebar, MRow(), MCol() );
      if( !sidebarSelectable( sidebar, line ) )
         return F;

      if( key == K_LDBLCLK && sidebarLineItem( sidebar, line, &index, &sub )->popUp && sub == 0 )
         return F;

      sidebar->current = line;
      sidebar->pressed = line;
      return sidebarChoose( sidebar, line, id );

   case K_LBUTTONUP:
      if( sidebar->pressed != 0 )
      {
         sidebar->pressed = 0;
         SidebarDisplay( sidebar );
      }

      return F;

   case K_MWFORWARD:
   case K_MWBACKWARD:
      if( SidebarHitTest( sidebar, MRow(), MCol() ) == HTNOWHERE )
         return F;

      sidebar->first = sidebarFirst( sidebar ) + IIF( key == K_MWFORWARD, -1, 1 );
      sidebar->first = sidebarFirst( sidebar );
      sidebarHover( sidebar, T );
      return F;

   case K_UP:
   case K_DOWN:
   case K_HOME:
   case K_END:
      if( key == K_UP || key == K_DOWN )
         line = sidebarStep( sidebar, sidebar->current, IIF( key == K_UP, -1, 1 ) );
      else
         line = sidebarStep( sidebar, 0, IIF( key == K_HOME, 1, -1 ) );

      if( line != 0 )
      {
         sidebar->current = line;
         sidebarShow( sidebar );
         SidebarDisplay( sidebar );
      }

      return F;

   case K_ENTER:
      if( !sidebarSelectable( sidebar, sidebar->current ) )
         return F;

      return sidebarChoose( sidebar, sidebar->current, id );
   }

   return F;
}

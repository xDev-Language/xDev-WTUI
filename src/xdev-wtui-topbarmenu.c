/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-topbarmenu.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected, enhanced, background, enhanced, standard, border), as in PopUpMenu */
#define TOPBAR_COLOR "N/W,W/N,W+/W,W+/N,N+/W,W/N"

static const int topbarParts[ 6 ] = { 5, 2, 4, 2, 1, 3 };

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a TopBarMenu object, its texts and its items with their submenus
void TopBarFree( TopBarMenu *topBar )
{
   if( !topBar )
      return;

   for( int i = 0; i < topBar->itemCount; ++i )
      MenuItemFree( topBar->items[ i ] );

   xfree( topBar->items );
   xfree( topBar->colorSpec );
   xfree( topBar );
}

// Create a new TopBarMenu object on the screen row from column left to right, without items and
// without a selected item; instance NULL, or its NULL texts, keep the defaults; NULL when row,
// left or right is NIL
TopBarMenu *TopBarNew( int row, int left, int right, const TopBarInstance *instance )
{
   static const TopBarInstance standard;
   TopBarMenu                 *topBar;

   if( row == NIL || left == NIL || right == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   topBar = xgrabz( sizeof( TopBarMenu ) );
   topBar->row = row;
   topBar->left = left;
   topBar->right = right;
   topBar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( TOPBAR_COLOR, topbarParts, 6 ) );
   topBar->cargo = instance->cargo;

   return topBar;
}

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: helpers
   --------------------------------------------------------------------------------------------- */

// The first selectable item (enabled, not a separator) from position from, step 1 or -1; 0 when
// there is none
static int topbarSelectable( const TopBarMenu *topBar, int from, int step )
{
   for( int position = from; position >= 1 && position <= topBar->itemCount; position += step )
   {
      const MenuItem *item = topBar->items[ position - 1 ];

      if( item->enabled && strcmp( item->caption, MENU_SEPARATOR ) != 0 )
         return position;
   }

   return 0;
}

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: instance variables
   --------------------------------------------------------------------------------------------- */

// The cargo of the menu; NULL with no menu
void *TopBarGetCargo( const TopBarMenu *topBar )
{
   return topBar ? topBar->cargo : NULL;
}

// The colors of the menu; NULL with no menu
const char *TopBarGetColorSpec( const TopBarMenu *topBar )
{
   return topBar ? topBar->colorSpec : NULL;
}

// The selected item, from 1; 0 with none or no menu
int TopBarGetCurrent( const TopBarMenu *topBar )
{
   return topBar ? topBar->current : 0;
}

// The number of items of the menu; 0 with no menu
int TopBarGetItemCount( const TopBarMenu *topBar )
{
   return topBar ? topBar->itemCount : 0;
}

// The left screen column of the menu; 0 with no menu
int TopBarGetLeft( const TopBarMenu *topBar )
{
   return topBar ? topBar->left : 0;
}

// The right screen column of the menu; 0 with no menu
int TopBarGetRight( const TopBarMenu *topBar )
{
   return topBar ? topBar->right : 0;
}

// The screen row of the menu; 0 with no menu
int TopBarGetRow( const TopBarMenu *topBar )
{
   return topBar ? topBar->row : 0;
}

// Set the cargo of the menu
xBool TopBarSetCargo( TopBarMenu *topBar, void *cargo )
{
   if( !topBar )
      return F;

   topBar->cargo = cargo;

   return T;
}

// Set the colors of the menu; NULL: the default from SetColor()
xBool TopBarSetColorSpec( TopBarMenu *topBar, const char *colorSpec )
{
   if( !topBar )
      return F;

   if( colorSpec )
      classesText( &topBar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( topBar->colorSpec );
      topBar->colorSpec = classesDefaultColor( TOPBAR_COLOR, topbarParts, 6 );
   }

   return T;
}

// Set the selected item, from 1 (0: none); the menu is not drawn; F for a position not in the
// menu, a disabled item or a separator
xBool TopBarSetCurrent( TopBarMenu *topBar, int current )
{
   if( !topBar || ( current != 0 && topbarSelectable( topBar, current, 1 ) != current ) )
      return F;

   topBar->current = current;

   return T;
}

// Set the left screen column of the menu
xBool TopBarSetLeft( TopBarMenu *topBar, int left )
{
   if( !topBar )
      return F;

   topBar->left = left;

   return T;
}

// Set the right screen column of the menu
xBool TopBarSetRight( TopBarMenu *topBar, int right )
{
   if( !topBar )
      return F;

   topBar->right = right;

   return T;
}

// Set the screen row of the menu
xBool TopBarSetRow( TopBarMenu *topBar, int row )
{
   if( !topBar )
      return F;

   topBar->row = row;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: items
   --------------------------------------------------------------------------------------------- */

// Put item into the items at index, from 0; the items grow when they are full
static void topbarInsert( TopBarMenu *topBar, int index, MenuItem *item )
{
   if( topBar->itemCount >= topBar->capacity )
   {
      topBar->capacity += 8;
      topBar->items = xrealloc( topBar->items, ( size_t )topBar->capacity * sizeof( MenuItem * ) );
   }

   memmove( &topBar->items[ index + 1 ], &topBar->items[ index ], ( size_t )( topBar->itemCount - index ) * sizeof( MenuItem * ) );
   topBar->items[ index ] = item;
   ++topBar->itemCount;
}

// Append a menu item to the menu; from now on the menu owns it and TopBarFree() releases it; F
// when item is NULL
xBool TopBarAddItem( TopBarMenu *topBar, MenuItem *item )
{
   if( !topBar || !item )
      return F;

   topbarInsert( topBar, topBar->itemCount, item );

   return T;
}

// Remove the menu item at position, from 1, and release it with its submenu; the current item
// after it moves left, the current item itself gives its place to the next selectable one (the
// previous one when there is none after it; 0 when there is none at all); F when position is not
// in the menu
xBool TopBarDelItem( TopBarMenu *topBar, int position )
{
   if( !topBar || position < 1 || position > topBar->itemCount )
      return F;

   MenuItemFree( topBar->items[ position - 1 ] );
   memmove( &topBar->items[ position - 1 ], &topBar->items[ position ], ( size_t )( topBar->itemCount - position ) * sizeof( MenuItem * ) );
   --topBar->itemCount;
   if( position < topBar->current )
      --topBar->current;
   else if( position == topBar->current )
   {
      topBar->current = topbarSelectable( topBar, position, 1 );
      if( topBar->current == 0 )
         topBar->current = topbarSelectable( topBar, position - 1, -1 );
   }

   return T;
}

// The menu item at position, from 1; the menu still owns it; NULL when position is not in the
// menu
MenuItem *TopBarGetItem( const TopBarMenu *topBar, int position )
{
   if( !topBar || position < 1 || position > topBar->itemCount )
      return NULL;

   return topBar->items[ position - 1 ];
}

// Insert a menu item at position, from 1 to itemCount; the items from there move right and the
// menu owns the new one; F when item is NULL or position is not in the menu, then the item stays
// with the caller
xBool TopBarInsItem( TopBarMenu *topBar, int position, MenuItem *item )
{
   if( !topBar || !item || position < 1 || position > topBar->itemCount )
      return F;

   topbarInsert( topBar, position - 1, item );
   if( position <= topBar->current )
      ++topBar->current;

   return T;
}

// Replace the menu item at position, from 1, with item; the menu owns item and releases the old
// one, but not a submenu that item took over from it; F when item is NULL or position is not in
// the menu, then the item stays with the caller
xBool TopBarSetItem( TopBarMenu *topBar, int position, MenuItem *item )
{
   MenuItem *old;

   if( !topBar || !item || position < 1 || position > topBar->itemCount )
      return F;

   old = topBar->items[ position - 1 ];
   if( old != item )
   {
      if( old->popUp == item->popUp )
         old->popUp = NULL;

      MenuItemFree( old );
      topBar->items[ position - 1 ] = item;
   }

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: display
   --------------------------------------------------------------------------------------------- */

// The width of the item at position, from 1: the caption without '&' between two spaces
static int topbarWidth( const TopBarMenu *topBar, int position )
{
   return classesCaptionLength( topBar->items[ position - 1 ]->caption ) + 2;
}

// The screen column of the item at position, from 1: the items follow each other from left; an
// item that would pass right is moved left to end at right
static int topbarColumn( const TopBarMenu *topBar, int position )
{
   int col = topBar->left;

   for( int i = 1; i <= position; ++i )
   {
      int width = topbarWidth( topBar, i );

      if( col > topBar->right - width + 1 )
         col = topBar->right - width + 1;

      if( i < position )
         col += width;
   }

   return col;
}

// Draw the menu on its row: the row from left to right in color 1, then every item as its caption
// between two spaces; the current item in colors 2 and 4, a disabled one in color 5, the others
// in colors 1 and 3; the submenu of an item is placed below it
xBool TopBarDisplay( TopBarMenu *topBar )
{
   char  color[ CLRSTR_LEN ];
   char  accelColor[ CLRSTR_LEN ];
   int   width;
   char *blank;

   if( !topBar )
      return F;

   width = topBar->right - topBar->left + 1;
   width = IIF( width > 0, width, 0 );
   blank = xgrab( ( size_t )width + 1 );
   memset( blank, ' ', ( size_t )width );
   blank[ width ] = 0;
   DispBegin();
   classesWrite( topBar->row, topBar->left, blank, classesColor( topBar->colorSpec, 1, color, sizeof( color ) ) );
   xfree( blank );
   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      const MenuItem *item = topBar->items[ position - 1 ];
      int             col = topbarColumn( topBar, position );

      if( position == topBar->current )
      {
         classesColor( topBar->colorSpec, 2, color, sizeof( color ) );
         classesColor( topBar->colorSpec, 4, accelColor, sizeof( accelColor ) );
      }
      else if( !item->enabled )
      {
         classesColor( topBar->colorSpec, 5, color, sizeof( color ) );
         snprintf( accelColor, sizeof( accelColor ), "%s", color );
      }
      else
      {
         classesColor( topBar->colorSpec, 1, color, sizeof( color ) );
         classesColor( topBar->colorSpec, 3, accelColor, sizeof( accelColor ) );
      }

      classesWrite( topBar->row, col, " ", color );
      classesDrawCaption( topBar->row, col + 1, item->caption, color, accelColor );
      classesWrite( topBar->row, col + topbarWidth( topBar, position ) - 1, " ", color );
      if( item->popUp )
      {
         item->popUp->top = topBar->row + 1;
         item->popUp->left = col;
         item->popUp->bottom = NIL;
         item->popUp->right = NIL;
      }
   }

   DispEnd();

   return T;
}

// Where the screen position row, col is on the menu: the item from 1; HTNOWHERE elsewhere
int TopBarHitTest( const TopBarMenu *topBar, int row, int col )
{
   if( !topBar || row != topBar->row )
      return HTNOWHERE;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      int itemCol = topbarColumn( topBar, position );

      if( col >= itemCol && col < itemCol + topbarWidth( topBar, position ) )
         return position;
   }

   return HTNOWHERE;
}

/* ---------------------------------------------------------------------------------------------
   TopBarMenu: selection
   --------------------------------------------------------------------------------------------- */

// The first item, from 1, whose accelerator key ('&' in the caption) is the letter or digit of
// the Alt key key (K_ALT_A... K_ALT_Z, K_ALT_1... K_ALT_0); 0 when there is none or for another
// key
int TopBarGetAccel( const TopBarMenu *topBar, int key )
{
   char letter = classesAltLetter( key );

   if( !topBar || !letter )
      return 0;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      if( classesIsAccel( topBar->items[ position - 1 ]->caption, ( unsigned char )letter ) )
         return position;
   }

   return 0;
}

// The first selectable item, from 1; 0 when there is none
int TopBarGetFirst( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, 1, 1 ) : 0;
}

// The last selectable item, from 1; 0 when there is none
int TopBarGetLast( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->itemCount, -1 ) : 0;
}

// The next selectable item after the current one, from 1; 0 when there is none
int TopBarGetNext( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->current + 1, 1 ) : 0;
}

// The previous selectable item before the current one, from 1; 0 when there is none
int TopBarGetPrev( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->current - 1, -1 ) : 0;
}

// Make the item at position, from 1, the current one (0: none); the menu is not drawn; F for a
// position not in the menu, a disabled item or a separator
xBool TopBarSelect( TopBarMenu *topBar, int position )
{
   return TopBarSetCurrent( topBar, position );
}

// The first item, from 1, whose shortcut key is key; 0 when there is none or key is 0; xBase
// documents no getShortct() for TopBarMenu, but the menu system of xBase uses it
int TopBarGetShortct( const TopBarMenu *topBar, int key )
{
   if( !topBar || key == 0 )
      return 0;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      if( topBar->items[ position - 1 ]->shortcut == key )
         return position;
   }

   return 0;
}

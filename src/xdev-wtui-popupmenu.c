/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-popupmenu.c
 *
 */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-box.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected, enhanced, background, enhanced, standard, border), and the border with
   the characters of the separators */
#define POPUP_COLOR  "N/W,W/N,W+/W,W+/N,N+/W,W/N"
#define POPUP_BORDER B_SINGLE SEPARATOR_SINGLE

static const int popupParts[ 6 ] = { 5, 2, 4, 2, 1, 3 };

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a PopUpMenu object, its texts, its items with their submenus and the saved screen
void PopUpFree( PopUpMenu *popUp )
{
   if( !popUp )
      return;

   for( int i = 0; i < popUp->itemCount; ++i )
      MenuItemFree( popUp->items[ i ] );

   xfree( popUp->items );
   xfree( popUp->border );
   xfree( popUp->colorSpec );
   xfree( popUp->screen );
   xfree( popUp );
}

// T when the border has 0 or 11 characters
static xBool popupBorderValid( const char *border )
{
   int length = classesLength( border );

   return IIF( length == 0 || length == 11, T, F );
}

// Create a new PopUpMenu object, closed and without items; every coordinate may be NIL, and then
// the first display places the menu by the other coordinates or in the middle of the screen;
// instance NULL, or its NULL texts, keep the defaults (a border not of 0 or 11 characters gives
// the default border)
PopUpMenu *PopUpNew( int top, int left, int bottom, int right, const PopUpInstance *instance )
{
   static const PopUpInstance standard;
   PopUpMenu                 *popUp = xgrabz( sizeof( PopUpMenu ) );

   if( !instance )
      instance = &standard;

   popUp->top = top;
   popUp->left = left;
   popUp->bottom = bottom;
   popUp->right = right;
   popUp->border = xstrdup( IIF( instance->border && popupBorderValid( instance->border ), instance->border, POPUP_BORDER ) );
   popUp->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( POPUP_COLOR, popupParts, 6 ) );
   popUp->cargo = instance->cargo;

   return popUp;
}

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: instance variables
   --------------------------------------------------------------------------------------------- */

// The border of the menu: "" or 11 characters, the box and the separator; NULL with no menu
const char *PopUpGetBorder( const PopUpMenu *popUp )
{
   return popUp ? popUp->border : NULL;
}

// The bottom screen row of the menu; NIL until the first display when not given; 0 with no menu
int PopUpGetBottom( const PopUpMenu *popUp )
{
   return popUp ? popUp->bottom : 0;
}

// The cargo of the menu; NULL with no menu
void *PopUpGetCargo( const PopUpMenu *popUp )
{
   return popUp ? popUp->cargo : NULL;
}

// The colors of the menu; NULL with no menu
const char *PopUpGetColorSpec( const PopUpMenu *popUp )
{
   return popUp ? popUp->colorSpec : NULL;
}

// The selected item, from 1; 0 when the menu is closed or with no menu
int PopUpGetCurrent( const PopUpMenu *popUp )
{
   return popUp ? popUp->current : 0;
}

// The number of items of the menu; 0 with no menu
int PopUpGetItemCount( const PopUpMenu *popUp )
{
   return popUp ? popUp->itemCount : 0;
}

// The left screen column of the menu; NIL until the first display when not given; 0 with no
// menu
int PopUpGetLeft( const PopUpMenu *popUp )
{
   return popUp ? popUp->left : 0;
}

// The right screen column of the menu; NIL until the first display when not given; 0 with no
// menu
int PopUpGetRight( const PopUpMenu *popUp )
{
   return popUp ? popUp->right : 0;
}

// The top screen row of the menu; NIL until the first display when not given; 0 with no menu
int PopUpGetTop( const PopUpMenu *popUp )
{
   return popUp ? popUp->top : 0;
}

// The width needed by the widest item inside the border: the caption without '&', the check
// mark column and the mark of a submenu; 0 with no items or no menu
int PopUpGetWidth( const PopUpMenu *popUp )
{
   int width = 0;

   if( !popUp )
      return 0;

   for( int i = 0; i < popUp->itemCount; ++i )
   {
      const MenuItem *item = popUp->items[ i ];
      int             itemWidth = classesCaptionLength( item->caption ) + IIF( item->popUp, 3, 2 );

      width = IIF( itemWidth > width, itemWidth, width );
   }

   return width;
}

// Set the border of the menu: "" or 11 characters, the box and the separator (NULL: the default
// B_SINGLE SEPARATOR_SINGLE); F for another length
xBool PopUpSetBorder( PopUpMenu *popUp, const char *border )
{
   if( !popUp || ( border && !popupBorderValid( border ) ) )
      return F;

   classesText( &popUp->border, border, POPUP_BORDER );

   return T;
}

// Set the bottom screen row of the menu; NIL: placed by the next display
xBool PopUpSetBottom( PopUpMenu *popUp, int bottom )
{
   if( !popUp )
      return F;

   popUp->bottom = bottom;

   return T;
}

// Set the cargo of the menu
xBool PopUpSetCargo( PopUpMenu *popUp, void *cargo )
{
   if( !popUp )
      return F;

   popUp->cargo = cargo;

   return T;
}

// Set the colors of the menu; NULL: the default from SetColor()
xBool PopUpSetColorSpec( PopUpMenu *popUp, const char *colorSpec )
{
   if( !popUp )
      return F;

   if( colorSpec )
      classesText( &popUp->colorSpec, colorSpec, NULL );
   else
   {
      xfree( popUp->colorSpec );
      popUp->colorSpec = classesDefaultColor( POPUP_COLOR, popupParts, 6 );
   }

   return T;
}

// Set the left screen column of the menu; NIL: placed by the next display
xBool PopUpSetLeft( PopUpMenu *popUp, int left )
{
   if( !popUp )
      return F;

   popUp->left = left;

   return T;
}

// Set the right screen column of the menu; NIL: placed by the next display
xBool PopUpSetRight( PopUpMenu *popUp, int right )
{
   if( !popUp )
      return F;

   popUp->right = right;

   return T;
}

// Set the top screen row of the menu; NIL: placed by the next display
xBool PopUpSetTop( PopUpMenu *popUp, int top )
{
   if( !popUp )
      return F;

   popUp->top = top;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: helpers
   --------------------------------------------------------------------------------------------- */

// T when the caption of item is MENU_SEPARATOR
static xBool popupIsSeparator( const MenuItem *item )
{
   return strcmp( item->caption, MENU_SEPARATOR ) == 0;
}

// The first selectable item (enabled, not a separator) from position from, step 1 or -1; 0 when
// there is none
static int popupSelectable( const PopUpMenu *popUp, int from, int step )
{
   for( int position = from; position >= 1 && position <= popUp->itemCount; position += step )
   {
      const MenuItem *item = popUp->items[ position - 1 ];

      if( item->enabled && !popupIsSeparator( item ) )
         return position;
   }

   return 0;
}

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: items
   --------------------------------------------------------------------------------------------- */

// Put item into the items at index, from 0; the items grow when they are full
static void popupInsert( PopUpMenu *popUp, int index, MenuItem *item )
{
   if( popUp->itemCount >= popUp->capacity )
   {
      popUp->capacity += 8;
      popUp->items = xrealloc( popUp->items, ( size_t )popUp->capacity * sizeof( MenuItem * ) );
   }

   memmove( &popUp->items[ index + 1 ], &popUp->items[ index ], ( size_t )( popUp->itemCount - index ) * sizeof( MenuItem * ) );
   popUp->items[ index ] = item;
   ++popUp->itemCount;
}

// Append a menu item to the menu; from now on the menu owns it and PopUpFree() releases it; F
// when item is NULL
xBool PopUpAddItem( PopUpMenu *popUp, MenuItem *item )
{
   if( !popUp || !item )
      return F;

   popupInsert( popUp, popUp->itemCount, item );

   return T;
}

// Remove the menu item at position, from 1, and release it with its submenu; the current item
// after it moves up, the current item itself gives its place to the next selectable one (the
// previous one when there is none after it; 0 when there is none at all); F when position is not
// in the menu
xBool PopUpDelItem( PopUpMenu *popUp, int position )
{
   if( !popUp || position < 1 || position > popUp->itemCount )
      return F;

   MenuItemFree( popUp->items[ position - 1 ] );
   memmove( &popUp->items[ position - 1 ], &popUp->items[ position ], ( size_t )( popUp->itemCount - position ) * sizeof( MenuItem * ) );
   --popUp->itemCount;
   if( position < popUp->current )
      --popUp->current;
   else if( position == popUp->current )
   {
      popUp->current = popupSelectable( popUp, position, 1 );
      if( popUp->current == 0 )
         popUp->current = popupSelectable( popUp, position - 1, -1 );
   }

   return T;
}

// The menu item at position, from 1; the menu still owns it; NULL when position is not in the
// menu
MenuItem *PopUpGetItem( const PopUpMenu *popUp, int position )
{
   if( !popUp || position < 1 || position > popUp->itemCount )
      return NULL;

   return popUp->items[ position - 1 ];
}

// Insert a menu item at position, from 1 to itemCount; the items from there move down and the
// menu owns the new one; F when item is NULL or position is not in the menu, then the item stays
// with the caller
xBool PopUpInsItem( PopUpMenu *popUp, int position, MenuItem *item )
{
   if( !popUp || !item || position < 1 || position > popUp->itemCount )
      return F;

   popupInsert( popUp, position - 1, item );
   if( position <= popUp->current )
      ++popUp->current;

   return T;
}

// Replace the menu item at position, from 1, with item; the menu owns item and releases the old
// one, but not a submenu that item took over from it; F when item is NULL or position is not in
// the menu, then the item stays with the caller
xBool PopUpSetItem( PopUpMenu *popUp, int position, MenuItem *item )
{
   MenuItem *old;

   if( !popUp || !item || position < 1 || position > popUp->itemCount )
      return F;

   old = popUp->items[ position - 1 ];
   if( old != item )
   {
      if( old->popUp == item->popUp )
         old->popUp = NULL;

      MenuItemFree( old );
      popUp->items[ position - 1 ] = item;
   }

   return T;
}

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: display
   --------------------------------------------------------------------------------------------- */

// The characters from, count of them, of the border into out (room for count * 4 + 1 bytes);
// spaces with a border "", or fill when fill is not NULL
static void popupBorder( const PopUpMenu *popUp, int from, int count, const char *fill, char *out )
{
   char letter[ 5 ];

   *out = 0;
   for( int i = 0; i < count; ++i )
   {
      if( *popUp->border )
         classesCharAt( popUp->border, from + i, letter );
      else
         snprintf( letter, sizeof( letter ), "%s", IIF( fill, fill, " " ) );

      strcat( out, letter );
   }
}

// Place the menu: a NIL top or left follows bottom or right, or centers the menu; bottom and
// right follow the items; the menu is moved to stay on the screen
static void popupPlace( PopUpMenu *popUp )
{
   int width = PopUpGetWidth( popUp );
   int height = popUp->itemCount;

   if( popUp->top == NIL )
      popUp->top = IIF( popUp->bottom == NIL, ( MaxRow() + 1 - ( height + 2 ) ) / 2, popUp->bottom - height - 1 );

   if( popUp->left == NIL )
      popUp->left = IIF( popUp->right == NIL, ( MaxCol() + 1 - ( width + 2 ) ) / 2, popUp->right - width - 1 );

   if( popUp->top + height + 1 > MaxRow() )
      popUp->top = MaxRow() - height - 1;

   if( popUp->left + width + 1 > MaxCol() )
      popUp->left = MaxCol() - width - 1;

   popUp->top = IIF( popUp->top < 0, 0, popUp->top );
   popUp->left = IIF( popUp->left < 0, 0, popUp->left );
   popUp->bottom = popUp->top + height + 1;
   popUp->right = popUp->left + width + 1;
}

// Draw the separator at row: the left, middle and right characters of the border in the border
// color; a border "" draws MENU_SEPARATOR between spaces
static void popupSeparator( const PopUpMenu *popUp, int row, int width, const char *color )
{
   char  end[ 5 ];
   char  middle[ 5 ];
   char *line = xgrab( ( size_t )width * 4 + 1 );

   popupBorder( popUp, 8, 1, NULL, end );
   classesWrite( row, popUp->left, end, color );
   popupBorder( popUp, 9, 1, MENU_SEPARATOR, middle );
   *line = 0;
   for( int i = 0; i < width; ++i )
      strcat( line, middle );

   classesWrite( row, popUp->left + 1, line, color );
   popupBorder( popUp, 10, 1, NULL, end );
   classesWrite( row, popUp->right, end, color );
   xfree( line );
}

// Draw the item at position, from 1, on its row: the check mark, the caption with its
// accelerator key and the mark of a submenu; the current item in colors 2 and 4, a disabled one
// in color 5, the others in colors 1 and 3; a submenu is placed right of the item
static void popupItem( const PopUpMenu *popUp, int position, int width )
{
   const MenuItem *item = popUp->items[ position - 1 ];
   int             row = popUp->top + position;
   char            color[ CLRSTR_LEN ];
   char            accelColor[ CLRSTR_LEN ];
   char            mark[ 5 ];
   char           *blank = xgrab( ( size_t )width + 1 );

   if( position == popUp->current )
   {
      classesColor( popUp->colorSpec, 2, color, sizeof( color ) );
      classesColor( popUp->colorSpec, 4, accelColor, sizeof( accelColor ) );
   }
   else if( !item->enabled )
   {
      classesColor( popUp->colorSpec, 5, color, sizeof( color ) );
      snprintf( accelColor, sizeof( accelColor ), "%s", color );
   }
   else
   {
      classesColor( popUp->colorSpec, 1, color, sizeof( color ) );
      classesColor( popUp->colorSpec, 3, accelColor, sizeof( accelColor ) );
   }

   memset( blank, ' ', ( size_t )width );
   blank[ width ] = 0;
   classesWrite( row, popUp->left + 1, blank, color );
   xfree( blank );
   if( item->checked )
   {
      classesCharAt( item->style, 0, mark );
      classesWrite( row, popUp->left + 1, mark, color );
   }

   classesDrawCaption( row, popUp->left + 2, item->caption, color, accelColor );
   if( item->popUp )
   {
      classesCharAt( item->style, 1, mark );
      classesWrite( row, popUp->right - 1, mark, color );
      item->popUp->top = row;
      item->popUp->left = popUp->right + 1;
      item->popUp->bottom = NIL;
      item->popUp->right = NIL;
   }
}

// Close an open menu: with closeChild not F (NIL: T) the open submenu of the current item is
// closed first, and so on down; the screen under the menu comes back and current is 0; nothing
// for a closed menu
xBool PopUpClose( PopUpMenu *popUp, int closeChild )
{
   PopUpMenu *child;

   if( !popUp )
      return F;

   if( !popUp->isOpen )
      return T;

   if( closeChild != F && popUp->current >= 1 && popUp->current <= popUp->itemCount )
   {
      child = popUp->items[ popUp->current - 1 ]->popUp;
      if( child && child->isOpen )
         PopUpClose( child, closeChild );
   }

   if( popUp->screen )
      RestScreen( popUp->screenTop, popUp->screenLeft, popUp->screenBottom, popUp->screenRight, popUp->screen );

   xfree( popUp->screen );
   popUp->screen = NULL;
   popUp->isOpen = F;
   popUp->current = 0;

   return T;
}

// Draw an open menu: the border in color 6, then every item on its row, a separator in color 6;
// nothing for a closed menu
xBool PopUpDisplay( PopUpMenu *popUp )
{
   char frame[ 8 * 4 + 1 ];
   char color[ CLRSTR_LEN ];
   int  width;

   if( !popUp )
      return F;

   if( !popUp->isOpen )
      return T;

   popupPlace( popUp );
   width = popUp->right - popUp->left - 1;
   classesColor( popUp->colorSpec, 6, color, sizeof( color ) );
   popupBorder( popUp, 0, 8, NULL, frame );
   DispBegin();
   DispBox( popUp->top, popUp->left, popUp->bottom, popUp->right, frame, color );
   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( popupIsSeparator( popUp->items[ position - 1 ] ) )
         popupSeparator( popUp, popUp->top + position, width, color );
      else
         popupItem( popUp, position, width );
   }

   DispEnd();

   return T;
}

// Where the screen position row, col is on an open menu: the item from 1, HTSEPARATOR on a
// separator, HTTOPLEFT... HTLEFT on the border; HTNOWHERE outside the menu or when it is closed
int PopUpHitTest( const PopUpMenu *popUp, int row, int col )
{
   int hit;

   if( !popUp || !popUp->isOpen )
      return HTNOWHERE;

   hit = classesFrameHit( popUp->top, popUp->left, popUp->bottom, popUp->right, row, col );
   if( hit != HTNOWHERE )
      return hit;

   if( row <= popUp->top || row >= popUp->bottom || col <= popUp->left || col >= popUp->right )
      return HTNOWHERE;

   return IIF( popupIsSeparator( popUp->items[ row - popUp->top - 1 ] ), HTSEPARATOR, row - popUp->top );
}

// T when the menu is open: after PopUpOpen() and before PopUpClose()
xBool PopUpIsOpen( const PopUpMenu *popUp )
{
   return popUp ? popUp->isOpen : F;
}

// Open a closed menu: it is placed, the screen under it is saved and it is drawn; nothing for an
// open menu
xBool PopUpOpen( PopUpMenu *popUp )
{
   if( !popUp )
      return F;

   if( popUp->isOpen )
      return T;

   popupPlace( popUp );
   popUp->screenTop = popUp->top;
   popUp->screenLeft = popUp->left;
   popUp->screenBottom = popUp->bottom;
   popUp->screenRight = popUp->right;
   popUp->screen = SaveScreen( popUp->screenTop, popUp->screenLeft, popUp->screenBottom, popUp->screenRight );
   popUp->isOpen = T;
   PopUpDisplay( popUp );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   PopUpMenu: selection
   --------------------------------------------------------------------------------------------- */

// The first item, from 1, whose accelerator key ('&' in the caption) is key, upper or lower case;
// 0 when there is none
int PopUpGetAccel( const PopUpMenu *popUp, int key )
{
   if( !popUp )
      return 0;

   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( classesIsAccel( popUp->items[ position - 1 ]->caption, key ) )
         return position;
   }

   return 0;
}

// The first selectable item, from 1; 0 when there is none
int PopUpGetFirst( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, 1, 1 ) : 0;
}

// The last selectable item, from 1; 0 when there is none
int PopUpGetLast( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->itemCount, -1 ) : 0;
}

// The next selectable item after the current one, from 1; 0 when there is none
int PopUpGetNext( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->current + 1, 1 ) : 0;
}

// The previous selectable item before the current one, from 1; 0 when there is none
int PopUpGetPrev( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->current - 1, -1 ) : 0;
}

// The first item, from 1, whose shortcut key is key; 0 when there is none or key is 0
int PopUpGetShortct( const PopUpMenu *popUp, int key )
{
   if( !popUp || key == 0 )
      return 0;

   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( popUp->items[ position - 1 ]->shortcut == key )
         return position;
   }

   return 0;
}

// Make the item at position, from 1, the current one (0: none); the menu is not drawn; F for a
// position not in the menu, a disabled item or a separator
xBool PopUpSelect( PopUpMenu *popUp, int position )
{
   if( !popUp )
      return F;

   if( position != 0 && popupSelectable( popUp, position, 1 ) != position )
      return F;

   popUp->current = position;

   return T;
}

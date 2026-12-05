/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-buttonbar.c
 *
 */

/* A row of buttons on the last screen row, MaxRow(), across its whole width; the buttons share the
   width and follow a change of the screen size; not in xBase */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"

/* The defaults: the colors with the first colors of SetColor(), the parts of SetColor() otherwise
   (unselected, enhanced, standard, enhanced, background) */
#define BUTTONBAR_COLOR "N/BG,N/W,W/N,W+/N,N+/BG"

static const int buttonbarParts[ 5 ] = { 5, 2, 1, 2, 4 };

/* ---------------------------------------------------------------------------------------------
   ButtonBar: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a ButtonBar object, its texts and its items
void ButtonBarFree( ButtonBar *buttonBar )
{
   if( !buttonBar )
      return;

   for( int i = 0; i < buttonBar->itemCount; ++i )
      MenuItemFree( buttonBar->items[ i ] );

   xfree( buttonBar->items );
   xfree( buttonBar->colorSpec );
   xfree( buttonBar );
}

// Create a new ButtonBar object without items and without a button under the mouse; it is drawn on
// the row MaxRow() from column 0 to MaxCol() of the time of each display; instance NULL, or its
// NULL texts, keep the defaults
ButtonBar *ButtonBarNew( const ButtonBarInstance *instance )
{
   static const ButtonBarInstance standard;
   ButtonBar                     *buttonBar = xgrabz( sizeof( ButtonBar ) );

   if( !instance )
      instance = &standard;

   buttonBar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( BUTTONBAR_COLOR, buttonbarParts, 5 ) );
   buttonBar->cargo = instance->cargo;

   return buttonBar;
}

/* ---------------------------------------------------------------------------------------------
   ButtonBar: helpers
   --------------------------------------------------------------------------------------------- */

// T: position is a button of the bar that can be chosen (enabled, not a separator)
static xBool buttonbarSelectable( const ButtonBar *buttonBar, int position )
{
   const MenuItem *item;

   if( position < 1 || position > buttonBar->itemCount )
      return F;

   item = buttonBar->items[ position - 1 ];

   return item->enabled && strcmp( item->caption, MENU_SEPARATOR ) != 0;
}

/* ---------------------------------------------------------------------------------------------
   ButtonBar: instance variables
   --------------------------------------------------------------------------------------------- */

// The cargo of the bar; NULL with no bar
void *ButtonBarGetCargo( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->cargo : NULL;
}

// The colors of the bar; NULL with no bar
const char *ButtonBarGetColorSpec( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->colorSpec : NULL;
}

// The button under the mouse, from 1; 0 with none or no bar
int ButtonBarGetCurrent( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->current : 0;
}

// The number of buttons of the bar; 0 with no bar
int ButtonBarGetItemCount( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->itemCount : 0;
}

// Set the cargo of the bar
xBool ButtonBarSetCargo( ButtonBar *buttonBar, void *cargo )
{
   if( !buttonBar )
      return F;

   buttonBar->cargo = cargo;

   return T;
}

// Set the colors of the bar; NULL: the default from SetColor()
xBool ButtonBarSetColorSpec( ButtonBar *buttonBar, const char *colorSpec )
{
   if( !buttonBar )
      return F;

   if( colorSpec )
      classesText( &buttonBar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( buttonBar->colorSpec );
      buttonBar->colorSpec = classesDefaultColor( BUTTONBAR_COLOR, buttonbarParts, 5 );
   }

   return T;
}

/* ---------------------------------------------------------------------------------------------
   ButtonBar: items
   --------------------------------------------------------------------------------------------- */

// Append a menu item to the bar as a button; from now on the bar owns it and ButtonBarFree()
// releases it; F when item is NULL or has a submenu, then the item stays with the caller
xBool ButtonBarAddItem( ButtonBar *buttonBar, MenuItem *item )
{
   if( !buttonBar || !item || item->popUp )
      return F;

   if( buttonBar->itemCount >= buttonBar->capacity )
   {
      buttonBar->capacity += 8;
      buttonBar->items = xrealloc( buttonBar->items, ( size_t )buttonBar->capacity * sizeof( MenuItem * ) );
   }

   buttonBar->items[ buttonBar->itemCount++ ] = item;

   return T;
}

// The menu item of the button at position, from 1; the bar still owns it; NULL when position is
// not in the bar
MenuItem *ButtonBarGetItem( const ButtonBar *buttonBar, int position )
{
   if( !buttonBar || position < 1 || position > buttonBar->itemCount )
      return NULL;

   return buttonBar->items[ position - 1 ];
}

/* ---------------------------------------------------------------------------------------------
   ButtonBar: display
   --------------------------------------------------------------------------------------------- */

// The width of the button at position, from 1, when count buttons share total columns: the same
// for all, one more for the first ones while the rest of the division lasts
static int buttonbarWidth( int count, int total, int position )
{
   return total / count + IIF( position <= total % count, 1, 0 );
}

// The screen column of the button at position, from 1, when count buttons share total columns
static int buttonbarColumn( int count, int total, int position )
{
   int extra = total % count;

   return ( position - 1 ) * ( total / count ) + IIF( position - 1 < extra, position - 1, extra );
}

// The label of the shortcut key into label: "F1" to "F12", "^A" to "^Z"; "" for another key
static void buttonbarLabel( int key, char *label, size_t size )
{
   if( key == K_F1 )
      snprintf( label, size, "F1" );
   else if( key <= K_F2 && key >= K_F10 )
      snprintf( label, size, "F%d", 1 - key );
   else if( key == K_F11 || key == K_F12 )
      snprintf( label, size, "F%d", IIF( key == K_F11, 11, 12 ) );
   else if( key >= K_CTRL_A && key <= K_CTRL_Z )
      snprintf( label, size, "^%c", 'A' + key - K_CTRL_A );
   else
      *label = 0;
}

// Draw the button at position, from 1, at col and width on row
static void buttonbarButton( const ButtonBar *buttonBar, int position, int row, int col, int width )
{
   const MenuItem *item = buttonBar->items[ position - 1 ];
   char            color[ CLRSTR_LEN ];
   char            labelColor[ CLRSTR_LEN ];
   char            label[ 8 ];
   int             length;
   char           *text;

   if( strcmp( item->caption, MENU_SEPARATOR ) == 0 )
   {
      text = classesFit( "", F, width );
      classesWrite( row, col, text, classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) ) );
      xfree( text );
      return;
   }

   if( !item->enabled )
   {
      classesColor( buttonBar->colorSpec, 5, color, sizeof( color ) );
      snprintf( labelColor, sizeof( labelColor ), "%s", color );
   }
   else if( position == buttonBar->current )
   {
      classesColor( buttonBar->colorSpec, 2, color, sizeof( color ) );
      classesColor( buttonBar->colorSpec, 4, labelColor, sizeof( labelColor ) );
   }
   else
   {
      classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) );
      classesColor( buttonBar->colorSpec, 3, labelColor, sizeof( labelColor ) );
   }

   buttonbarLabel( item->shortcut, label, sizeof( label ) );
   length = IIF( ( int )strlen( label ) < width, ( int )strlen( label ), width );
   label[ length ] = 0;
   if( length > 0 )
      classesWrite( row, col, label, labelColor );

   if( width > length )
   {
      text = classesFit( item->caption, T, width - length );
      classesWrite( row, col + length, text, color );
      xfree( text );
   }
}

// Draw the bar on the row MaxRow() from column 0 to MaxCol() of this moment: the buttons share the
// width, each one is the label of its shortcut key and its caption from the left; the button under
// the mouse in colors 2 and 4, a disabled one in color 5, the others in colors 1 and 3, a separator
// as an empty place; a bar without buttons is the row in color 1
xBool ButtonBarDisplay( ButtonBar *buttonBar )
{
   int row = MaxRow();
   int total = MaxCol() + 1;

   if( !buttonBar )
      return F;

   DispBegin();
   if( buttonBar->itemCount == 0 )
   {
      char  color[ CLRSTR_LEN ];
      char *text = classesFit( "", F, total );

      classesWrite( row, 0, text, classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) ) );
      xfree( text );
   }

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      int width = buttonbarWidth( buttonBar->itemCount, total, position );

      if( width > 0 )
         buttonbarButton( buttonBar, position, row, buttonbarColumn( buttonBar->itemCount, total, position ), width );
   }

   DispEnd();

   return T;
}

// Where the screen position row, col is on the bar of this moment: the button from 1; HTNOWHERE
// off the row MaxRow(), outside 0 to MaxCol() or with no buttons
int ButtonBarHitTest( const ButtonBar *buttonBar, int row, int col )
{
   int total = MaxCol() + 1;

   if( !buttonBar || buttonBar->itemCount == 0 || row != MaxRow() || col < 0 || col >= total )
      return HTNOWHERE;

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      int start = buttonbarColumn( buttonBar->itemCount, total, position );

      if( col >= start && col < start + buttonbarWidth( buttonBar->itemCount, total, position ) )
         return position;
   }

   return HTNOWHERE;
}

/* ---------------------------------------------------------------------------------------------
   ButtonBar: the keys and the mouse
   --------------------------------------------------------------------------------------------- */

// Run the button at position, from 1: its block gets its item; its id into id (may be NULL); the
// bar is not used after the block, which may change or release it
static void buttonbarRun( const ButtonBar *buttonBar, int position, int *id )
{
   MenuItem *item = buttonBar->items[ position - 1 ];
   int       itemId = item->id;

   if( item->block )
      item->block( item );

   if( id )
      *id = itemId;
}

// The button under the mouse becomes current (0 off the bar, on a disabled button or a separator);
// the bar is drawn again when current changes or draw is T; the button under the mouse from HitTest
static int buttonbarHover( ButtonBar *buttonBar, xBool draw )
{
   int hit = ButtonBarHitTest( buttonBar, MRow(), MCol() );
   int current = IIF( hit != HTNOWHERE && buttonbarSelectable( buttonBar, hit ), hit, 0 );

   if( current != buttonBar->current || draw )
   {
      buttonBar->current = current;
      ButtonBarDisplay( buttonBar );
   }

   return hit;
}

// The first enabled button, from 1, whose shortcut key is key; 0 when there is none or key is 0
int ButtonBarGetShortct( const ButtonBar *buttonBar, int key )
{
   if( !buttonBar || key == 0 )
      return 0;

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      if( buttonBar->items[ position - 1 ]->shortcut == key && buttonbarSelectable( buttonBar, position ) )
         return position;
   }

   return 0;
}

// Give a key of Inkey() to the bar, from the loop of the program: a move of the mouse lights the
// button under it; the left button down and up on the same button runs it; the shortcut key of an
// enabled button runs it; K_RESIZE draws the bar again for the new size of the screen. A button
// that runs calls its block and gives its id in id (may be NULL; 0 when nothing ran); the bar is
// not drawn again after the block. T when the key was the bar's: a mouse event on its row or a
// shortcut key; F for K_RESIZE, so that the program sees it too, and for any other key. The mask
// of Inkey() must let K_MOUSEMOVE, K_LBUTTONDOWN, K_LBUTTONUP and K_RESIZE through (INKEY_MOVE,
// INKEY_LDOWN, INKEY_LUP, INKEY_GTEVENT)
xBool ButtonBarApplyKey( ButtonBar *buttonBar, int key, int *id )
{
   int position;
   int hit;

   if( id )
      *id = 0;

   if( !buttonBar )
      return F;

   switch( key )
   {
   case K_RESIZE:
      buttonBar->pressed = 0;
      buttonbarHover( buttonBar, T );
      return F;

   case K_MOUSEMOVE:
      return buttonbarHover( buttonBar, F ) != HTNOWHERE;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      hit = buttonbarHover( buttonBar, F );
      buttonBar->pressed = buttonBar->current;
      return hit != HTNOWHERE;

   case K_LBUTTONUP:
      position = buttonBar->pressed;
      buttonBar->pressed = 0;
      hit = buttonbarHover( buttonBar, F );
      if( position != 0 && position == buttonBar->current )
         buttonbarRun( buttonBar, position, id );

      return hit != HTNOWHERE;

   default:
      if( ( position = ButtonBarGetShortct( buttonBar, key ) ) == 0 )
         return F;

      buttonbarRun( buttonBar, position, id );
      return T;
   }
}

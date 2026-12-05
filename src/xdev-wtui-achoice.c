/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-achoice.c
 *
 */

/* AChoice(): a pop-up menu of texts in a window of the screen; the item under the highlight is
   chosen with Enter, Esc gives up; a user function may take over the keys */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-achoice.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

/* The state of one AChoice() */
typedef struct
{
   const char  **items;
   const xBool  *selectable;   /* NULL: every item can be selected */
   int           top;
   int           left;
   int           bottom;
   int           right;
   int           rows;         /* the rows of the window */
   int           cols;         /* the columns of the window */
   int           count;        /* the items of the list */
   int           first;        /* the first item that can be selected, from 1; 0: none */
   int           last;         /* the last item that can be selected, from 1 */
   int           pos;          /* the highlighted item, from 1; 0: none */
   int           atTop;        /* the item on the top row of the window, from 1 */
   int           mode;         /* the mode for the user function after the last key */
   char          standard[ CLRSTR_LEN ];
   char          enhanced[ CLRSTR_LEN ];
   char          unselected[ CLRSTR_LEN ];
} AChoiceList;

/* ---------------------------------------------------------------------------------------------
   AChoice: helpers
   --------------------------------------------------------------------------------------------- */

// The value kept between low and high
static int achoiceBetween( int low, int value, int high )
{
   value = IIF( value > low, value, low );

   return IIF( value < high, value, high );
}

// T: the item at pos, from 1, is in the list and can be selected
static xBool achoiceSelectable( const AChoiceList *list, int pos )
{
   if( pos < 1 || pos > list->count )
      return F;

   return !list->selectable || list->selectable[ pos - 1 ];
}

// Find the first and the last item that can be selected; AC_NOITEM when there is none, AC_IDLE
// otherwise
static int achoiceLimits( AChoiceList *list )
{
   list->first = 0;
   list->last = 0;
   for( int pos = 1; pos <= list->count; ++pos )
   {
      if( achoiceSelectable( list, pos ) )
      {
         if( list->first == 0 )
            list->first = pos;

         list->last = pos;
      }
   }

   return IIF( list->first == 0, AC_NOITEM, AC_IDLE );
}

/* ---------------------------------------------------------------------------------------------
   AChoice: display
   --------------------------------------------------------------------------------------------- */

// Draw the item at pos, from 1, on its row of the window, filled with spaces to the width: in the
// enhanced color when highlight is T, in the standard color when it can be selected, in the
// unselected color otherwise; the cursor stays on the highlighted item
static void achoiceLine( const AChoiceList *list, int pos, xBool highlight )
{
   int         row = list->top + pos - list->atTop;
   const char *color;
   char       *text;

   if( pos < list->atTop || row > list->bottom )
      return;

   if( highlight )
      color = list->enhanced;
   else
      color = IIF( achoiceSelectable( list, pos ), list->standard, list->unselected );

   text = classesFit( list->items[ pos - 1 ], F, list->cols );
   classesWrite( row, list->left, text, color );
   xfree( text );
   if( highlight )
      SetPos( row, list->left );
}

// Draw the rows of the window from the item atTop: the items, the highlight on pos, and empty
// rows in the standard color below the last item
static void achoicePage( const AChoiceList *list )
{
   char *blank = classesFit( "", F, list->cols );

   DispBegin();
   for( int i = 0; i < list->rows; ++i )
   {
      int pos = list->atTop + i;

      if( pos <= list->count )
         achoiceLine( list, pos, pos == list->pos );
      else
         classesWrite( list->top + i, list->left, blank, list->standard );
   }

   if( list->pos > 0 )
      SetPos( list->top + list->pos - list->atTop, list->left );

   DispEnd();
   xfree( blank );
}

/* ---------------------------------------------------------------------------------------------
   AChoice: moving the highlight
   --------------------------------------------------------------------------------------------- */

// The top item that shows the most items above pos with pos still in the window
static int achoiceLowest( const AChoiceList *list )
{
   return MAX( list->pos - list->rows + 1, 1 );
}

// The top item that shows the most items below pos with pos still in the window and no empty rows
// at the bottom when the list is long enough
static int achoiceHighest( const AChoiceList *list )
{
   return MAX( MIN( list->pos, list->count - list->rows + 1 ), 1 );
}

// Show the list from the item atTop; the window is drawn again only when it changes
static void achoiceScroll( AChoiceList *list, int atTop )
{
   if( atTop != list->atTop )
   {
      list->atTop = atTop;
      achoicePage( list );
   }
}

// Move the highlight to pos, from 1: in the window only the two lines are drawn again, otherwise
// the list scrolls to show pos on the top row (above the window) or the bottom row (below it)
static void achoiceMove( AChoiceList *list, int pos )
{
   if( pos == list->pos )
      return;

   if( pos >= list->atTop && pos <= list->atTop + list->rows - 1 )
   {
      DispBegin();
      achoiceLine( list, list->pos, F );
      list->pos = pos;
      achoiceLine( list, list->pos, T );
      DispEnd();
      return;
   }

   list->atTop = IIF( pos < list->atTop, pos, pos - list->rows + 1 );
   list->pos = pos;
   achoicePage( list );
}

// Put pos, from 1, and atTop and draw the window; atTop is moved so that pos is in the window
static void achoiceJump( AChoiceList *list, int pos, int atTop )
{
   list->pos = pos;
   if( pos < atTop )
      atTop = pos;
   else if( pos > atTop + list->rows - 1 )
      atTop = pos - list->rows + 1;

   list->atTop = MAX( atTop, 1 );
   achoicePage( list );
}

// An attempt to move above the first item that can be selected: the items above it show as far
// as the window allows; AC_HITTOP
static int achoiceHitTop( AChoiceList *list )
{
   if( list->atTop > achoiceLowest( list ) )
      achoiceScroll( list, achoiceLowest( list ) );

   return AC_HITTOP;
}

// An attempt to move below the last item that can be selected: the items below it show as far as
// the window allows; AC_HITBOTTOM
static int achoiceHitBottom( AChoiceList *list )
{
   if( list->atTop < achoiceHighest( list ) )
      achoiceScroll( list, achoiceHighest( list ) );

   return AC_HITBOTTOM;
}

// Up: the item before that can be selected
static int achoiceUp( AChoiceList *list )
{
   int pos = list->pos - 1;

   if( list->pos == list->first )
      return achoiceHitTop( list );

   while( !achoiceSelectable( list, pos ) )
      --pos;

   achoiceMove( list, pos );

   return AC_IDLE;
}

// Down: the item after that can be selected
static int achoiceDown( AChoiceList *list )
{
   int pos = list->pos + 1;

   if( list->pos == list->last )
      return achoiceHitBottom( list );

   while( !achoiceSelectable( list, pos ) )
      ++pos;

   achoiceMove( list, pos );

   return AC_IDLE;
}

// Home and Ctrl+PgUp: the first item of the menu; on it already the items above it show, and
// AC_HITTOP when they show already
static int achoiceHome( AChoiceList *list )
{
   if( list->pos == list->first )
   {
      if( list->atTop == achoiceLowest( list ) )
         return AC_HITTOP;

      achoiceScroll( list, achoiceLowest( list ) );
      return AC_IDLE;
   }

   achoiceJump( list, list->first, MIN( list->first, MAX( list->count - list->rows + 1, 1 ) ) );

   return AC_IDLE;
}

// End and Ctrl+PgDn: the last item of the menu; on it already the items below it show, and
// AC_HITBOTTOM when they show already
static int achoiceEnd( AChoiceList *list )
{
   if( list->pos == list->last )
   {
      if( list->atTop == achoiceHighest( list ) )
         return AC_HITBOTTOM;

      achoiceScroll( list, achoiceHighest( list ) );
      return AC_IDLE;
   }

   if( list->last <= list->atTop + list->rows - 1 )
      achoiceMove( list, list->last );
   else
      achoiceJump( list, list->last, list->last - list->rows + 1 );

   return AC_IDLE;
}

// Ctrl+Home: the first item of the window that can be selected; on the first item of the menu
// as Home
static int achoiceWindowTop( AChoiceList *list )
{
   int pos = MAX( list->atTop, list->first );

   if( list->pos == list->first )
      return achoiceHome( list );

   while( !achoiceSelectable( list, pos ) )
      ++pos;

   achoiceMove( list, pos );

   return AC_IDLE;
}

// Ctrl+End: the last item of the window that can be selected; on the last item of the menu as
// End, and AC_HITBOTTOM on the last item of the list
static int achoiceWindowBottom( AChoiceList *list )
{
   int pos = MIN( MIN( list->atTop + list->rows - 1, list->count ), list->last );

   if( list->pos == list->last )
      return IIF( list->pos == list->count, AC_HITBOTTOM, achoiceEnd( list ) );

   while( !achoiceSelectable( list, pos ) )
      --pos;

   achoiceMove( list, pos );

   return AC_IDLE;
}

// PgUp: a page up, the rows of the window less one; the highlight and the list move together,
// the highlight stops on the first item
static int achoicePageUp( AChoiceList *list )
{
   int step = MAX( list->rows - 1, 1 );
   int pos = MAX( list->pos - step, list->first );

   if( list->pos == list->first )
      return achoiceHitTop( list );

   while( !achoiceSelectable( list, pos ) )
      --pos;

   achoiceJump( list, pos, MAX( list->atTop - step, 1 ) );

   return AC_IDLE;
}

// PgDn: a page down, the rows of the window less one; the highlight and the list move together,
// the highlight stops on the last item
static int achoicePageDown( AChoiceList *list )
{
   int step = MAX( list->rows - 1, 1 );
   int pos = MIN( list->pos + step, list->last );

   if( list->pos == list->last )
      return achoiceHitBottom( list );

   while( !achoiceSelectable( list, pos ) )
      ++pos;

   achoiceJump( list, pos, MIN( list->atTop + step, MAX( list->count - list->rows + 1, 1 ) ) );

   return AC_IDLE;
}

// The first character of text in upper case, the same with every locale; 0 for an empty text
static uint32_t achoiceInitial( const char *text )
{
   size_t   offset = 0;
   uint32_t character = 0;

   if( *text )
      utf8Decode( text, strlen( text ), &offset, &character );

   return transformUpper( character );
}

// The next item after the highlight, from the top again after the last one, that can be selected
// and begins with the letter of key, upper and lower case alike; 0 when there is none
static int achoiceLetter( const AChoiceList *list, int key )
{
   uint32_t letter = achoiceInitial( GtKeyChar( key ) );

   if( letter == 0 )
      return 0;

   for( int i = 1; i < list->count; ++i )
   {
      int pos = ( list->pos - 1 + i ) % list->count + 1;

      if( achoiceSelectable( list, pos ) && achoiceInitial( list->items[ pos - 1 ] ) == letter )
         return pos;
   }

   return 0;
}

// Move the highlight to the next item that begins with the letter of key, when there is one
static void achoiceGoto( AChoiceList *list, int key )
{
   int pos = achoiceLetter( list, key );

   if( pos != 0 )
      achoiceMove( list, pos );
}

/* ---------------------------------------------------------------------------------------------
   AChoice: keys and the user function
   --------------------------------------------------------------------------------------------- */

// The end of the menu: the highlighted item turns back to the standard color; pos is 0 when
// chosen is F
static void achoiceLeave( AChoiceList *list, xBool chosen )
{
   achoiceLine( list, list->pos, F );
   if( !chosen )
      list->pos = 0;
}

// A click of the left button: on an item that can be selected the highlight moves to it, and a
// double click chooses it (with a user function it gives AC_EXCEPT instead); a click on another
// row of the window does nothing; a click outside the window gives AC_EXCEPT with a user function
// and does nothing without one. finished is set to T when the item is chosen. The mode for the
// user function
static int achoiceClick( AChoiceList *list, int key, xBool user, xBool *finished )
{
   int row = MRow();
   int col = MCol();
   int pos = list->atTop + row - list->top;

   if( row < list->top || row > list->bottom || col < list->left || col > list->right )
      return IIF( user, AC_EXCEPT, AC_IDLE );

   if( !achoiceSelectable( list, pos ) )
      return AC_IDLE;

   achoiceMove( list, pos );
   if( key == K_LDBLCLK )
   {
      if( user )
         return AC_EXCEPT;

      achoiceLeave( list, T );
      *finished = T;
   }

   return AC_IDLE;
}

// One key: Up, Down, PgUp, PgDn, Ctrl+Home, Ctrl+End, Ctrl+PgUp, Ctrl+PgDn and the left button of
// the mouse move the highlight; with a user function every other key gives AC_EXCEPT, without one
// Home and End move it too, Enter chooses, Esc, Left and Right give up and the first letter of an
// item moves to it. finished is set to T at the end. The mode for the user function
static int achoiceKey( AChoiceList *list, int key, xBool user, xBool *finished )
{
   if( key == K_LBUTTONDOWN || key == K_LDBLCLK )
      return achoiceClick( list, key, user, finished );

   switch( key )
   {
   case K_UP:
      return achoiceUp( list );

   case K_DOWN:
      return achoiceDown( list );

   case K_PGUP:
      return achoicePageUp( list );

   case K_PGDN:
      return achoicePageDown( list );

   case K_CTRL_HOME:
      return achoiceWindowTop( list );

   case K_CTRL_END:
      return achoiceWindowBottom( list );

   case K_CTRL_PGUP:
      return achoiceHome( list );

   case K_CTRL_PGDN:
      return achoiceEnd( list );
   }

   if( user )
      return AC_EXCEPT;

   switch( key )
   {
   case K_HOME:
      achoiceHome( list );
      break;

   case K_END:
      achoiceEnd( list );
      break;

   case K_ENTER:
      achoiceLeave( list, T );
      *finished = T;
      break;

   case K_ESC:
   case K_LEFT:
   case K_RIGHT:
      achoiceLeave( list, F );
      *finished = T;
      break;

   default:
      achoiceGoto( list, key );
      break;
   }

   return AC_IDLE;
}

// Call the user function with the mode of the last key, the highlighted item and its row in the
// window, from 0; in AC_IDLE only when no key waits. AC_ABORT gives up, AC_SELECT chooses, AC_GOTO
// moves to the next item that begins with the letter of the last key and calls it again in
// AC_IDLE; any other value goes on. T when the menu ends
static xBool achoiceCall( AChoiceList *list, AChoiceBlock userFunction, void *cargo )
{
   for( ;; )
   {
      int mode = list->mode;

      list->mode = AC_IDLE;
      if( mode == AC_IDLE && NextKey() != 0 )
         return F;

      switch( userFunction( mode, list->pos, list->pos - list->atTop, cargo ) )
      {
      case AC_ABORT:
         achoiceLeave( list, F );
         return T;

      case AC_SELECT:
         achoiceLeave( list, T );
         return T;

      case AC_GOTO:
         achoiceGoto( list, LastKey() );
         if( mode == AC_IDLE )
            return F;

         break;

      default:
         return F;
      }
   }
}

/* ---------------------------------------------------------------------------------------------
   AChoice
   --------------------------------------------------------------------------------------------- */

// A pop-up menu of the count texts of items (NIL: up to the first NULL; the list also ends at
// the first empty text) in the window top, left, bottom, right (NIL: 0; cut to the screen); with
// selectable (NULL: all) the items with F cannot be selected and show in the unselected color of
// SetColor(), the others in its standard color, the highlight in its enhanced color. The highlight
// starts on initial (from 1; NIL or an item that cannot be selected: the first one that can), on
// the row windowRow of the window (from 0; NIL: as high as the items below it allow). Enter
// chooses the highlighted item; Esc, Left and Right give up; Up, Down, PgUp and PgDn move the
// highlight without a wrap, Home and Ctrl+PgUp to the first item, End and Ctrl+PgDn to the last
// one, Ctrl+Home and Ctrl+End to the first and the last item of the window, the first letter of
// an item to the next item that begins with it (upper and lower case alike, from the top again
// after the last one); the list scrolls with the highlight. A click of the mouse moves the
// highlight to the item under it, a double click chooses it. With userFunction (NULL: none) only
// Up, Down, PgUp, PgDn, Ctrl+Home, Ctrl+End, Ctrl+PgUp, Ctrl+PgDn and a click on an item work by
// themselves (a double click and a click outside the window give AC_EXCEPT); the function gets
// the mode, the highlighted item, its row in the window (from 0) and cargo: AC_IDLE at the start
// and after a key when no other key waits, AC_HITTOP and AC_HITBOTTOM on an attempt to move past
// the first or the last item, AC_EXCEPT for every other key (LastKey() tells which), AC_NOITEM
// once when no item can be selected. It gives AC_ABORT, AC_SELECT, AC_CONT or AC_GOTO.
// The highlighted item turns back to the standard color at the end. The cursor is hidden while
// the menu works. A key with a block of SetKey() runs it; the block that takes the key (T) keeps it
// from the menu. The position of the chosen item in items, 0 when given up or when no item can
// be selected
int AChoice( int top, int left, int bottom, int right, const char *items[], int count, const xBool selectable[], AChoiceBlock userFunction, int initial, int windowRow, void *cargo )
{
   AChoiceList list;
   int         cursor;
   int         key;
   xBool       finished = F;

   top = IIF( top == NIL, 0, top );
   left = IIF( left == NIL, 0, left );
   bottom = IIF( bottom == NIL, 0, bottom );
   right = IIF( right == NIL, 0, right );
   bottom = IIF( bottom > MaxRow(), MaxRow(), bottom );
   right = IIF( right > MaxCol(), MaxCol(), right );

   memset( &list, 0, sizeof( list ) );
   list.items = items;
   list.selectable = selectable;
   if( items )
   {
      while( ( count == NIL || list.count < count ) && items[ list.count ] && *items[ list.count ] )
         ++list.count;
   }

   if( list.count == 0 || bottom < top || right < left )
   {
      SetPos( top, right + 1 );
      return 0;
   }

   list.top = top;
   list.left = left;
   list.bottom = bottom;
   list.right = right;
   list.rows = bottom - top + 1;
   list.cols = right - left + 1;
   classesColor( SetColor( NULL ), 1, list.standard, sizeof( list.standard ) );
   classesColor( SetColor( NULL ), 2, list.enhanced, sizeof( list.enhanced ) );
   classesColor( SetColor( NULL ), 5, list.unselected, sizeof( list.unselected ) );

   if( achoiceLimits( &list ) == AC_NOITEM )
   {
      list.atTop = 1;
      achoicePage( &list );
      if( userFunction )
         userFunction( AC_NOITEM, 0, 0, cargo );

      return 0;
   }

   list.pos = IIF( initial == NIL, list.first, achoiceBetween( list.first, initial, list.last ) );
   if( !achoiceSelectable( &list, list.pos ) )
      list.pos = list.first;

   windowRow = achoiceBetween( 0, IIF( windowRow == NIL, 0, windowRow ), list.rows - 1 );
   list.atTop = achoiceBetween( 1, list.pos - windowRow, list.count );
   if( list.atTop + list.rows - 1 > list.count )
      list.atTop = IIF( list.count - list.rows + 1 > 1, list.count - list.rows + 1, 1 );

   cursor = SetCursor( SC_NONE );
   achoicePage( &list );
   list.mode = AC_IDLE;

   for( ;; )
   {
      if( userFunction && achoiceCall( &list, userFunction, cargo ) )
         break;

      key = Inkey( 0, INKEY_KEYBOARD | INKEY_LDOWN );
      if( classesSetKey( key ) )
      {
         list.mode = AC_IDLE;
         continue;
      }

      list.mode = achoiceKey( &list, key, userFunction != NULL, &finished );
      if( finished )
         break;
   }

   SetCursor( cursor );

   return list.pos;
}

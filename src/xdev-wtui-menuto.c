/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-menuto.c
 *
 */

/* AtPrompt() and MenuTo(): a menu of prompts placed anywhere on the screen. AtPrompt() shows a
   prompt and keeps it; MenuTo() moves a highlight over the kept prompts in the order they were
   given and gives the number of the chosen one */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

/* One prompt of the menu */
typedef struct
{
   int   row;
   int   col;
   char *prompt;
   char *message;         /* NULL: none */
} MenuToPrompt;

/* The state of one MenuTo() */
typedef struct
{
   MenuToPrompt *prompts;
   int           count;
   int           choice;          /* the highlighted prompt, from 1; 0: given up */
   int           messageRow;      /* the row of the messages; 0: none */
   int           messageCol;      /* the column of the message on the screen */
   int           messageLength;   /* the characters of the message on the screen */
   xBool         center;
   char          standard[ CLRSTR_LEN ];
   char          enhanced[ CLRSTR_LEN ];
} MenuToList;

/* The prompts kept by AtPrompt() for the next MenuTo() */
static MenuToPrompt *menutoPrompts;
static int           menutoCount;
static int           menutoRoom;

/* ---------------------------------------------------------------------------------------------
   MenuTo: helpers
   --------------------------------------------------------------------------------------------- */

// The first character of text after its spaces, in upper case, the same with every locale; 0 for
// a text of spaces only
static uint32_t menutoInitial( const char *text )
{
   size_t   offset = 0;
   uint32_t character = 0;

   text = LTrim( text );
   if( *text )
      utf8Decode( text, strlen( text ), &offset, &character );

   return transformUpper( character );
}

// The first prompt that begins with the letter of key, spaces at its start skipped, upper and
// lower case alike; from 1, 0 when there is none
static int menutoLetter( const MenuToList *list, int key )
{
   uint32_t letter = menutoInitial( GtKeyChar( key ) );

   if( letter == 0 )
      return 0;

   for( int i = 0; i < list->count; ++i )
   {
      if( menutoInitial( list->prompts[ i ].prompt ) == letter )
         return i + 1;
   }

   return 0;
}

// The prompt under the mouse, from 1; 0 when there is none
static int menutoHit( const MenuToList *list )
{
   int row = MRow();
   int col = MCol();

   for( int i = 0; i < list->count; ++i )
   {
      const MenuToPrompt *item = &list->prompts[ i ];

      if( row == item->row && col >= item->col && col < item->col + Len( item->prompt ) )
         return i + 1;
   }

   return 0;
}

// Free count prompts and the array that holds them
static void menutoFree( MenuToPrompt *prompts, int count )
{
   for( int i = 0; i < count; ++i )
   {
      xfree( prompts[ i ].prompt );
      xfree( prompts[ i ].message );
   }

   xfree( prompts );
}

/* ---------------------------------------------------------------------------------------------
   MenuTo: display and keys
   --------------------------------------------------------------------------------------------- */

// Draw the prompt at pos, from 1, in the enhanced color when highlight is T, in the standard
// color otherwise
static void menutoDraw( const MenuToList *list, int pos, xBool highlight )
{
   const MenuToPrompt *item = &list->prompts[ pos - 1 ];

   DispOutAt( item->row, item->col, item->prompt, IIF( highlight, list->enhanced, list->standard ) );
}

// Clear the old message with spaces and show the message of the highlighted prompt on the row of
// the messages, at column 0 or centered; nothing when that row is 0
static void menutoMessage( MenuToList *list )
{
   const char *message;
   char       *blank;

   if( list->messageRow <= 0 )
      return;

   if( list->messageLength > 0 )
   {
      blank = classesFit( "", F, list->messageLength );
      DispOutAt( list->messageRow, list->messageCol, blank, list->standard );
      xfree( blank );
   }

   message = list->prompts[ list->choice - 1 ].message;
   message = IIF( message, message, "" );
   list->messageLength = Len( message );
   list->messageCol = IIF( list->center, MAX( ( MaxCol() - list->messageLength ) / 2, 0 ), 0 );
   DispOutAt( list->messageRow, list->messageCol, message, list->standard );
}

// One key: Down and Right move the highlight to the next prompt, Up and Left to the one before
// (past the last or the first one: to the other end with Set( _SET_WRAP ) on, otherwise it
// stays), Home and End to the first and the last one; Enter, PgUp and PgDn choose the
// highlighted prompt, Esc gives up, the first letter of a prompt chooses the first prompt that
// begins with it; a click on a prompt moves the highlight to it, a double click on a prompt
// chooses it. T when the menu ends
static xBool menutoKey( MenuToList *list, int key )
{
   int pos;

   switch( key )
   {
   case K_DOWN:
   case K_RIGHT:
      if( ++list->choice > list->count )
         list->choice = IIF( Set( _SET_WRAP, NIL ), 1, list->count );

      return F;

   case K_UP:
   case K_LEFT:
      if( --list->choice < 1 )
         list->choice = IIF( Set( _SET_WRAP, NIL ), list->count, 1 );

      return F;

   case K_HOME:
      list->choice = 1;
      return F;

   case K_END:
      list->choice = list->count;
      return F;

   case K_ENTER:
   case K_PGUP:
   case K_PGDN:
      return T;

   case K_ESC:
      list->choice = 0;
      return T;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      pos = menutoHit( list );
      if( pos == 0 )
         return F;

      list->choice = pos;
      return key == K_LDBLCLK;
   }

   pos = menutoLetter( list, key );
   if( pos == 0 )
      return F;

   list->choice = pos;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   MenuTo
   --------------------------------------------------------------------------------------------- */

// Show prompt at row, col in the standard color of SetColor() and keep it, with message (NULL:
// none), for the next MenuTo(); the cursor stays after the prompt. A prompt NULL works as ""
void AtPrompt( int row, int col, const char *prompt, const char *message )
{
   MenuToPrompt *item;
   char          standard[ CLRSTR_LEN ];

   if( menutoCount == menutoRoom )
   {
      menutoRoom = IIF( menutoRoom > 0, menutoRoom * 2, 16 );
      menutoPrompts = xrealloc( menutoPrompts, ( size_t )menutoRoom * sizeof( MenuToPrompt ) );
   }

   item = &menutoPrompts[ menutoCount++ ];
   item->row = row;
   item->col = col;
   item->prompt = xstrdup( IIF( prompt, prompt, "" ) );
   item->message = IIF( message, xstrdup( message ), NULL );

   classesColor( SetColor( NULL ), 1, standard, sizeof( standard ) );
   DispOutAt( row, col, item->prompt, standard );
}

// A menu of the prompts of AtPrompt(), in the order they were given; the list is empty again
// afterwards, and AtPrompt() while the menu works starts a new list. The highlight starts on
// choice (less than 1: the first prompt; past the last one: the last), in the enhanced color of
// SetColor() (with Set( _SET_INTENSITY ) off in the standard one), and the message of the
// highlighted prompt shows on the row of Set( _SET_MESSAGE ) (0: no messages), centered with
// Set( _SET_MCENTER ). Down and Right move to the next prompt, Up and Left to the one before,
// around the ends with Set( _SET_WRAP ); Home and End to the first and the last one; Enter, PgUp
// and PgDn choose, Esc gives up; the first letter of a prompt chooses the first prompt that begins
// with it (spaces at its start skipped, upper and lower case alike). A click of the mouse on a
// prompt moves the highlight to it, a double click chooses it. The cursor is hidden while the
// menu works (with Set( _SET_INTENSITY ) off it stays, after the highlighted prompt); the
// highlight and the message stay on the screen, and the cursor goes to MaxRow() - 1, column 0.
// A key with a block of SetKey() runs it; the block that takes the key (T) keeps it from the menu.
// The number of the chosen prompt, from 1; 0 when given up or when there is no prompt
int MenuTo( int choice )
{
   MenuToList list;
   int        cursor;
   int        shown = 0;
   int        key;
   xBool      finished = F;

   memset( &list, 0, sizeof( list ) );
   list.prompts = menutoPrompts;
   list.count = menutoCount;
   menutoPrompts = NULL;
   menutoCount = 0;
   menutoRoom = 0;

   if( list.count > 0 )
   {
      list.choice = IIF( choice < 1, 1, IIF( choice > list.count, list.count, choice ) );
      list.messageRow = Set( _SET_MESSAGE, NIL );
      list.center = Set( _SET_MCENTER, NIL ) != 0;
      classesColor( SetColor( NULL ), 1, list.standard, sizeof( list.standard ) );
      classesColor( SetColor( NULL ), IIF( Set( _SET_INTENSITY, NIL ), 2, 1 ), list.enhanced, sizeof( list.enhanced ) );
      cursor = SetCursor( IIF( Set( _SET_INTENSITY, NIL ), SC_NONE, NIL ) );

      for( ;; )
      {
         if( list.choice != shown )
         {
            DispBegin();
            if( shown != 0 )
               menutoDraw( &list, shown, F );

            menutoMessage( &list );
            menutoDraw( &list, list.choice, T );
            DispEnd();
            shown = list.choice;
         }

         if( finished )
            break;

         key = Inkey( 0, INKEY_KEYBOARD | INKEY_LDOWN );
         if( classesSetKey( key ) )
            continue;

         finished = menutoKey( &list, key );
         if( list.choice == 0 )
            break;
      }

      SetCursor( cursor );
      menutoFree( list.prompts, list.count );
   }

   SetPos( MaxRow() - 1, 0 );

   return list.choice;
}

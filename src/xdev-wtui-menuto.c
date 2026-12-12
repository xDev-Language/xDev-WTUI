#include "xdev-wtui-classes-internal.h"
#include "xdev-inkey.h"
#include "xdev-set.h"
#include "xdev-setcursor.h"

typedef struct
{
   int   row;
   int   col;
   char *prompt;
   char *message;
} MenuToPrompt;

typedef struct
{
   MenuToPrompt *prompts;
   int           count;
   int           choice;
   int           messageRow;
   int           messageCol;
   int           messageLength;
   xBool         center;
   char          standard[ CLRSTR_LEN ];
   char          enhanced[ CLRSTR_LEN ];
} MenuToList;

static MenuToPrompt *menutoPrompts;
static int           menutoCount;
static int           menutoRoom;

static uint32_t menutoInitial( const char *text )
{
   size_t   offset    = 0;
   uint32_t character = 0;

   text = LTrim( text );
   if( *text )
      utf8Decode( text, strlen( text ), &offset, &character );

   return transformUpper( character );
}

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

static void menutoFree( MenuToPrompt *prompts, int count )
{
   for( int i = 0; i < count; ++i )
   {
      xfree( prompts[ i ].prompt );
      xfree( prompts[ i ].message );
   }

   xfree( prompts );
}

static void menutoDraw( const MenuToList *list, int pos, xBool highlight )
{
   const MenuToPrompt *item = &list->prompts[ pos - 1 ];

   DispOutAt( item->row, item->col, item->prompt, IIF( highlight, list->enhanced, list->standard ) );
}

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

   message             = list->prompts[ list->choice - 1 ].message;
   message             = IIF( message, message, "" );
   list->messageLength = Len( message );
   list->messageCol    = IIF( list->center, MAX( ( MaxCol() - list->messageLength ) / 2, 0 ), 0 );
   DispOutAt( list->messageRow, list->messageCol, message, list->standard );
}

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

void AtPrompt( int row, int col, const char *prompt, const char *message )
{
   MenuToPrompt *item;
   char          standard[ CLRSTR_LEN ];

   if( menutoCount == menutoRoom )
   {
      menutoRoom    = IIF( menutoRoom > 0, menutoRoom * 2, 16 );
      menutoPrompts = xrealloc( menutoPrompts, ( size_t )menutoRoom * sizeof( MenuToPrompt ) );
   }

   item          = &menutoPrompts[ menutoCount++ ];
   item->row     = row;
   item->col     = col;
   item->prompt  = xstrdup( IIF( prompt, prompt, "" ) );
   item->message = IIF( message, xstrdup( message ), NULL );

   classesColor( SetColor( NULL ), 1, standard, sizeof( standard ) );
   DispOutAt( row, col, item->prompt, standard );
}

int MenuTo( int choice )
{
   MenuToList list;
   int        cursor;
   int        shown = 0;
   int        key;
   xBool      finished = F;

   memset( &list, 0, sizeof( list ) );
   list.prompts  = menutoPrompts;
   list.count    = menutoCount;
   menutoPrompts = NULL;
   menutoCount   = 0;
   menutoRoom    = 0;

   if( list.count > 0 )
   {
      list.choice     = IIF( choice < 1, 1, IIF( choice > list.count, list.count, choice ) );
      list.messageRow = Set( _SET_MESSAGE, NIL );
      list.center     = Set( _SET_MCENTER, NIL ) != 0;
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

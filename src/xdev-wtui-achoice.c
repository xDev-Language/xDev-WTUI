#include "xdev-wtui-classes-internal.h"
#include "xdev-achoice.h"
#include "xdev-inkey.h"
#include "xdev-setcursor.h"

typedef struct
{
   const char **items;
   const xBool *selectable;
   int          top;
   int          left;
   int          bottom;
   int          right;
   int          rows;
   int          cols;
   int          count;
   int          first;
   int          last;
   int          pos;
   int          atTop;
   int          mode;
   char         standard[ CLRSTR_LEN ];
   char         enhanced[ CLRSTR_LEN ];
   char         unselected[ CLRSTR_LEN ];
} AChoiceList;

static int achoiceBetween( int low, int value, int high )
{
   value = IIF( value > low, value, low );

   return IIF( value < high, value, high );
}

static xBool achoiceSelectable( const AChoiceList *list, int pos )
{
   if( pos < 1 || pos > list->count )
      return F;

   return !list->selectable || list->selectable[ pos - 1 ];
}

static int achoiceLimits( AChoiceList *list )
{
   list->first = 0;
   list->last  = 0;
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

static int achoiceLowest( const AChoiceList *list )
{
   return MAX( list->pos - list->rows + 1, 1 );
}

static int achoiceHighest( const AChoiceList *list )
{
   return MAX( MIN( list->pos, list->count - list->rows + 1 ), 1 );
}

static void achoiceScroll( AChoiceList *list, int atTop )
{
   if( atTop != list->atTop )
   {
      list->atTop = atTop;
      achoicePage( list );
   }
}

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
   list->pos   = pos;
   achoicePage( list );
}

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

static int achoiceHitTop( AChoiceList *list )
{
   if( list->atTop > achoiceLowest( list ) )
      achoiceScroll( list, achoiceLowest( list ) );

   return AC_HITTOP;
}

static int achoiceHitBottom( AChoiceList *list )
{
   if( list->atTop < achoiceHighest( list ) )
      achoiceScroll( list, achoiceHighest( list ) );

   return AC_HITBOTTOM;
}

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

static int achoicePageUp( AChoiceList *list )
{
   int step = MAX( list->rows - 1, 1 );
   int pos  = MAX( list->pos - step, list->first );

   if( list->pos == list->first )
      return achoiceHitTop( list );

   while( !achoiceSelectable( list, pos ) )
      --pos;

   achoiceJump( list, pos, MAX( list->atTop - step, 1 ) );

   return AC_IDLE;
}

static int achoicePageDown( AChoiceList *list )
{
   int step = MAX( list->rows - 1, 1 );
   int pos  = MIN( list->pos + step, list->last );

   if( list->pos == list->last )
      return achoiceHitBottom( list );

   while( !achoiceSelectable( list, pos ) )
      ++pos;

   achoiceJump( list, pos, MIN( list->atTop + step, MAX( list->count - list->rows + 1, 1 ) ) );

   return AC_IDLE;
}

static uint32_t achoiceInitial( const char *text )
{
   size_t   offset    = 0;
   uint32_t character = 0;

   if( *text )
      utf8Decode( text, strlen( text ), &offset, &character );

   return transformUpper( character );
}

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

static void achoiceGoto( AChoiceList *list, int key )
{
   int pos = achoiceLetter( list, key );

   if( pos != 0 )
      achoiceMove( list, pos );
}

static void achoiceLeave( AChoiceList *list, xBool chosen )
{
   achoiceLine( list, list->pos, F );
   if( !chosen )
      list->pos = 0;
}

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

int AChoice( int top, int left, int bottom, int right, const char *items[], int count, const xBool selectable[], AChoiceBlock userFunction,
             int initial, int windowRow, void *cargo )
{
   AChoiceList list;
   int         cursor;
   int         key;
   xBool       finished = F;

   top    = IIF( top == NIL || top < 0, 0, top );
   left   = IIF( left == NIL || left < 0, 0, left );
   bottom = IIF( bottom == NIL, 0, bottom );
   right  = IIF( right == NIL, 0, right );
   bottom = IIF( bottom > MaxRow(), MaxRow(), bottom );
   right  = IIF( right > MaxCol(), MaxCol(), right );

   memset( &list, 0, sizeof( list ) );
   list.items      = items;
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

   list.top    = top;
   list.left   = left;
   list.bottom = bottom;
   list.right  = right;
   list.rows   = bottom - top + 1;
   list.cols   = right - left + 1;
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

   windowRow  = achoiceBetween( 0, IIF( windowRow == NIL, 0, windowRow ), list.rows - 1 );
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

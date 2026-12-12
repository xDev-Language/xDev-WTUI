#if defined( _WIN32 )
   #define WIN32_LEAN_AND_MEAN
   #define SetCursor WinSetCursor
   #include <windows.h>
   #undef SetCursor
#else
   #define _POSIX_C_SOURCE 200809L
   #include <unistd.h>
#endif

#include "xdev-wtui-internal.h"
#include "xdev-llibg.h"

#include <stdarg.h>

int Alert( const char *message, const char *options[] )
{
   ITEM text   = ITEM_NIL_INIT;
   ITEM list   = ITEM_NIL_INIT;
   ITEM option = ITEM_NIL_INIT;
   int  choice;

   wtuiStart();
   ItemPutC( &text, IIF( message, message, "" ) );
   ArrayNew( &list, 0 );

   for( int i = 0; options && options[ i ]; ++i )
   {
      ItemPutC( &option, options[ i ] );
      ArrayAdd( &list, &option );
   }

   choice = gtAlert( &text, &list, 0x4F, 0x1F, 0 );

   ItemClear( &option );
   ItemClear( &list );
   ItemClear( &text );

   return choice;
}

static int wtuiClearColor( int color )
{
   return IIF( color < 0 || color > 255, clearColor, color );
}

static uint16_t wtuiClearChar( int character )
{
   if( character < 0 )
      return ( uint16_t )clearChar;

   return ( uint16_t )IIF( character > 0xFFFF, 0xFFFD, character );
}

static void wtuiClearFill( int top, int left, int bottom, int right, int color, uint16_t character )
{
   for( int row = top; row <= bottom; ++row )
   {
      for( int col = left; col <= right; ++col )
         gtPutCell( row, col, color, 0, character );
   }

   gtFlush();
}

const char *ClearEol( int row, int col, int color, int character )
{
   unsigned short cursorRow = 0;
   unsigned short cursorCol = 0;
   int            top;
   int            left;

   wtuiStart();
   gtGetPos( &cursorRow, &cursorCol );
   top  = wtuiDefault( row, cursorRow );
   left = wtuiDefault( col, cursorCol );
   wtuiClearFill( top, IIF( left < 0, 0, left ), top, gtMaxCol(), wtuiClearColor( color ), wtuiClearChar( character ) );

   return "";
}

const char *ClearSlow( int delay, int top, int left, int bottom, int right, int character )
{
   unsigned int ms;
   uint16_t     cell;
   int          rowSteps, colSteps, steps;

   wtuiStart();
   ms       = ( unsigned int )IIF( delay > 0, delay, 0 );
   cell     = wtuiClearChar( character );
   top      = wtuiDefault( top, 0 );
   left     = wtuiDefault( left, 0 );
   bottom   = wtuiDefault( bottom, gtMaxRow() );
   right    = wtuiDefault( right, gtMaxCol() );
   top      = IIF( top < 0, 0, top );
   left     = IIF( left < 0, 0, left );
   bottom   = IIF( bottom > gtMaxRow(), gtMaxRow(), bottom );
   right    = IIF( right > gtMaxCol(), gtMaxCol(), right );
   rowSteps = ( bottom - top + 2 ) / 2;
   colSteps = ( right - left + 2 ) / 2;
   steps    = IIF( rowSteps > colSteps, rowSteps, colSteps );

   for( int step = 0; top <= bottom && left <= right && step < steps; ++step )
   {
      int rowIn = step * rowSteps / steps;
      int colIn = step * colSteps / steps;

      for( int col = left + colIn; col <= right - colIn; ++col )
      {
         gtPutCell( top + rowIn, col, clearColor, 0, cell );
         gtPutCell( bottom - rowIn, col, clearColor, 0, cell );
      }

      for( int row = top + rowIn; row <= bottom - rowIn; ++row )
      {
         gtPutCell( row, left + colIn, clearColor, 0, cell );
         gtPutCell( row, right - colIn, clearColor, 0, cell );
      }

      gtFlush();

#if OS_WINDOWS
      Sleep( ms );
#else
      {
         struct timespec pause = { ( time_t )( ms / 1000 ), ( long )( ms % 1000 ) * 1000000L };

         nanosleep( &pause, NULL );
      }
#endif
   }

   return "";
}

const char *ClearWin( int top, int left, int bottom, int right, int color, int character )
{
   unsigned short cursorRow = 0;
   unsigned short cursorCol = 0;
   unsigned short rect[ 4 ];

   wtuiStart();
   gtGetPos( &cursorRow, &cursorCol );
   wtuiRange( wtuiDefault( top, cursorRow ), wtuiDefault( left, cursorCol ), bottom, right, rect, 1 );
   wtuiClearFill( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], wtuiClearColor( color ), wtuiClearChar( character ) );

   return "";
}

const char *ClEol( int row, int col )
{
   return ClearEol( row, col, 7, ' ' );
}

const char *ClWin( int top, int left, int bottom, int right )
{
   return ClearWin( top, left, bottom, right, 7, ' ' );
}

int ColorToN( const char *color )
{
   return IIF( color, gtColorToN( color ), -1 );
}

void DevOut( const char *text, const char *color )
{
   DispOut( text, color );
}

void DispOutAt( int row, int col, const char *text, const char *color )
{
   SetPos( row, col );
   DispOut( text, color );
}

const char *NToColor( int color, xBool chars )
{
   static char text[ 16 ];

   if( color < 0 || color > 255 )
      return "";

   if( chars )
      gtColorName( color, text, sizeof( text ) );
   else
      snprintf( text, sizeof( text ), "%02d/%02d", color & 15, color >> 4 );

   return text;
}

static void wtuiOutStream( FILE *stream, int toWindow, const char *text )
{
   size_t length = IIF( text, strlen( text ), 0 );

   if( length == 0 )
      return;

   if( toWindow )
      gtWriteCon( text, length );
   else
   {
      fwrite( text, 1, length, stream );
      fflush( stream );
   }
}

void OutErr( const char *text )
{
   GT_BASE *gt = gtCurrent();

   wtuiOutStream( stderr, gt && gt->stderrConsole, text );
}

void OutStd( const char *text )
{
   GT_BASE *gt = gtCurrent();

   wtuiOutStream( stdout, gt && gt->stdoutConsole, text );
}

void QOut( const char *text )
{
   wtuiStart();
   gtWriteCon( "\r\n", 2 );
   if( text )
      gtWriteCon( text, strlen( text ) );
}

void QQOut( const char *text )
{
   wtuiStart();
   if( text )
      gtWriteCon( text, strlen( text ) );
}

static const char *wtuiFormat( char *buffer, size_t size, char **heap, const char *format, va_list args )
{
   va_list copy;
   int     length;

   *heap = NULL;
   if( !format )
      return "";

   va_copy( copy, args );
   length = vsnprintf( buffer, size, format, copy );
   va_end( copy );

   if( length < 0 )
      return "";

   if( ( size_t )length < size )
      return buffer;

   *heap = ( char * )malloc( ( size_t )length + 1 );
   if( !*heap )
      return buffer;

   vsnprintf( *heap, ( size_t )length + 1, format, args );

   return *heap;
}

enum
{
   WTUI_FORMAT_BUFFER = 512
};

void DispOutF( const char *color, const char *format, ... )
{
   va_list args;

   va_start( args, format );
   DispOutV( color, format, args );
   va_end( args );
}

void DispOutV( const char *color, const char *format, va_list args )
{
   char  buffer[ WTUI_FORMAT_BUFFER ];
   char *heap;

   DispOut( wtuiFormat( buffer, sizeof( buffer ), &heap, format, args ), color );
   free( heap );
}

void OutErrF( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   OutErrV( format, args );
   va_end( args );
}

void OutErrV( const char *format, va_list args )
{
   char  buffer[ WTUI_FORMAT_BUFFER ];
   char *heap;

   OutErr( wtuiFormat( buffer, sizeof( buffer ), &heap, format, args ) );
   free( heap );
}

void OutStdF( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   OutStdV( format, args );
   va_end( args );
}

void OutStdV( const char *format, va_list args )
{
   char  buffer[ WTUI_FORMAT_BUFFER ];
   char *heap;

   OutStd( wtuiFormat( buffer, sizeof( buffer ), &heap, format, args ) );
   free( heap );
}

void QOutF( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   QOutV( format, args );
   va_end( args );
}

void QOutV( const char *format, va_list args )
{
   char  buffer[ WTUI_FORMAT_BUFFER ];
   char *heap;

   QOut( wtuiFormat( buffer, sizeof( buffer ), &heap, format, args ) );
   free( heap );
}

void QQOutF( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   QQOutV( format, args );
   va_end( args );
}

void QQOutV( const char *format, va_list args )
{
   char  buffer[ WTUI_FORMAT_BUFFER ];
   char *heap;

   QQOut( wtuiFormat( buffer, sizeof( buffer ), &heap, format, args ) );
   free( heap );
}

void Scroll( int top, int left, int bottom, int right, int rows, int cols )
{
   unsigned short rect[ 4 ];
   int            height, width;

   wtuiStart();
   height = gtMaxRow() + 1;
   width  = gtMaxCol() + 1;
   rows   = wtuiDefault( rows, 0 );
   cols   = wtuiDefault( cols, 0 );
   rows   = IIF( rows > height, height, IIF( rows < -height, -height, rows ) );
   cols   = IIF( cols > width, width, IIF( cols < -width, -width, cols ) );

   wtuiRange( top, left, bottom, right, rect, 0 );
   gtScroll( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], rows, cols );
}

int Inkey( double seconds, int mask )
{
   wtuiStart();

   return inkey( seconds != NIL, IIF( seconds == NIL, 0, seconds ), wtuiDefault( mask, wtuiEventMask ) );
}

int LastKey( void )
{
   wtuiStart();

   return inkeyLast( INKEY_ALL );
}

int NextKey( void )
{
   wtuiStart();

   return inkeyNext( wtuiEventMask );
}

typedef struct
{
   int         key;
   SetKeyBlock block;
   void       *cargo;
} SetKeyEntry;

static SetKeyEntry *setKeys;
static int          setKeyCount;

static int setKeyFind( int key )
{
   for( int i = 0; i < setKeyCount; ++i )
   {
      if( setKeys[ i ].key == key )
         return i;
   }

   return -1;
}

SetKeyBlock SetKey( int key, SetKeyBlock block, void *cargo )
{
   int         index = setKeyFind( key );
   SetKeyBlock old   = IIF( index >= 0, setKeys[ index ].block, NULL );

   if( !block )
   {
      if( index >= 0 )
      {
         memmove( &setKeys[ index ], &setKeys[ index + 1 ], ( size_t )( setKeyCount - index - 1 ) * sizeof( SetKeyEntry ) );
         --setKeyCount;
      }
   }
   else
   {
      if( index < 0 )
      {
         setKeys              = xrealloc( setKeys, ( size_t )( setKeyCount + 1 ) * sizeof( SetKeyEntry ) );
         index                = setKeyCount++;
         setKeys[ index ].key = key;
      }

      setKeys[ index ].block = block;
      setKeys[ index ].cargo = cargo;
   }

   return old;
}

SetKeyBlock SetKeyGet( int key, void **cargo )
{
   int index = setKeyFind( key );

   if( cargo )
      *cargo = IIF( index >= 0, setKeys[ index ].cargo, NULL );

   return IIF( index >= 0, setKeys[ index ].block, NULL );
}

const ITEM *AAdd( ITEM *array, const ITEM *value )
{
   if( !ArrayAdd( array, value ) )
      return NULL;

   return ArrayGetItemPtr( array, ( size_t )ArrayLen( array ) );
}

typedef struct
{
   const ARRAYDATA **sources;
   ARRAYDATA       **copies;
   size_t            count;
   size_t            capacity;
} CLONEMAP;

static void wtuiClone( ITEM *target, const ITEM *source, CLONEMAP *map )
{
   const ARRAYDATA *data = source->value.array;

   for( size_t i = 0; data->refs > 1 && i < map->count; ++i )
   {
      if( map->sources[ i ] == data )
      {
         ItemClear( target );
         target->type        = IT_ARRAY;
         target->value.array = map->copies[ i ];
         ++target->value.array->refs;
         return;
      }
   }

   ArrayNew( target, ( int64_t )data->length );
   if( map->count == map->capacity )
   {
      map->capacity = IIF( map->capacity, map->capacity * 2, 16 );
      map->sources  = xrealloc( map->sources, map->capacity * sizeof( *map->sources ) );
      map->copies   = xrealloc( map->copies, map->capacity * sizeof( *map->copies ) );
   }

   map->sources[ map->count ] = data;
   map->copies[ map->count ]  = target->value.array;
   ++map->count;
}

ITEM *AClone( const ITEM *source )
{
   CLONEMAP map = { NULL, NULL, 0, 0 };
   ITEM    *clone;

   if( ItemType( source ) != IT_ARRAY )
      return NULL;

   clone = ItemNew( NULL );
   wtuiClone( clone, source, &map );
   for( size_t done = 0; done < map.count; ++done )
   {
      const ARRAYDATA *data = map.sources[ done ];
      ARRAYDATA       *copy = map.copies[ done ];

      for( size_t i = 0; i < data->length; ++i )
      {
         if( data->items[ i ].type == IT_ARRAY )
            wtuiClone( &copy->items[ i ], &data->items[ i ], &map );
         else
            ItemCopy( &copy->items[ i ], &data->items[ i ] );
      }
   }

   xfree( map.sources );
   xfree( map.copies );

   return clone;
}

ITEM *ACopy( const ITEM *source, ITEM *target, int start, int count, int targetPos )
{
   int64_t sourceLength = ArrayLen( source );
   int64_t targetLength = ArrayLen( target );
   int64_t copied;
   ITEM    hold = ITEM_NIL_INIT;

   if( ItemType( source ) != IT_ARRAY || ItemType( target ) != IT_ARRAY )
      return NULL;

   start     = wtuiDefault( start, 1 );
   targetPos = wtuiDefault( targetPos, 1 );
   if( start < 1 || targetPos < 1 || start > sourceLength || targetPos > targetLength )
      return target;

   copied = IIF( count == NIL, sourceLength - start + 1, count );
   copied = MIN( copied, sourceLength - start + 1 );
   copied = MIN( copied, targetLength - targetPos + 1 );

   ItemCopy( &hold, source );
   if( hold.value.array == target->value.array && targetPos > start )
   {
      for( int64_t i = copied - 1; i >= 0; --i )
         ArraySet( target, ( size_t )( targetPos + i ), ArrayGetItemPtr( &hold, ( size_t )( start + i ) ) );
   }
   else
   {
      for( int64_t i = 0; i < copied; ++i )
         ArraySet( target, ( size_t )( targetPos + i ), ArrayGetItemPtr( &hold, ( size_t )( start + i ) ) );
   }

   ItemClear( &hold );

   return target;
}

ITEM *ADel( ITEM *array, int position )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( position > 0 )
      ArrayDel( array, ( size_t )position );

   return array;
}

ITEM *AEval( ITEM *array, AEvalBlock block, int start, int count, void *cargo )
{
   int64_t last;

   if( ItemType( array ) != IT_ARRAY || !block )
      return NULL;

   start = IIF( start == NIL || start < 1, 1, start );
   last  = IIF( count == NIL, ArrayLen( array ), ( int64_t )start + count - 1 );
   for( int64_t i = start; i <= last && i <= ArrayLen( array ); ++i )
   {
      ITEM element = ITEM_NIL_INIT;

      ItemCopy( &element, ArrayGetItemPtr( array, ( size_t )i ) );
      block( &element, ( int )i, cargo );
      ItemClear( &element );
   }

   return array;
}

ITEM *AFill( ITEM *array, const ITEM *value, int start, int count )
{
   int64_t length = ArrayLen( array );
   int64_t last;
   ITEM    fill = ITEM_NIL_INIT;

   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   start = wtuiDefault( start, 1 );
   if( start < 1 )
      return array;

   last = IIF( count == NIL, length, MIN( length, ( int64_t )start + count - 1 ) );
   ItemCopy( &fill, value );
   for( int64_t i = start; i <= last; ++i )
      ArraySet( array, ( size_t )i, &fill );

   ItemClear( &fill );

   return array;
}

ITEM *AIns( ITEM *array, int position )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( position > 0 )
      ArrayIns( array, ( size_t )position );

   return array;
}

static void wtuiArrayDim( ITEM *array, const int *lengths, int count )
{
   ArrayNew( array, lengths[ 0 ] );
   if( count > 1 )
   {
      for( int i = 1; i <= lengths[ 0 ]; ++i )
         wtuiArrayDim( ArrayGetItemPtr( array, ( size_t )i ), lengths + 1, count - 1 );
   }
}

ITEM *( Array )( int elements, ... )
{
   va_list list;
   int     lengths[ 64 ];
   int     count = 0;
   ITEM   *array;

   va_start( list, elements );
   for( int value = elements; value != NIL; value = va_arg( list, int ) )
   {
      if( value < 0 || count == ( int )( sizeof( lengths ) / sizeof( lengths[ 0 ] ) ) )
      {
         va_end( list );
         return NULL;
      }

      lengths[ count++ ] = value;
   }
   va_end( list );

   if( count == 0 )
      return NULL;

   array = ItemNew( NULL );
   wtuiArrayDim( array, lengths, count );

   return array;
}

static int setExact = 0;

static int setFixed    = 0;
static int setDecimals = 2;

static int setBell       = 0;
static int setConfirm    = 0;
static int setEscape     = 1;
static int setInsert     = 0;
static int setExit       = 0;
static int setScoreboard = 1;

static int setDelimiters = 0;

static int setIntensity = 1;
static int setWrap      = 0;
static int setMessage   = 0;
static int setMCenter   = 0;

static xBool wtuiScanEqual( const ITEM *element, const ITEM *search )
{
   unsigned int type       = ItemType( element );
   unsigned int searchType = ItemType( search );

   if( ( type == IT_INTEGER || type == IT_DOUBLE ) && ( searchType == IT_INTEGER || searchType == IT_DOUBLE ) )
   {
      if( type == IT_INTEGER && searchType == IT_INTEGER )
         return IIF( ItemGetNInt( element ) == ItemGetNInt( search ), T, F );

      return IIF( ItemGetND( element ) == ItemGetND( search ), T, F );
   }

   if( type != searchType )
      return F;

   switch( type )
   {
   case IT_NIL:
      return T;

   case IT_LOGICAL:
      return IIF( ItemGetL( element ) == ItemGetL( search ), T, F );

   case IT_DATE:
      return IIF( ItemGetD( element ) == ItemGetD( search ), T, F );

   case IT_POINTER:
      return IIF( ItemGetPtr( element ) == ItemGetPtr( search ), T, F );

   case IT_STRING:
   {
      const char *text         = ItemGetCPtr( element );
      const char *needle       = ItemGetCPtr( search );
      size_t      length       = ItemGetCLen( element );
      size_t      needleLength = ItemGetCLen( search );

      if( setExact )
      {
         while( length > needleLength && text[ length - 1 ] == ' ' )
            --length;

         while( needleLength > length && needle[ needleLength - 1 ] == ' ' )
            --needleLength;

         return IIF( length == needleLength && memcmp( text, needle, length ) == 0, T, F );
      }

      return IIF( length >= needleLength && memcmp( text, needle, needleLength ) == 0, T, F );
   }

   default:
      return F;
   }
}

int AScan( const ITEM *array, const ITEM *search, int start, int count, AScanBlock block, void *cargo )
{
   int64_t last;

   if( ItemType( array ) != IT_ARRAY )
      return 0;

   start = IIF( start == NIL || start < 1, 1, start );
   last  = IIF( count == NIL, ArrayLen( array ), ( int64_t )start + count - 1 );
   for( int64_t i = start; i <= last && i <= ArrayLen( array ); ++i )
   {
      const ITEM *value = ArrayGetItemPtr( array, ( size_t )i );

      if( block )
      {
         ITEM  element = ITEM_NIL_INIT;
         xBool found;

         ItemCopy( &element, value );
         found = block( &element, cargo );
         ItemClear( &element );
         if( found )
            return ( int )i;
      }
      else if( wtuiScanEqual( value, search ) )
         return ( int )i;
   }

   return 0;
}

ITEM *ASize( ITEM *array, int length )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( length >= 0 )
      ArraySize( array, ( size_t )length );

   return array;
}

static int wtuiSortRank( const ITEM *item )
{
   switch( ItemType( item ) )
   {
   case IT_ARRAY:
      return 1;

   case IT_BLOCK:
      return 2;

   case IT_STRING:
      return 3;

   case IT_LOGICAL:
      return 4;

   case IT_DATE:
      return 5;

   case IT_INTEGER:
   case IT_DOUBLE:
      return 6;

   default:
      return 7;
   }
}

static xBool wtuiSortLess( const ITEM *first, const ITEM *second, ASortBlock order, void *cargo )
{
   if( order )
   {
      ITEM  firstCopy  = ITEM_NIL_INIT;
      ITEM  secondCopy = ITEM_NIL_INIT;
      xBool less;

      ItemCopy( &firstCopy, first );
      ItemCopy( &secondCopy, second );
      less = order( &firstCopy, &secondCopy, cargo );
      ItemClear( &firstCopy );
      ItemClear( &secondCopy );

      return IIF( less, T, F );
   }

   if( wtuiSortRank( first ) != wtuiSortRank( second ) )
      return IIF( wtuiSortRank( first ) < wtuiSortRank( second ), T, F );

   switch( ItemType( first ) )
   {
   case IT_STRING:
   {
      const char *text        = ItemGetCPtr( first );
      const char *other       = ItemGetCPtr( second );
      size_t      length      = ItemGetCLen( first );
      size_t      otherLength = ItemGetCLen( second );
      int         cmp;

      if( setExact )
      {
         while( length > otherLength && text[ length - 1 ] == ' ' )
            --length;

         while( otherLength > length && other[ otherLength - 1 ] == ' ' )
            --otherLength;
      }

      cmp = memcmp( text, other, MIN( length, otherLength ) );

      return IIF( cmp < 0 || ( cmp == 0 && length < otherLength ), T, F );
   }

   case IT_LOGICAL:
      return IIF( !ItemGetL( first ) && ItemGetL( second ), T, F );

   case IT_DATE:
      return IIF( ItemGetD( first ) < ItemGetD( second ), T, F );

   case IT_INTEGER:
   case IT_DOUBLE:
      if( ItemType( first ) == IT_INTEGER && ItemType( second ) == IT_INTEGER )
         return IIF( ItemGetNInt( first ) < ItemGetNInt( second ), T, F );

      return IIF( ItemGetND( first ) < ItemGetND( second ), T, F );

   default:
      return F;
   }
}

static xBool wtuiSortSift( ITEM *array, ASortBlock order, void *cargo, int64_t start, int64_t last, int64_t count, int64_t root )
{
   while( root < count / 2 )
   {
      int64_t child = root * 2 + 1;
      ITEM   *parent;
      ITEM   *larger;
      ITEM    swap;
      xBool   less;

      if( child + 1 < count )
      {
         less = wtuiSortLess( ArrayGetItemPtr( array, ( size_t )( start + child ) ),
                              ArrayGetItemPtr( array, ( size_t )( start + child + 1 ) ), order, cargo );
         if( ArrayLen( array ) < last )
            return F;

         if( less )
            ++child;
      }

      less = wtuiSortLess( ArrayGetItemPtr( array, ( size_t )( start + root ) ), ArrayGetItemPtr( array, ( size_t )( start + child ) ),
                           order, cargo );
      if( ArrayLen( array ) < last )
         return F;

      if( !less )
         break;

      parent  = ArrayGetItemPtr( array, ( size_t )( start + root ) );
      larger  = ArrayGetItemPtr( array, ( size_t )( start + child ) );
      swap    = *parent;
      *parent = *larger;
      *larger = swap;
      root    = child;
   }

   return T;
}

ITEM *ASort( ITEM *array, int start, int count, ASortBlock order, void *cargo )
{
   int64_t length = ArrayLen( array );
   int64_t last, size;

   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   start = IIF( start == NIL || start < 1, 1, start );
   last  = IIF( count == NIL, length, MIN( length, ( int64_t )start + count - 1 ) );
   size  = last - start + 1;
   if( size < 2 )
      return array;

   for( int64_t root = size / 2; root > 0; --root )
   {
      if( !wtuiSortSift( array, order, cargo, start, last, size, root - 1 ) )
         return array;
   }

   for( int64_t end = size - 1; end > 0; --end )
   {
      ITEM *top    = ArrayGetItemPtr( array, ( size_t )start );
      ITEM *bottom = ArrayGetItemPtr( array, ( size_t )( start + end ) );
      ITEM  swap   = *top;

      *top    = *bottom;
      *bottom = swap;
      if( !wtuiSortSift( array, order, cargo, start, last, end, 0 ) )
         return array;
   }

   return array;
}

ITEM *ATail( const ITEM *array )
{
   int64_t length = ArrayLen( array );

   return IIF( length > 0, ArrayGetItemPtr( array, ( size_t )length ), NULL );
}

xBool Empty( const ITEM *value )
{
   if( !value )
      return T;

   if( IS_STRING( value ) )
   {
      for( size_t i = 0; i < value->value.string.length; ++i )
      {
         if( !strchr( " \t\r\n", value->value.string.text[ i ] ) || !value->value.string.text[ i ] )
            return F;
      }

      return T;
   }

   if( value->type & IT_DOUBLE )
      return IIF( value->value.number == 0, T, F );

   if( value->type & ( IT_INTEGRAL | IT_DATE ) )
      return IIF( value->value.integer == 0, T, F );

   if( value->type & IT_LOGICAL )
      return IIF( value->value.logical, F, T );

   if( IS_ARRAY( value ) )
      return IIF( ArrayLen( value ) == 0, T, F );

   if( value->type & IT_POINTER )
      return IIF( value->value.pointer, F, T );

   return IIF( value->type == IT_NIL, T, F );
}

const char *CDoW( int date )
{
   static const char *names[ 7 ] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
   int                day        = DoW( date );

   return IIF( day == 0, "", names[ day - 1 ] );
}

const char *CMonth( int date )
{
   static const char *names[ 12 ] = { "January", "February", "March",     "April",   "May",      "June",
                                      "July",    "August",   "September", "October", "November", "December" };
   int                month       = Month( date );

   return IIF( month < 1 || month > 12, "", names[ month - 1 ] );
}

int CToD( const char *text )
{
   return wtuiDateUnformat( IIF( text, text, "" ), SetC( _SET_DATEFORMAT, NULL ), wtuiEpoch );
}

int Date( void )
{
   time_t     now   = time( NULL );
   struct tm *local = localtime( &now );

   return ( local->tm_year + 1900 ) * 10000 + ( local->tm_mon + 1 ) * 100 + local->tm_mday;
}

int Day( int date )
{
   return IIF( date > 0, date % 100, 0 );
}

int DoW( int date )
{
   long days;

   if( date <= 0 )
      return 0;

   days = ( wtuiDays( date ) + 4 ) % 7;

   return ( int )IIF( days < 0, days + 7, days ) + 1;
}

const char *DToC( int date )
{
   static char text[ 48 ];

   wtuiDateFormat( date, SetC( _SET_DATEFORMAT, NULL ), text );

   return text;
}

const char *DToS( int date )
{
   static char text[ 12 ];

   if( date <= 0 )
      snprintf( text, sizeof( text ), "        " );
   else
      snprintf( text, sizeof( text ), "%08d", date );

   return text;
}

int Month( int date )
{
   return IIF( date > 0, date / 100 % 100, 0 );
}

double Seconds( void )
{
#if defined( _WIN32 )
   SYSTEMTIME now;

   GetLocalTime( &now );

   return now.wHour * 3600 + now.wMinute * 60 + now.wSecond + ( double )( now.wMilliseconds / 10 ) / 100;
#else
   struct timespec now;
   struct tm      *local;
   time_t          seconds;

   timespec_get( &now, TIME_UTC );
   seconds = now.tv_sec;
   local   = localtime( &seconds );

   return local->tm_hour * 3600 + local->tm_min * 60 + local->tm_sec + ( double )( now.tv_nsec / 10000000 ) / 100;
#endif
}

const char *OsTime( void )
{
   static char text[ 9 ];
   time_t      now   = time( NULL );
   struct tm  *local = localtime( &now );

   snprintf( text, sizeof( text ), "%02d:%02d:%02d", local->tm_hour, local->tm_min, local->tm_sec );

   return text;
}

int Year( int date )
{
   return IIF( date > 0, date / 10000, 0 );
}

double Abs( double number )
{
   return fabs( number );
}

double Exp( double exponent )
{
   return exp( exponent );
}

double Int( double number )
{
   double whole = trunc( number );

   return IIF( whole == 0, 0, whole );
}

double Log( double number )
{
   return log( number );
}

double Mod( double dividend, double divisor )
{
   double remainder;

   if( divisor == 0 )
      return dividend;

   remainder = fmod( dividend, divisor );
   if( remainder != 0 && ( remainder < 0 ) != ( divisor < 0 ) )
      remainder += divisor;

   return remainder;
}

double Round( double number, int decimals )
{
   double scale;
   double scaled;
   double result;

   if( decimals == NIL )
      decimals = 0;

   if( !isfinite( number ) )
      return number;

   if( decimals >= 0 )
   {
      scale  = pow( 10, decimals );
      scaled = number * scale;
   }
   else
   {
      scale = pow( 10, -decimals );
      if( !isfinite( scale ) )
         return 0;

      scaled = number / scale;
   }

   if( !isfinite( scaled ) || fabs( scaled ) >= 4503599627370496.0 )
      return number;

   result = trunc( ( scaled * 10 + IIF( scaled < 0, -5.0, 5.0 ) ) / 10 * 1.0000000000000002 );
   result = IIF( decimals >= 0, result / scale, result * scale );

   return IIF( result == 0, 0, result );
}

double Sqrt( double number )
{
   return IIF( number > 0, sqrt( number ), 0 );
}

int64_t Max( int64_t left, int64_t right )
{
   return IIF( left > right, left, right );
}

int64_t Min( int64_t left, int64_t right )
{
   return IIF( left < right, left, right );
}

const char *GetEnv( const char *name )
{
   static char *buffer;
   char        *result;

   if( !name || !*name )
      return "";

#if defined( _WIN32 )
   {
      wchar_t       *wide  = ( wchar_t * )utf8ToUtf16Alloc( name, strlen( name ), NULL );
      const wchar_t *value = _wgetenv( wide );

      xfree( wide );
      if( !value )
         return "";

      result = utf16ToUtf8Alloc( ( const uint16_t * )value, wcslen( value ), NULL );
   }
#else
   {
      const char *value = getenv( name );

      if( !value )
         return "";

      result = xstrdup( value );
   }
#endif

   xfree( buffer );
   buffer = result;

   return buffer;
}

const char *NetName( void )
{
   static char *buffer;
   char        *result;

#if defined( _WIN32 )
   wchar_t name[ MAX_COMPUTERNAME_LENGTH + 1 ];
   DWORD   length = MAX_COMPUTERNAME_LENGTH + 1;

   if( !GetComputerNameW( name, &length ) )
      return "";

   result = utf16ToUtf8Alloc( ( const uint16_t * )name, length, NULL );
#else
   char name[ 256 ];

   if( gethostname( name, sizeof( name ) ) != 0 )
      return "";

   name[ sizeof( name ) - 1 ] = '\0';
   result                     = xstrdup( name );
#endif

   xfree( buffer );
   buffer = result;

   return buffer;
}

const char *Os( void )
{
#if defined( _WIN32 )
   return "Windows";
#elif defined( __linux__ )
   return "Linux";
#elif defined( __APPLE__ )
   return "Darwin";
#elif defined( __FreeBSD__ ) || defined( __NetBSD__ ) || defined( __OpenBSD__ ) || defined( __DragonFly__ )
   return "BSD";
#else
   return "Unix";
#endif
}

const char *Version( void )
{
   return "xDev-WTUI " XDEV_WTUI_VERSION_TEXT( XDEV_WTUI_VERSION_MAJOR ) "." XDEV_WTUI_VERSION_TEXT(
      XDEV_WTUI_VERSION_MINOR ) "." XDEV_WTUI_VERSION_TEXT( XDEV_WTUI_VERSION_RELEASE ) " " XDEV_WTUI_VERSION_STATUS;
}

void Tone( int frequency, int duration )
{
   unsigned int ms = IIF( duration > 0, ( unsigned int )( duration * 1000.0 / 18.2 ), 0 );

#if OS_WINDOWS
   if( frequency >= 37 && frequency <= 32767 )
      Beep( ( DWORD )frequency, ms );
   else
      Sleep( ms );
#else
   struct timespec pause = { ( time_t )( ms / 1000 ), ( long )( ms % 1000 ) * 1000000L };

   ( void )frequency;
   nanosleep( &pause, NULL );
#endif
}

int Set( int specifier, int value )
{
   int old;

   switch( specifier )
   {
   case _SET_CANCEL:
      return SetCancel( value );

   case _SET_CURSOR:
      return SetCursor( value );

   case _SET_EXACT:
      old = setExact;
      if( value != NIL )
         setExact = value != 0;
      return old;

   case _SET_FIXED:
      old = setFixed;
      if( value != NIL )
         setFixed = value != 0;
      return old;

   case _SET_DECIMALS:
      old = setDecimals;
      if( value != NIL && value >= 0 )
         setDecimals = MIN( value, 255 );
      return old;

   case _SET_BELL:
      old = setBell;
      if( value != NIL )
         setBell = value != 0;
      return old;

   case _SET_CONFIRM:
      old = setConfirm;
      if( value != NIL )
         setConfirm = value != 0;
      return old;

   case _SET_ESCAPE:
      old = setEscape;
      if( value != NIL )
         setEscape = value != 0;
      return old;

   case _SET_INSERT:
      old = setInsert;
      if( value != NIL )
         setInsert = value != 0;
      return old;

   case _SET_EXIT:
      old = setExit;
      if( value != NIL )
         setExit = value != 0;
      return old;

   case _SET_SCOREBOARD:
      old = setScoreboard;
      if( value != NIL )
         setScoreboard = value != 0;
      return old;

   case _SET_DELIMITERS:
      old = setDelimiters;
      if( value != NIL )
         setDelimiters = value != 0;
      return old;

   case _SET_INTENSITY:
      old = setIntensity;
      if( value != NIL )
         setIntensity = value != 0;
      return old;

   case _SET_WRAP:
      old = setWrap;
      if( value != NIL )
         setWrap = value != 0;
      return old;

   case _SET_MESSAGE:
      old = setMessage;
      if( value != NIL && value >= 0 )
         setMessage = value;
      return old;

   case _SET_MCENTER:
      old = setMCenter;
      if( value != NIL )
         setMCenter = value != 0;
      return old;

   case _SET_EVENTMASK:
      old           = wtuiEventMask;
      wtuiEventMask = wtuiDefault( value, old );
      return old;

   case _SET_EPOCH:
      old       = wtuiEpoch;
      wtuiEpoch = wtuiDefault( value, old );
      return old;

   default:
      return NIL;
   }
}

const char *SetC( int specifier, const char *value )
{
   static char  dateFormat[ 32 ] = "mm/dd/yy";
   static char *delimChars;
   static char *defaultPath;
   static char *path;
   static char *old[ 4 ];
   char       **text;
   char        *previous;
   int          kept;

   switch( specifier )
   {
   case _SET_COLOR:
      return SetColor( value );

   case _SET_DATEFORMAT:
      if( !value )
         return dateFormat;

      kept     = 0;
      previous = xstrdup( dateFormat );
      snprintf( dateFormat, sizeof( dateFormat ), "%s", value == dateFormat ? previous : value );
      break;

   case _SET_DEFAULT:
   case _SET_PATH:
      text = IIF( specifier == _SET_DEFAULT, &defaultPath, &path );
      if( !value )
         return IIF( *text, *text, "" );

      kept     = IIF( specifier == _SET_DEFAULT, 1, 2 );
      previous = xstrdup( IIF( *text, *text, "" ) );
      value    = xstrdup( value );
      xfree( *text );
      *text = ( char * )value;
      break;

   case _SET_DELIMCHARS:
      if( !value )
         return IIF( delimChars, delimChars, "::" );

      kept     = 3;
      previous = xstrdup( IIF( delimChars, delimChars, "::" ) );
      value    = xstrdup( value );
      xfree( delimChars );
      delimChars = ( char * )value;
      break;

   default:
      return NULL;
   }

   xfree( old[ kept ] );
   old[ kept ] = previous;

   return previous;
}

int GtDateAdd( int date, int days )
{
   return IIF( date > 0, wtuiDaysToDate( wtuiDays( date ) + days ), 0 );
}

int GtDateDiff( int date1, int date2 )
{
   return IIF( date1 > 0 && date2 > 0, ( int )( wtuiDays( date1 ) - wtuiDays( date2 ) ), 0 );
}

const char *GtKeyChar( int key )
{
   static char text[ 5 ];
   uint32_t    code = 0;

   if( key >= 32 && key < 127 )
      code = ( uint32_t )key;
   else if( INKEY_ISUNICODE( key ) )
      code = ( uint32_t )INKEY_VALUE( key );

   text[ IIF( code, utf8Encode( text, code ), 0 ) ] = '\0';

   return text;
}

int GtKeyMod( int key )
{
   return IIF( INKEY_ISEXT( key ) && !INKEY_ISMOUSEPOS( key ), INKEY_FLAGS( key ), 0 );
}

int GtKeyStd( int key )
{
   return inkeyKeyStd( key );
}

void GtSetKeyFilter( ItemBlock block )
{
   wtuiInfoBlock( GT_INKEYFILTER, block );
}

void GtSetKeyRead( ItemBlock block )
{
   wtuiInfoBlock( GT_INKEYREAD, block );
}

void GtSetResizeCallback( ItemBlock block )
{
   wtuiInfoBlock( GT_RESIZEBLOCK, block );
}

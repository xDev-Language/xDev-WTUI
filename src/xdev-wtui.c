/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui.c
 *
 */

 /* ---------------------------------------------------------------------------------------------
   Application Programming Interface
   --------------------------------------------------------------------------------------------- */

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

#include <stdarg.h>

/* ---------------------------------------------------------------------------------------------
   Screen
   --------------------------------------------------------------------------------------------- */
// Display a simple modal dialog box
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

// Return the screen cursor column position
int Col( void )
{
   unsigned short row = 0, col = 0;

   wtuiStart();
   gtGetPos( &row, &col );

   return col;
}

// Activate attribute in current color settings
void ColorSelect( int index )
{
   wtuiStart();

   if( index >= 0 )
      gtColorSelect( ( unsigned short )index );
}

// The number of the color attribute of the first color pair of color, as "W+/B" gives 31; -1 for
// a wrong color string or NULL
int ColorToN( const char *color )
{
   return IIF( color, gtColorToN( color ), -1 );
}

// Write a value to the current device
void DevOut( const char *text, const char *color )
{
   DispOut( text, color );
}

// Move the cursor or printhead to a new position
void DevPos( int row, int col )
{
   SetPos( row, col );
}

// Begin buffering screen output
void DispBegin( void )
{
   wtuiStart();
   gtDispBegin();
}

// Display a box on the screen
void DispBox( int top, int left, int bottom, int right, const char *frame, const char *color )
{
   unsigned char colors[ CLRSTR_LEN ];
   uint32_t      rgb[ 2 ];
   int           extended = 0;

   wtuiStart();
   if( color )
      extended = wtuiColorEnter( color, colors, rgb );

   if( frame )
      gtBox( top, left, bottom, right, ( unsigned char * )frame );
   else
      gtBoxS( top, left, bottom, right );

   if( color )
      wtuiColorLeave( colors, rgb, extended );
}

// Return the number of pending DISPEND() requests
int DispCount( void )
{
   wtuiStart();

   return gtDispCount();
}

// Display buffered screen updates
void DispEnd( void )
{
   wtuiStart();
   gtDispEnd();
}

// Write a value to the display
void DispOut( const char *text, const char *color )
{
   unsigned char colors[ CLRSTR_LEN ];
   uint32_t      rgb[ 2 ];
   int           extended = 0;
   size_t        length = IIF( text, strlen( text ), 0 );

   wtuiStart();
   if( color )
      extended = wtuiColorEnter( color, colors, rgb );

   gtWrite( ( unsigned char * )IIF( text, text, "" ), ( unsigned short )IIF( length > USHRT_MAX, USHRT_MAX, length ) );

   if( color )
      wtuiColorLeave( colors, rgb, extended );
}

// Write a value at a row and column; color NULL: the current color. The cursor stays after the
// text
void DispOutAt( int row, int col, const char *text, const char *color )
{
   SetPos( row, col );
   DispOut( text, color );
}

// Determine if the current computer has color capability
xBool IsColor( void )
{
   wtuiStart();

   return IIF( gtIsColor(), T, F );
}

// Determine if the current computer has color capability
xBool IsColour( void )
{
   return IsColor();
}

// Determine the maximum visible screen column
int MaxCol( void )
{
   wtuiStart();

   return gtMaxCol();
}

// Determine the maximum visible screen row
int MaxRow( void )
{
   wtuiStart();

   return gtMaxRow();
}

// Toggle snow suppression
void NoSnow( xBool toggle )
{
   wtuiStart();
   gtSetSnowFlag( toggle );
}

// The color string of the color attribute color (0 to 255): with chars T the names, as 31 gives
// "W+/B" and 159 "W+/B*", otherwise the numbers of the foreground and the background with two
// digits, as 31 gives "15/01"; "" for a color out of 0 to 255. The result is valid until the
// next call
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

// A text to stdout or stderr; with GtSetStdOutConsole() / GtSetStdErrConsole() into the window. It opens no
// window: a program without full-screen output needs none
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

// Write a list of values to the standard error device
void OutErr( const char *text )
{
   GT_BASE *gt = gtCurrent();

   wtuiOutStream( stderr, gt && gt->stderrConsole, text );
}

// Write a list of values to the standard output device
void OutStd( const char *text )
{
   GT_BASE *gt = gtCurrent();

   wtuiOutStream( stdout, gt && gt->stdoutConsole, text );
}

// Display a list of expressions to the console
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

// Format a text as vsnprintf() does: in the buffer on the stack, a longer text in *heap (the caller
// frees it). A NULL format is empty text; when formatting fails the text is empty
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
      return buffer; /* no memory: the text cut to the buffer */

   vsnprintf( *heap, ( size_t )length + 1, format, args );

   return *heap;
}

enum
{
   WTUI_FORMAT_BUFFER = 512
};

// Write a formatted text to the display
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

// Write a formatted text to the standard error device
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

// Write a formatted text to the standard output device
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

// Start a new line and display a formatted text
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

// Display a formatted text on the current line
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

// Display a saved screen region to a specified location
void RestScreen( int top, int left, int bottom, int right, const char *screen )
{
   unsigned short rect[ 4 ];

   wtuiStart();
   if( !screen )
      return;

   wtuiRange( top, left, bottom, right, rect, 1 );
   gtRest( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], ( void * )screen );
}

// Return the screen row position of the cursor
int Row( void )
{
   unsigned short row = 0, col = 0;

   wtuiStart();
   gtGetPos( &row, &col );

   return row;
}

// Save a screen region for later display; the result is released with free()
char *SaveScreen( int top, int left, int bottom, int right )
{
   unsigned short rect[ 4 ];
   size_t         size = 0;
   char          *buffer;

   wtuiStart();
   wtuiRange( top, left, bottom, right, rect, 1 );
   gtRectSize( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], &size );
   buffer = ( char * )xgrab( size + 1 );
   gtSave( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], buffer );
   buffer[ size ] = '\0';

   return buffer;
}

// Scroll a screen region up or down, right or left
void Scroll( int top, int left, int bottom, int right, int rows, int cols )
{
   unsigned short rect[ 4 ];
   int            height, width;

   wtuiStart();
   height = gtMaxRow() + 1;
   width = gtMaxCol() + 1;
   rows = wtuiDefault( rows, 0 );
   cols = wtuiDefault( cols, 0 );
   rows = IIF( rows > height, height, IIF( rows < -height, -height, rows ) );
   cols = IIF( cols > width, width, IIF( cols < -width, -width, cols ) );

   wtuiRange( top, left, bottom, right, rect, 0 );
   gtScroll( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], rows, cols );
}

// Toggle * interpretation between blinking/background intensity
xBool SetBlink( int toggle )
{
   int old = 0;

   wtuiStart();
   gtGetBlink( &old );
   if( toggle != NIL )
      gtSetBlink( toggle != 0 );

   return IIF( old, T, F );
}

// Return the current colors and optionally set new colors
const char *SetColor( const char *color )
{
   static char old[ CLRSTR_LEN ];

   wtuiStart();
   gtGetColorStr( ( unsigned char * )old );
   if( color )
      gtSetColorStr( ( unsigned char * )color );

   return old;
}

// Set the cursor shape
int SetCursor( int shape )
{
   unsigned short old = SC_NONE;

   wtuiStart();
   gtGetCursor( &old );
   if( shape >= SC_NONE && shape <= SC_SPECIAL2 )
      gtSetCursor( ( unsigned short )shape );

   return old;
}

// Change display mode to a specified number of rows and columns
xBool SetMode( int rows, int cols )
{
   unsigned short height = 0, width = 0;

   wtuiStart();
   gtScrDim( &height, &width );
   if( rows != NIL )
   {
      if( rows < 1 || rows > USHRT_MAX )
         return F;

      height = ( unsigned short )rows;
   }

   if( cols != NIL )
   {
      if( cols < 1 || cols > USHRT_MAX )
         return F;

      width = ( unsigned short )cols;
   }

   return IIF( gtSetMode( height, width ) == 0, T, F );
}

// Move the cursor to a new position
void SetPos( int row, int col )
{
   wtuiStart();
   /* Row() and Col() have no negative values: a negative position is 0 */
   row = IIF( row < 0, 0, MIN( row, USHRT_MAX ) );
   col = IIF( col < 0, 0, MIN( col, USHRT_MAX ) );
   gtSetPos( ( unsigned short )row, ( unsigned short )col );
}

/* ---------------------------------------------------------------------------------------------
   Keyboard and mouse
   --------------------------------------------------------------------------------------------- */

// Return function key name
const char *FkLabel( int key )
{
   static char label[ 4 ];

   if( key <= 0 || key > 40 )
      return "";

   snprintf( label, sizeof( label ), "F%d", key );

   return label;
}

// Return number of function keys as a constant
int FkMax( void )
{
   return 40;
}

// Extract a character from the keyboard buffer or a mouse event
int Inkey( double seconds, int mask )
{
   wtuiStart();

   return inkey( seconds != NIL, IIF( seconds == NIL, 0, seconds ), wtuiDefault( mask, wtuiEventMask ) );
}

// Return INKEY() value of last key extracted from the keyboard
int LastKey( void )
{
   wtuiStart();

   return inkeyLast( INKEY_ALL );
}

// Determine the mouse cursor's screen column position
int MCol( void )
{
   wtuiStart();

   return mouseCol();
}

// Determine the double-click speed threshold of the mouse
int MDblClk( int speed )
{
   wtuiStart();
   if( speed != NIL && speed > 0 )
      return mouseSetDoubleClickSpeed( speed );

   return mouseGetDoubleClickSpeed();
}

// Hide the mouse pointer, as MSetCursor( F )
void MHide( void )
{
   wtuiStart();
   wtuiPointer = 0;
   mouseSetCursor( 0 );
}

// Determine the press status of the left mouse button
xBool MLeftDown( void )
{
   wtuiStart();

   return IIF( mouseButtonState( 0 ), T, F );
}

// Determine if a mouse is present
xBool MPresent( void )
{
   wtuiStart();

   return IIF( mouseIsPresent(), T, F );
}

// Re-establish a state of the mouse saved by MSaveState(): the region, the visibility, then
// the position (held in the region)
void MRestState( const MouseSaveState *state )
{
   wtuiStart();
   mouseSetBounds( state->region.top, state->region.left, state->region.bottom, state->region.right );
   wtuiPointer = IIF( state->visible, 1, 0 );
   mouseSetCursor( wtuiPointer );
   mouseSetPos( state->row, state->col );
}

// Determine the status of the right mouse button
xBool MRightDown( void )
{
   wtuiStart();

   return IIF( mouseButtonState( 1 ), T, F );
}

// Determine a mouse cursor's screen row position
int MRow( void )
{
   wtuiStart();

   return mouseRow();
}

// Save the current state of the mouse: the position, the visibility and the region of
// MSetBounds()
void MSaveState( MouseSaveState *state )
{
   wtuiStart();
   mouseGetPos( &state->row, &state->col );
   state->visible = IIF( wtuiPointer, T, F );
   mouseKeptBounds( &state->region.top, &state->region.left, &state->region.bottom, &state->region.right );
}

// Set the region of the screen the mouse cursor is held in; NIL is the edge of the screen
void MSetBounds( int top, int left, int bottom, int right )
{
   wtuiStart();
   mouseSetBounds( top, left, bottom, right );
}

// Determine a mouse's visibility
xBool MSetCursor( int visible )
{
   int old = wtuiPointer;

   wtuiStart();
   if( visible != NIL )
   {
      wtuiPointer = visible != 0;
      mouseSetCursor( wtuiPointer );
   }

   return IIF( old, T, F );
}

// Set a new position for the mouse cursor
void MSetPos( int row, int col )
{
   wtuiStart();
   mouseSetPos( row, col );
}

// Display the mouse pointer, as MSetCursor( T )
void MShow( void )
{
   wtuiStart();
   wtuiPointer = 1;
   mouseSetCursor( 1 );
}

// Read the pending key in the keyboard buffer
int NextKey( void )
{
   wtuiStart();

   return inkeyNext( wtuiEventMask );
}

// Toggle Alt+C and Ctrl+Break as program termination keys
xBool SetCancel( int toggle )
{
   int old = setCancel;

   if( toggle != NIL )
      setCancel = toggle != 0;

   return IIF( old, T, F );
}

/* The blocks of SetKey(), one for each key that has one */
typedef struct
{
   int         key;
   SetKeyBlock block;
   void       *cargo;
} SetKeyEntry;

static SetKeyEntry *setKeys;
static int          setKeyCount;

// The place of key among the blocks of SetKey(); -1: none
static int setKeyFind( int key )
{
   for( int i = 0; i < setKeyCount; ++i )
   {
      if( setKeys[ i ].key == key )
         return i;
   }

   return -1;
}

// Assign the block, with its cargo, to the key for the wait states (READ, AChoice(), MemoEdit(),
// MenuTo()), not for Inkey(); block NULL takes the block of the key away; the block the key had,
// NULL: none
SetKeyBlock SetKey( int key, SetKeyBlock block, void *cargo )
{
   int         index = setKeyFind( key );
   SetKeyBlock old = IIF( index >= 0, setKeys[ index ].block, NULL );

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
         setKeys = xrealloc( setKeys, ( size_t )( setKeyCount + 1 ) * sizeof( SetKeyEntry ) );
         index = setKeyCount++;
         setKeys[ index ].key = key;
      }

      setKeys[ index ].block = block;
      setKeys[ index ].cargo = cargo;
   }

   return old;
}

// The block of the key and its cargo into cargo (may be NULL), without a change; NULL: the key
// has no block
SetKeyBlock SetKeyGet( int key, void **cargo )
{
   int index = setKeyFind( key );

   if( cargo )
      *cargo = IIF( index >= 0, setKeys[ index ].cargo, NULL );

   return IIF( index >= 0, setKeys[ index ].block, NULL );
}

/* ---------------------------------------------------------------------------------------------
   Arrays: the xBase functions, built on the Item and Array functions; a position outside the array
   changes nothing, as in xBase; NULL when the argument is not an array
   --------------------------------------------------------------------------------------------- */

// Add a new element to the end of an array
// AAdd( aTarget, expValue ) --> Value
const ITEM *AAdd( ITEM *array, const ITEM *value )
{
   if( !ArrayAdd( array, value ) )
      return NULL;

   return value;
}

// The arrays AClone() has already duplicated: a subarray met again gets the same duplicate, so an
// array that holds itself does not loop
typedef struct
{
   const ARRAYDATA **sources;
   ARRAYDATA       **copies;
   size_t            count;
} CLONEMAP;

// One array of AClone() and below it its subarrays
static void wtuiClone( ITEM *target, const ITEM *source, CLONEMAP *map )
{
   const ARRAYDATA *data = source->value.array;

   for( size_t i = 0; i < map->count; ++i )
   {
      if( map->sources[ i ] == data )
      {
         ItemClear( target );
         target->type = IT_ARRAY;
         target->value.array = map->copies[ i ];
         ++target->value.array->refs;
         return;
      }
   }

   ArrayNew( target, ( int64_t )data->length );
   map->sources = xrealloc( map->sources, ( map->count + 1 ) * sizeof( *map->sources ) );
   map->copies = xrealloc( map->copies, ( map->count + 1 ) * sizeof( *map->copies ) );
   map->sources[ map->count ] = data;
   map->copies[ map->count ] = target->value.array;
   ++map->count;

   for( size_t i = 0; i < data->length; ++i )
   {
      ITEM *element = &target->value.array->items[ i ];

      if( data->items[ i ].type == IT_ARRAY )
         wtuiClone( element, &data->items[ i ], map );
      else
         ItemCopy( element, &data->items[ i ] );
   }
}

// Duplicate a nested or multidimensional array; the caller releases it with ItemRelease()
// AClone( aSource ) --> aDuplicate
ITEM *AClone( const ITEM *source )
{
   CLONEMAP map = { NULL, NULL, 0 };
   ITEM    *clone;

   if( ItemType( source ) != IT_ARRAY )
      return NULL;

   clone = ItemNew( NULL );
   wtuiClone( clone, source, &map );
   xfree( map.sources );
   xfree( map.copies );

   return clone;
}

// Copy elements from one array to another
// ACopy( aSource, aTarget, [nStart], [nCount], [nTargetPos] ) --> aTarget
ITEM *ACopy( const ITEM *source, ITEM *target, int start, int count, int targetPos )
{
   int64_t sourceLength = ArrayLen( source );
   int64_t targetLength = ArrayLen( target );
   int64_t copied;

   if( ItemType( source ) != IT_ARRAY || ItemType( target ) != IT_ARRAY )
      return NULL;

   start = wtuiDefault( start, 1 );
   targetPos = wtuiDefault( targetPos, 1 );
   if( start < 1 || targetPos < 1 || start > sourceLength || targetPos > targetLength )
      return target;

   /* the elements that exist in both arrays; the target does not grow */
   copied = IIF( count == NIL, sourceLength - start + 1, count );
   copied = MIN( copied, sourceLength - start + 1 );
   copied = MIN( copied, targetLength - targetPos + 1 );

   /* within one array the copy goes backwards when the target lies after the source */
   if( source == target && targetPos > start )
   {
      for( int64_t i = copied - 1; i >= 0; --i )
         ArraySet( target, ( size_t )( targetPos + i ), ArrayGetItemPtr( source, ( size_t )( start + i ) ) );
   }
   else
   {
      for( int64_t i = 0; i < copied; ++i )
         ArraySet( target, ( size_t )( targetPos + i ), ArrayGetItemPtr( source, ( size_t )( start + i ) ) );
   }

   return target;
}

// Delete an array element
// ADel( aTarget, nPosition ) --> aTarget
ITEM *ADel( ITEM *array, int position )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( position > 0 )
      ArrayDel( array, ( size_t )position );

   return array;
}

// Execute a code block for each element in an array; the block gets a copy of the element, its
// position and cargo; the length is read again after each call, because the block may change the array
// AEval( aArray, bBlock, [nStart], [nCount] ) --> aArray
ITEM *AEval( ITEM *array, AEvalBlock block, int start, int count, void *cargo )
{
   int64_t last;

   if( ItemType( array ) != IT_ARRAY || !block )
      return NULL;

   start = IIF( start == NIL || start < 1, 1, start );
   last = IIF( count == NIL, ArrayLen( array ), ( int64_t )start + count - 1 );
   for( int64_t i = start; i <= last && i <= ArrayLen( array ); ++i )
   {
      ITEM element = ITEM_NIL_INIT;

      ItemCopy( &element, ArrayGetItemPtr( array, ( size_t )i ) );
      block( &element, ( int )i, cargo );
      ItemClear( &element );
   }

   return array;
}

// Fill an array with a specified value
// AFill( aTarget, expValue, [nStart], [nCount] ) --> aTarget
ITEM *AFill( ITEM *array, const ITEM *value, int start, int count )
{
   int64_t length = ArrayLen( array );
   int64_t last;

   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   start = wtuiDefault( start, 1 );
   if( start < 1 )
      return array;

   last = IIF( count == NIL, length, MIN( length, ( int64_t )start + count - 1 ) );
   for( int64_t i = start; i <= last; ++i )
      ArraySet( array, ( size_t )i, value );

   return array;
}

// Insert a NIL element into an array
// AIns( aTarget, nPosition ) --> aTarget
ITEM *AIns( ITEM *array, int position )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( position > 0 )
      ArrayIns( array, ( size_t )position );

   return array;
}

// One dimension of Array() and below it the next ones
static void wtuiArrayDim( ITEM *array, const int *lengths, int count )
{
   ArrayNew( array, lengths[ 0 ] );
   if( count > 1 )
   {
      for( int i = 1; i <= lengths[ 0 ]; ++i )
         wtuiArrayDim( ArrayGetItemPtr( array, ( size_t )i ), lengths + 1, count - 1 );
   }
}

// Create an uninitialized array of specified length; the macro Array() puts NIL at the end of the list,
// the parentheses around the name keep the macro out of this definition
// Array( nElements [, nElements...] ) --> aArray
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

// Set( _SET_EXACT ): how AScan() compares texts
static int setExact = 0;

// Set( _SET_FIXED ) and Set( _SET_DECIMALS ): the decimals of a number shown with no picture
static int setFixed = 0;
static int setDecimals = 2;

// The settings of READ: Set( _SET_BELL ), _SET_CONFIRM, _SET_ESCAPE, _SET_INSERT, _SET_EXIT and
// _SET_SCOREBOARD
static int setBell = 0;
static int setConfirm = 0;
static int setEscape = 1;
static int setInsert = 0;
static int setExit = 0;
static int setScoreboard = 1;

// Set( _SET_DELIMITERS ): AtGet() shows the delimiters of SetC( _SET_DELIMCHARS ) around a Get
static int setDelimiters = 0;

// The settings of MenuTo(): Set( _SET_INTENSITY ), _SET_WRAP, _SET_MESSAGE and _SET_MCENTER
static int setIntensity = 1;
static int setWrap = 0;
static int setMessage = 0;
static int setMCenter = 0;

// Is the element equal to search, as with the = operator? Numbers of both kinds, and NIL, texts,
// logical values, dates or pointers of one type; other types are never equal
static xBool wtuiScanEqual( const ITEM *element, const ITEM *search )
{
   unsigned int type = ItemType( element );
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
      const char *text = ItemGetCPtr( element );
      const char *needle = ItemGetCPtr( search );
      size_t      length = ItemGetCLen( element );
      size_t      needleLength = ItemGetCLen( search );

      /* EXACT on: equal without the trailing spaces; off: the element begins with search */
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

// Scan an array for a value or until a block returns true; with block, search is not used and the
// block gets a copy of each element and cargo; the length is read again after each call of the block
// AScan( aTarget, expSearch, [nStart], [nCount] ) --> nStoppedAt
int AScan( const ITEM *array, const ITEM *search, int start, int count, AScanBlock block, void *cargo )
{
   int64_t last;

   if( ItemType( array ) != IT_ARRAY )
      return 0;

   start = IIF( start == NIL || start < 1, 1, start );
   last = IIF( count == NIL, ArrayLen( array ), ( int64_t )start + count - 1 );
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

// Grow or shrink an array
// ASize( aTarget, nLength ) --> aTarget
ITEM *ASize( ITEM *array, int length )
{
   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   if( length >= 0 )
      ArraySize( array, ( size_t )length );

   return array;
}

// The order of the types in ASort() without a block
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

// Does element first come before element second? The block decides when there is one and gets copies
static xBool wtuiSortLess( const ITEM *first, const ITEM *second, ASortBlock order, void *cargo )
{
   if( order )
   {
      ITEM  firstCopy = ITEM_NIL_INIT;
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
      const char *text = ItemGetCPtr( first );
      const char *other = ItemGetCPtr( second );
      size_t      length = ItemGetCLen( first );
      size_t      otherLength = ItemGetCLen( second );
      int         cmp;

      /* as the < operator: with EXACT on the trailing spaces do not count */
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

// Sift element root down the heap of count elements from position start; F when the block made the
// array shorter than last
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

      less = wtuiSortLess( ArrayGetItemPtr( array, ( size_t )( start + root ) ),
                           ArrayGetItemPtr( array, ( size_t )( start + child ) ), order, cargo );
      if( ArrayLen( array ) < last )
         return F;

      if( !less )
         break;

      parent = ArrayGetItemPtr( array, ( size_t )( start + root ) );
      larger = ArrayGetItemPtr( array, ( size_t )( start + child ) );
      swap = *parent;
      *parent = *larger;
      *larger = swap;
      root = child;
   }

   return T;
}

// Sort an array; heap sort, so equal elements may change their order; a block that makes the array
// shorter stops the sort
// ASort( aTarget, [nStart], [nCount], [bOrder] ) --> aTarget
ITEM *ASort( ITEM *array, int start, int count, ASortBlock order, void *cargo )
{
   int64_t length = ArrayLen( array );
   int64_t last, size;

   if( ItemType( array ) != IT_ARRAY )
      return NULL;

   start = IIF( start == NIL || start < 1, 1, start );
   last = IIF( count == NIL, length, MIN( length, ( int64_t )start + count - 1 ) );
   size = last - start + 1;
   if( size < 2 )
      return array;

   for( int64_t root = size / 2; root > 0; --root )
   {
      if( !wtuiSortSift( array, order, cargo, start, last, size, root - 1 ) )
         return array;
   }

   for( int64_t end = size - 1; end > 0; --end )
   {
      ITEM *top = ArrayGetItemPtr( array, ( size_t )start );
      ITEM *bottom = ArrayGetItemPtr( array, ( size_t )( start + end ) );
      ITEM  swap = *top;

      *top = *bottom;
      *bottom = swap;
      if( !wtuiSortSift( array, order, cargo, start, last, end, 0 ) )
         return array;
   }

   return array;
}

// Return the highest numbered element of an array
// ATail( aArray ) --> Element
ITEM *ATail( const ITEM *array )
{
   int64_t length = ArrayLen( array );

   return IIF( length > 0, ArrayGetItemPtr( array, ( size_t )length ), NULL );
}

/* ---------------------------------------------------------------------------------------------
   Values
   --------------------------------------------------------------------------------------------- */

// T when value is empty: NULL or NIL, a text of only spaces, tabs, CR and LF, the number 0, the
// empty date, F, an array without elements, the pointer NULL; a block is never empty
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

/* ---------------------------------------------------------------------------------------------
   Dates and time
   --------------------------------------------------------------------------------------------- */

// Convert a date value to a character day of the week
const char *CDoW( int date )
{
   static const char *names[ 7 ] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
   int                 day = DoW( date );

   return IIF( day == 0, "", names[ day - 1 ] );
}

// Convert a date to a character month name
const char *CMonth( int date )
{
   static const char *names[ 12 ] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
   int                 month = Month( date );

   return IIF( month < 1 || month > 12, "", names[ month - 1 ] );
}

// Convert a date string to a date value
int CToD( const char *text )
{
   return wtuiDateUnformat( IIF( text, text, "" ), SetC( _SET_DATEFORMAT, NULL ), wtuiEpoch );
}

// Return the system date as a date value
int Date( void )
{
   time_t     now = time( NULL );
   struct tm *local = localtime( &now );

   return ( local->tm_year + 1900 ) * 10000 + ( local->tm_mon + 1 ) * 100 + local->tm_mday;
}

// Return the day of the month as a numeric value
int Day( int date )
{
   return IIF( date > 0, date % 100, 0 );
}

// Convert a date value to a numeric day of the week
int DoW( int date )
{
   long days;

   if( date <= 0 )
      return 0;

   days = ( wtuiDays( date ) + 4 ) % 7;

   return ( int )IIF( days < 0, days + 7, days ) + 1;
}

// Convert a date value to a character string
const char *DToC( int date )
{
   static char text[ 16 ];

   wtuiDateFormat( date, SetC( _SET_DATEFORMAT, NULL ), text );

   return text;
}

// Convert a date value to a string formatted as yyyymmdd
const char *DToS( int date )
{
   static char text[ 12 ]; /* 8 digits; room for any int, so gcc sees no truncation */

   if( date <= 0 )
      snprintf( text, sizeof( text ), "        " );
   else
      snprintf( text, sizeof( text ), "%08d", date );

   return text;
}

// Convert a date value to the number of the month
int Month( int date )
{
   return IIF( date > 0, date / 100 % 100, 0 );
}

// Return the number of seconds elapsed since midnight
double Seconds( void )
{
#if defined( _WIN32 )
   /* timespec_get() is missing in the old C library of Windows (msvcrt) */
   SYSTEMTIME now;

   GetLocalTime( &now );

   return now.wHour * 3600 + now.wMinute * 60 + now.wSecond + ( double )( now.wMilliseconds / 10 ) / 100;
#else
   struct timespec now;
   struct tm      *local;
   time_t          seconds;

   timespec_get( &now, TIME_UTC );
   seconds = now.tv_sec;
   local = localtime( &seconds );

   return local->tm_hour * 3600 + local->tm_min * 60 + local->tm_sec + ( double )( now.tv_nsec / 10000000 ) / 100;
#endif
}

// Return the system time
const char *OsTime( void )
{
   static char text[ 9 ];
   time_t      now = time( NULL );
   struct tm  *local = localtime( &now );

   snprintf( text, sizeof( text ), "%02d:%02d:%02d", local->tm_hour, local->tm_min, local->tm_sec );

   return text;
}

// Convert a date value to the year as a numeric value
int Year( int date )
{
   return IIF( date > 0, date / 10000, 0 );
}

/* ---------------------------------------------------------------------------------------------
   Numbers
   --------------------------------------------------------------------------------------------- */

// The larger of two numbers or dates
int64_t Max( int64_t left, int64_t right )
{
   return IIF( left > right, left, right );
}

// The smaller of two numbers or dates
int64_t Min( int64_t left, int64_t right )
{
   return IIF( left < right, left, right );
}

/* ---------------------------------------------------------------------------------------------
   System
   --------------------------------------------------------------------------------------------- */

// The value of the environment variable name, UTF-8 (on Windows taken as UTF-16, so Polish
// letters work); "" when it is not set. The result is valid until the next call of GetEnv()
const char *GetEnv( const char *name )
{
   static char *buffer;
   char        *result;

   if( !name || !*name )
      return "";

#if defined( _WIN32 )
   {
      wchar_t       *wide = ( wchar_t * )utf8ToUtf16Alloc( name, strlen( name ), NULL );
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

// The name of the operating system: "Windows", "Linux", "Darwin", "BSD" or "Unix"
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

// The name and the version of the library, "xDev-WTUI 0.0.0"
const char *Version( void )
{
   return "xDev-WTUI " XDEV_WTUI_VERSION_TEXT( XDEV_WTUI_VERSION_MAJOR ) "." XDEV_WTUI_VERSION_TEXT( XDEV_WTUI_VERSION_MINOR ) "." XDEV_WTUI_VERSION_TEXT( XDEV_WTUI_VERSION_RELEASE );
}

/* ---------------------------------------------------------------------------------------------
   Sound
   --------------------------------------------------------------------------------------------- */

// Sound a speaker tone for a specified frequency and duration in 1/18 second
void Tone( int frequency, int duration )
{
   unsigned int ms = IIF( duration > 0, ( unsigned int )( duration * 1000.0 / 18.2 ), 0 );

#if OS_WINDOWS
   if( frequency >= 37 && frequency <= 32767 )
      Beep( ( DWORD )frequency, ms );
   else
      Sleep( ms );
#else
   /* nanosleep(): usleep() is not in POSIX 2008 */
   struct timespec pause = { ( time_t )( ms / 1000 ), ( long )( ms % 1000 ) * 1000000L };

   ( void )frequency;
   nanosleep( &pause, NULL );
#endif
}

/* ---------------------------------------------------------------------------------------------
   Settings
   --------------------------------------------------------------------------------------------- */

// Inspect or change a system setting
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
         setDecimals = value;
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
      old = wtuiEventMask;
      wtuiEventMask = wtuiDefault( value, old );
      return old;

   case _SET_EPOCH:
      old = wtuiEpoch;
      wtuiEpoch = wtuiDefault( value, old );
      return old;

   default:
      return NIL;
   }
}

// The text settings _SET_COLOR, _SET_DATEFORMAT, _SET_DEFAULT, _SET_PATH and _SET_DELIMCHARS
// ("::" at the start): value (NULL: no change) becomes the new one; the old one, valid until the
// next call of SetC(); NULL for another specifier
const char *SetC( int specifier, const char *value )
{
   static char  dateFormat[ 32 ] = "mm/dd/yy";
   static char *delimChars;
   static char *defaultPath;
   static char *path;
   static char *old;
   char       **text;
   char        *previous;

   switch( specifier )
   {
   case _SET_COLOR:
      return SetColor( value );

   case _SET_DATEFORMAT:
      previous = xstrdup( dateFormat );
      if( value )
         snprintf( dateFormat, sizeof( dateFormat ), "%s", value );

      break;

   case _SET_DEFAULT:
   case _SET_PATH:
      text = IIF( specifier == _SET_DEFAULT, &defaultPath, &path );
      previous = xstrdup( IIF( *text, *text, "" ) );
      if( value )
      {
         xfree( *text );
         *text = xstrdup( value );
      }

      break;

   case _SET_DELIMCHARS:
      previous = xstrdup( IIF( delimChars, delimChars, "::" ) );
      if( value )
      {
         xfree( delimChars );
         delimChars = xstrdup( value );
      }

      break;

   default:
      return NULL;
   }

   xfree( old );
   old = previous;

   return old;
}

/* ---------------------------------------------------------------------------------------------
   Gt: functions of the window, the same for every driver
   --------------------------------------------------------------------------------------------- */

int GtDateAdd( int date, int days )
{
   return IIF( date > 0, wtuiDaysToDate( wtuiDays( date ) + days ), 0 );
}

int GtDateDiff( int date1, int date2 )
{
   return IIF( date1 > 0 && date2 > 0, ( int )( wtuiDays( date1 ) - wtuiDays( date2 ) ), 0 );
}

// An image file on the window in pixels: left and top NIL the whole screen, right and bottom NIL the size
// of the image; the file "" gives the text back
xBool GtDispImage( const char *file, int left, int top, int right, int bottom )
{
   ITEM  image = ITEM_NIL_INIT;
   ITEM  area = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool shown;

   ItemPutC( &image, IIF( file, file, "" ) );
   if( left != NIL && top != NIL )
   {
      ArrayNew( &area, IIF( right != NIL && bottom != NIL, 4, 2 ) );
      ArraySetNI( &area, 1, left );
      ArraySetNI( &area, 2, top );
      ArraySetNI( &area, 3, right );
      ArraySetNI( &area, 4, bottom );
   }

   wtuiStart();
   gtInfo( GT_DISPIMAGE, &image, &area, &result );
   shown = IIF( ItemGetL( &result ), T, F );

   ItemClear( &result );
   ItemClear( &area );
   ItemClear( &image );

   return shown;
}

// The file dialog: options { cType "OPEN" | "SAVE" | "FOLDER", cTitle, cLocation, aFilters, lMany },
// result { lOk, aFiles, nFilter, cError }
xBool GtFileDialog( ITEM *options, ITEM *result )
{
   wtuiStart();
   gtInfo( GT_FILEDIALOG, options, NULL, result );

   return IIF( ItemGetL( ArrayGetItemPtr( result, 1 ) ), T, F );
}

// The text of the clipboard
const char *GtGetClipboard( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_CLIPBOARDDATA, NULL, &text );
}

// 0 the close button ends the program, 1 it gives K_CLOSE, 2 it is disabled
int GtGetCloseMode( void )
{
   return wtuiInfoGetNI( GT_CLOSEMODE );
}

double GtGetContentScale( void )
{
   return wtuiInfoGetND( GT_CONTENTSCALE );
}

// The blink rate of the cursor in milliseconds
int GtGetCursorBlinkRate( void )
{
   return wtuiInfoGetNI( GT_CURSORBLINKRATE );
}

int GtGetDesktopCols( void )
{
   return wtuiInfoGetNI( GT_DESKTOPCOLS );
}

int GtGetDesktopDepth( void )
{
   return wtuiInfoGetNI( GT_DESKTOPDEPTH );
}

int GtGetDesktopHeight( void )
{
   return wtuiInfoGetNI( GT_DESKTOPHEIGHT );
}

int GtGetDesktopRows( void )
{
   return wtuiInfoGetNI( GT_DESKTOPROWS );
}

int GtGetDesktopWidth( void )
{
   return wtuiInfoGetNI( GT_DESKTOPWIDTH );
}

double GtGetDisplayScale( void )
{
   return wtuiInfoGetND( GT_DISPLAYSCALE );
}

const char *GtGetFontName( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_FONTNAME, NULL, &text );
}

// The height of a cell in pixels
int GtGetFontSize( void )
{
   return wtuiInfoGetNI( GT_FONTSIZE );
}

// The width of a cell in pixels
int GtGetFontWidth( void )
{
   return wtuiInfoGetNI( GT_FONTWIDTH );
}

int GtGetLogicalHeight( void )
{
   return wtuiInfoGetNI( GT_LOGICALHEIGHT );
}

int GtGetLogicalWidth( void )
{
   return wtuiInfoGetNI( GT_LOGICALWIDTH );
}

// The position of the mouse on the window in pixels
void GtGetMouseXY( int *x, int *y )
{
   wtuiInfoGetPair( GT_MOUSEPOS_XY, x, y );
}

int GtGetOutputHeight( void )
{
   return wtuiInfoGetNI( GT_OUTPUTHEIGHT );
}

int GtGetOutputWidth( void )
{
   return wtuiInfoGetNI( GT_OUTPUTWIDTH );
}

// One color of the palette as 0x00BBGGRR
int GtGetPalette( int index )
{
   ITEM color = ITEM_NIL_INIT;
   ITEM result = ITEM_NIL_INIT;
   int  rgb;

   ItemPutNI( &color, index );
   wtuiStart();
   gtInfo( GT_PALETTE, &color, NULL, &result );
   rgb = ItemGetNI( &result );
   ItemClear( &result );

   return rgb;
}

double GtGetPixelDensity( void )
{
   return wtuiInfoGetND( GT_PIXELDENSITY );
}

const char *GtGetRendererName( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_RENDERERNAME, NULL, &text );
}

int GtGetScreenDepth( void )
{
   return wtuiInfoGetNI( GT_SCREENDEPTH );
}

// The height of the screen in pixels
int GtGetScreenHeight( void )
{
   return wtuiInfoGetNI( GT_SCREENHEIGHT );
}

// The width of the screen in pixels
int GtGetScreenWidth( void )
{
   return wtuiInfoGetNI( GT_SCREENWIDTH );
}

// "LIGHT", "DARK" or "UNKNOWN"
const char *GtGetSystemTheme( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_SYSTEMTHEME, NULL, &text );
}

const char *GtGetTitle( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_WINTITLE, NULL, &text );
}

// The name of the driver, full the long name
const char *GtGetVersion( xBool full )
{
   static char *text = NULL;
   ITEM         type = ITEM_NIL_INIT;

   ItemPutNI( &type, full != 0 );

   return wtuiInfoGetC( GT_VERSION, &type, &text );
}

// The rows of the largest screen
int GtGetViewMaxHeight( void )
{
   return wtuiInfoGetNI( GT_VIEWMAXHEIGHT );
}

// The columns of the largest screen
int GtGetViewMaxWidth( void )
{
   return wtuiInfoGetNI( GT_VIEWMAXWIDTH );
}

int GtGetViewportHeight( void )
{
   return wtuiInfoGetNI( GT_VIEWPORTHEIGHT );
}

int GtGetViewportWidth( void )
{
   return wtuiInfoGetNI( GT_VIEWPORTWIDTH );
}

// The handle of the window in the system, NULL without a window
void *GtGetWindowHandle( void )
{
   ITEM  result = ITEM_NIL_INIT;
   void *handle;

   wtuiStart();
   gtInfo( GT_WINHANDLE, NULL, NULL, &result );
   handle = IIF( IS_NUMERIC( &result ), ( void * )( intptr_t )ItemGetNInt( &result ), ItemGetPtr( &result ) );
   ItemClear( &result );

   return handle;
}

int GtGetWindowHeight( void )
{
   return wtuiInfoGetNI( GT_WINDOWHEIGHT );
}

double GtGetWindowOpacity( void )
{
   return wtuiInfoGetND( GT_WINDOWOPACITY );
}

// The position of the window on the desktop in pixels
void GtGetWindowPos( int *x, int *y )
{
   wtuiInfoGetPair( GT_SETPOS_XY, x, y );
}

int GtGetWindowWidth( void )
{
   return wtuiInfoGetNI( GT_WINDOWWIDTH );
}

xBool GtIsAlt( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_ALT );
}

// Alt+Enter switches the full screen
xBool GtIsAltEnter( void )
{
   return wtuiInfoGetL( GT_ALTENTER );
}

// The program draws on the alternate screen of the terminal; at the end the screen of the shell comes back
xBool GtIsAltScreen( void )
{
   return wtuiInfoGetL( GT_ALTSCREEN );
}

xBool GtIsAlwaysOnTop( void )
{
   return wtuiInfoGetL( GT_WINDOWALWAYSONTOP );
}

xBool GtIsBordered( void )
{
   return wtuiInfoGetL( GT_WINDOWBORDERED );
}

xBool GtIsCapsLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_CAPSLOCK );
}

xBool GtIsCtrl( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_CTRL );
}

xBool GtIsFontBold( void )
{
   return IIF( wtuiInfoGetNI( GT_FONTWEIGHT ) == GT_FONTW_BOLD, T, F );
}

// The background of a cell is cleared before its character
xBool GtIsFontClearBackground( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_CLRBKG );
}

// The box characters are drawn, not taken from the font
xBool GtIsFontDrawBox( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_DRAWBOX );
}

// Every character takes the width of a cell
xBool GtIsFontFixMetric( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_FIXMETRIC );
}

// A character narrower than the cell is not stretched
xBool GtIsFontNoStretch( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_NOSTRETCH );
}

// The edges of the font are smoothed
xBool GtIsFontSmooth( void )
{
   return IIF( wtuiInfoGetNI( GT_FONTQUALITY ) == GT_FONTQ_HIGH, T, F );
}

xBool GtIsFullScreen( void )
{
   return wtuiInfoGetL( GT_ISFULLSCREEN );
}

xBool GtIsGraphic( void )
{
   return wtuiInfoGetL( GT_ISGRAPHIC );
}

xBool GtIsInsert( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_INSERT );
}

xBool GtIsMaximized( void )
{
   return wtuiInfoGetL( GT_MAXIMIZED );
}

xBool GtIsMinimized( void )
{
   return wtuiInfoGetL( GT_MINIMIZED );
}

// The window takes the mouse
xBool GtIsMouse( void )
{
   return wtuiInfoGetL( GT_MOUSESTATUS );
}

xBool GtIsNumLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_NUMLOCK );
}

xBool GtIsResizable( void )
{
   return wtuiInfoGetL( GT_RESIZABLE );
}

// A new size of the window changes the font, not the rows and columns
xBool GtIsResizeFont( void )
{
   return wtuiInfoGetL( GT_RESIZEFONT );
}

// The size of the window changes by whole cells
xBool GtIsResizeStep( void )
{
   return wtuiInfoGetL( GT_RESIZESTEP );
}

xBool GtIsScrollLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_SCROLOCK );
}

// Text selected with the mouse goes to the clipboard
xBool GtIsSelectCopy( void )
{
   return wtuiInfoGetL( GT_SELECTCOPY );
}

xBool GtIsShift( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_SHIFT );
}

// The standard error output goes to the window
xBool GtIsStdErrConsole( void )
{
   return wtuiInfoGetL( GT_STDERRCON );
}

// The standard output goes to the window
xBool GtIsStdOutConsole( void )
{
   return wtuiInfoGetL( GT_STDOUTCON );
}

// The character of a key as UTF-8, "" for a key without one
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

// A message box of the system; buttons end with NULL, without them the button OK; the result is the number
// of the chosen button or 0
int GtMsgBox( const char *title, const char *text, const char *buttons[] )
{
   ITEM message = ITEM_NIL_INIT;
   ITEM list = ITEM_NIL_INIT;
   ITEM value = ITEM_NIL_INIT;
   ITEM result = ITEM_NIL_INIT;
   int  choice;

   ArrayNew( &message, 2 );
   ItemPutC( ArrayGetItemPtr( &message, 1 ), IIF( title, title, "" ) );
   ItemPutC( ArrayGetItemPtr( &message, 2 ), IIF( text, text, "" ) );

   for( int i = 0; buttons && buttons[ i ]; ++i )
   {
      if( i == 0 )
         ArrayNew( &list, 0 );

      ItemPutC( &value, buttons[ i ] );
      ArrayAdd( &list, &value );
   }

   wtuiStart();
   gtInfo( GT_MSGBOX, &message, IIF( IS_ARRAY( &list ), &list, NULL ), &result );
   choice = ItemGetNI( &result );

   ItemClear( &result );
   ItemClear( &value );
   ItemClear( &list );
   ItemClear( &message );

   return choice;
}

// Open an address in the program of the system
xBool GtOpenUrl( const char *url )
{
   ITEM  value = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool opened;

   ItemPutC( &value, IIF( url, url, "" ) );
   wtuiStart();
   gtInfo( GT_OPENURL, &value, NULL, &result );
   opened = IIF( ItemGetL( &result ), T, F );
   ItemClear( &result );
   ItemClear( &value );

   return opened;
}

// Put the text of the clipboard into the keyboard buffer
xBool GtPasteClipboard( void )
{
   return wtuiInfoGetL( GT_CLIPBOARDPASTE );
}

// Play a sound file in the background
xBool GtPlaySound( const char *file )
{
   ITEM  value = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool started;

   ItemPutC( &value, IIF( file, file, "" ) );
   wtuiStart();
   gtInfo( GT_SOUND, &value, NULL, &result );
   started = IIF( ItemGetL( &result ), T, F );
   ItemClear( &result );
   ItemClear( &value );

   return started;
}

void GtSetAltEnter( xBool on )
{
   wtuiInfoL( GT_ALTENTER, on );
}

void GtSetAltScreen( xBool on )
{
   wtuiInfoL( GT_ALTSCREEN, on );
}

void GtSetAlwaysOnTop( xBool on )
{
   wtuiInfoL( GT_WINDOWALWAYSONTOP, on );
}

void GtSetBordered( xBool on )
{
   wtuiInfoL( GT_WINDOWBORDERED, on );
}

void GtSetCapsLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_CAPSLOCK, on );
}

void GtSetClipboard( const char *text )
{
   wtuiInfoC( GT_CLIPBOARDDATA, IIF( text, text, "" ) );
}

// 0 the close button ends the program, 1 it gives K_CLOSE, 2 it is disabled
void GtSetCloseMode( int mode )
{
   wtuiInfoNI( GT_CLOSEMODE, mode );
}

// The blink rate of the cursor in milliseconds
void GtSetCursorBlinkRate( int rate )
{
   wtuiInfoNI( GT_CURSORBLINKRATE, rate );
}

// The font name and the size of a cell in pixels; 0 keeps a value
void GtSetFont( const char *name, int height, int width )
{
   if( name && *name )
      wtuiInfoC( GT_FONTNAME, name );

   if( width > 0 )
      wtuiInfoNI( GT_FONTWIDTH, width );

   if( height > 0 )
      wtuiInfoNI( GT_FONTSIZE, height );
}

// The new weight takes effect with the font made again in its size
void GtSetFontBold( xBool on )
{
   wtuiInfoNI( GT_FONTWEIGHT, IIF( on, GT_FONTW_BOLD, GT_FONTW_NORMAL ) );
   wtuiInfoNI( GT_FONTSIZE, wtuiInfoGetNI( GT_FONTSIZE ) );
}

void GtSetFontClearBackground( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_CLRBKG, on );
}

void GtSetFontDrawBox( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_DRAWBOX, on );
}

void GtSetFontFixMetric( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_FIXMETRIC, on );
}

void GtSetFontNoStretch( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_NOSTRETCH, on );
}

// The new quality takes effect with the font made again in its size
void GtSetFontSmooth( xBool on )
{
   wtuiInfoNI( GT_FONTQUALITY, IIF( on, GT_FONTQ_HIGH, GT_FONTQ_DRAFT ) );
   wtuiInfoNI( GT_FONTSIZE, wtuiInfoGetNI( GT_FONTSIZE ) );
}

void GtSetFullScreen( xBool on )
{
   wtuiInfoL( GT_ISFULLSCREEN, on );
}

void GtSetIcon( const char *file )
{
   if( file )
      wtuiInfoC( GT_ICONFILE, file );
}

// The icon from the resources of the program
void GtSetIconResource( const char *name )
{
   if( name )
      wtuiInfoC( GT_ICONRES, name );
}

void GtSetInsert( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_INSERT, on );
}

// A function for every key taken from the buffer: its result is the key, 0 drops the key; NULL removes it
void GtSetKeyFilter( ItemBlock block )
{
   wtuiInfoBlock( GT_INKEYFILTER, block );
}

// A function called before a key is read: a result other than 0 is the key; NULL removes it
void GtSetKeyRead( ItemBlock block )
{
   wtuiInfoBlock( GT_INKEYREAD, block );
}

void GtSetMaximized( xBool on )
{
   wtuiInfoL( GT_MAXIMIZED, on );
}

void GtSetMinimized( xBool on )
{
   wtuiInfoL( GT_MINIMIZED, on );
}

void GtSetMouse( xBool on )
{
   wtuiInfoL( GT_MOUSESTATUS, on );
}

void GtSetNumLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_NUMLOCK, on );
}

// One color of the palette, rgb as 0x00BBGGRR
void GtSetPalette( int index, int rgb )
{
   ITEM color = ITEM_NIL_INIT;
   ITEM value = ITEM_NIL_INIT;

   ItemPutNI( &color, index );
   ItemPutNI( &value, rgb );
   wtuiInfo( GT_PALETTE, &color, &value );
}

void GtSetResizable( xBool on )
{
   wtuiInfoL( GT_RESIZABLE, on );
}

// A function called after the size of the screen changes; NULL removes it
void GtSetResizeCallback( ItemBlock block )
{
   wtuiInfoBlock( GT_RESIZEBLOCK, block );
}

void GtSetResizeFont( xBool on )
{
   wtuiInfoL( GT_RESIZEFONT, on );
}

void GtSetResizeStep( xBool on )
{
   wtuiInfoL( GT_RESIZESTEP, on );
}

// The size of the screen in pixels
void GtSetScreenSize( int width, int height )
{
   wtuiInfoPair( GT_SCREENSIZE, width, height );
}

void GtSetScrollLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_SCROLOCK, on );
}

void GtSetSelectCopy( xBool on )
{
   wtuiInfoL( GT_SELECTCOPY, on );
}

void GtSetStdErrConsole( xBool on )
{
   wtuiInfoL( GT_STDERRCON, on );
}

void GtSetStdOutConsole( xBool on )
{
   wtuiInfoL( GT_STDOUTCON, on );
}

void GtSetTitle( const char *title )
{
   wtuiInfoC( GT_WINTITLE, IIF( title, title, "" ) );
}

void GtSetWindowOpacity( double opacity )
{
   wtuiInfoND( GT_WINDOWOPACITY, opacity );
}

// The position of the window on the desktop in pixels
void GtSetWindowPos( int x, int y )
{
   wtuiInfoPair( GT_SETPOS_XY, x, y );
}

// An item of the system menu which puts key into the keyboard buffer; caption NULL removes it
xBool GtSysMenuAdd( int key, const char *caption )
{
   ITEM  value = ITEM_NIL_INIT;
   ITEM  text = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool done;

   ItemPutNI( &value, key );
   if( caption )
      ItemPutC( &text, caption );

   wtuiStart();
   gtInfo( GT_SYSMENUADD, &value, &text, &result );
   done = IIF( ItemGetL( &result ), T, F );

   ItemClear( &result );
   ItemClear( &text );

   return done;
}

/* ---------------------------------------------------------------------------------------------
   Graphics: drawing on the window in pixels; the names as in xBase, the row (y) first, then the
   column (x)
   --------------------------------------------------------------------------------------------- */

// A primitive of the driver (GFX_*) on the started window
static int wtuiGfx( int type, int top, int left, int bottom, int right, int color )
{
   wtuiStart();

   return gtGfxPrimitive( type, top, left, bottom, right, color );
}

// Start collecting drawing; the window shows it at GDispEnd()
void GDispBegin( void )
{
   wtuiGfx( GFX_ACQUIRESCREEN, 0, 0, 0, 0, 0 );
}

// Show the drawing collected since GDispBegin()
void GDispEnd( void )
{
   wtuiGfx( GFX_RELEASESCREEN, 0, 0, 0, 0, 0 );
}

// Set the drawing mode; returns the mode in use
int GDrawMode( int mode )
{
   return wtuiGfx( GFX_DRAWINGMODE, mode, 0, 0, 0, 0 );
}

// Draw an ellipse or a circle
void GEllipse( int y, int x, int radiusY, int radiusX, int color, xBool filled )
{
   wtuiGfx( IIF( filled, GFX_FILLEDELLIPSE, GFX_ELLIPSE ), y, x, radiusY, radiusX, color );
}

// Fill the area of one color around a pixel
void GFloodFill( int y, int x, int color )
{
   wtuiGfx( GFX_FLOODFILL, y, x, color, 0, 0 );
}

// Get the rectangle of GSetClip(); all zeros when drawing is not limited. A NULL pointer is skipped
void GGetClip( int *top, int *left, int *bottom, int *right )
{
   if( top )
      *top = wtuiGfx( GFX_CLIPTOP, 0, 0, 0, 0, 0 );
   if( left )
      *left = wtuiGfx( GFX_CLIPLEFT, 0, 0, 0, 0, 0 );
   if( bottom )
      *bottom = wtuiGfx( GFX_CLIPBOTTOM, 0, 0, 0, 0, 0 );
   if( right )
      *right = wtuiGfx( GFX_CLIPRIGHT, 0, 0, 0, 0, 0 );
}

// Get the color of a pixel
int GGetPixel( int y, int x )
{
   return wtuiGfx( GFX_GETPIXEL, y, x, 0, 0, 0 );
}

// Draw a line
void GLine( int top, int left, int bottom, int right, int color )
{
   wtuiGfx( GFX_LINE, top, left, bottom, right, color );
}

// A color of red, green and blue, 0 to 255 each
int GMakeColor( int red, int green, int blue )
{
   return wtuiGfx( GFX_MAKECOLOR, red, green, blue, 0, 0 );
}

// Draw a pixel
void GPutPixel( int y, int x, int color )
{
   wtuiGfx( GFX_PUTPIXEL, y, x, color, 0, 0 );
}

// Draw a rectangle
void GRect( int top, int left, int bottom, int right, int color, xBool filled )
{
   wtuiGfx( IIF( filled, GFX_FILLEDRECT, GFX_RECT ), top, left, bottom, right, color );
}

// Limit the drawing to a rectangle; all zeros draw on the whole window again
void GSetClip( int top, int left, int bottom, int right )
{
   wtuiGfx( GFX_SETCLIP, top, left, bottom, right, 0 );
}

// Write a text in pixels; size and width 0 take the size of a cell of the window
void GWriteAt( int top, int left, const char *text, int color, int size, int width )
{
   wtuiStart();
   gtGfxText( top, left, IIF( text, text, "" ), color, size, width );
}

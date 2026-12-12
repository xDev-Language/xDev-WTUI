#include "xdev-wtui-classes-internal.h"
#include "xdev-memoedit.h"
#include "xdev-inkey.h"
#include "xdev-set.h"
#include "xdev-setcursor.h"

#define MEMOEDIT_RAW 0x110000

#define MEMOEDIT_SOFTCR 0x110100

#define MEMOEDIT_SOFT "\xC2\x8D\n"

typedef struct
{
   uint32_t *chars;
   int       length;
   int       capacity;
   xBool     soft;
} MemoEditLine;

typedef struct
{
   MemoEditLine *lines;
   int           count;
   int           capacity;
   int           top;
   int           left;
   int           rows;
   int           cols;
   int           firstRow;
   int           firstCol;
   int           row;
   int           col;
   int           markRow;
   int           markCol;
   int           lineLength;
   int           tabSize;
   xBool         editMode;
   xBool         wordWrap;
   xBool         saved;
   xBool         dirty;
   xBool         finished;
   xBool         drag;
   MemoEditBlock userFunction;
   void         *cargo;
   const char   *eol;
   char          standard[ CLRSTR_LEN ];
   char          marked[ CLRSTR_LEN ];
} MemoEditText;

static void memoeditReserve( MemoEditLine *line, int length )
{
   if( length > line->capacity )
   {
      line->capacity = IIF( length > line->capacity * 2, length, line->capacity * 2 ) + 16;
      line->chars    = xrealloc( line->chars, ( size_t )line->capacity * sizeof( uint32_t ) );
   }
}

static void memoeditAppend( MemoEditLine *line, uint32_t character )
{
   memoeditReserve( line, line->length + 1 );
   line->chars[ line->length++ ] = character;
}

static MemoEditLine *memoeditInsertLine( MemoEditText *memo, int index )
{
   MemoEditLine *line;

   if( memo->count == memo->capacity )
   {
      memo->capacity = memo->capacity * 2 + 16;
      memo->lines    = xrealloc( memo->lines, ( size_t )memo->capacity * sizeof( MemoEditLine ) );
   }

   memmove( &memo->lines[ index + 1 ], &memo->lines[ index ], ( size_t )( memo->count - index ) * sizeof( MemoEditLine ) );
   ++memo->count;
   line = &memo->lines[ index ];
   memset( line, 0, sizeof( MemoEditLine ) );

   return line;
}

static void memoeditRemoveLine( MemoEditText *memo, int index )
{
   xfree( memo->lines[ index ].chars );
   --memo->count;
   memmove( &memo->lines[ index ], &memo->lines[ index + 1 ], ( size_t )( memo->count - index ) * sizeof( MemoEditLine ) );
}

static void memoeditInsertChars( MemoEditLine *line, int index, const uint32_t *chars, int count )
{
   if( count <= 0 )
      return;

   memoeditReserve( line, line->length + count );
   memmove( line->chars + index + count, line->chars + index, ( size_t )( line->length - index ) * sizeof( uint32_t ) );
   memcpy( line->chars + index, chars, ( size_t )count * sizeof( uint32_t ) );
   line->length += count;
}

static void memoeditRemoveChars( MemoEditLine *line, int index, int count )
{
   memmove( line->chars + index, line->chars + index + count, ( size_t )( line->length - index - count ) * sizeof( uint32_t ) );
   line->length -= count;
}

static void memoeditFreeLines( MemoEditText *memo )
{
   for( int i = 0; i < memo->count; ++i )
      xfree( memo->lines[ i ].chars );

   xfree( memo->lines );
   memo->lines    = NULL;
   memo->count    = 0;
   memo->capacity = 0;
}

static int memoeditWidth( const MemoEditText *memo, uint32_t character, int col )
{
   return IIF( character == '\t', memo->tabSize - col % memo->tabSize, 1 );
}

static int memoeditColumns( const MemoEditText *memo, const MemoEditLine *line, int count )
{
   int col = 0;

   for( int i = 0; i < count; ++i )
      col += memoeditWidth( memo, line->chars[ i ], col );

   return col;
}

static int memoeditIndex( const MemoEditText *memo, const MemoEditLine *line, int col )
{
   int start = 0;

   for( int i = 0; i < line->length; ++i )
   {
      start += memoeditWidth( memo, line->chars[ i ], start );
      if( col < start )
         return i;
   }

   return line->length;
}

static int memoeditCharStart( const MemoEditText *memo, const MemoEditLine *line, int col )
{
   int index = memoeditIndex( memo, line, col );

   return IIF( index < line->length, memoeditColumns( memo, line, index ), col );
}

static xBool memoeditBlank( const MemoEditLine *line, int index )
{
   return IIF( line->chars[ index ] == ' ' || line->chars[ index ] == '\t', T, F );
}

static MemoEditLine *memoeditCurrent( const MemoEditText *memo )
{
   return &memo->lines[ memo->row - 1 ];
}

static xBool memoeditMarked( const MemoEditText *memo, int *fromRow, int *fromIndex, int *toRow, int *toIndex )
{
   int markRow, markIndex, row, index;

   if( !memo->markRow )
      return F;

   markRow   = MIN( memo->markRow, memo->count ) - 1;
   markIndex = memoeditIndex( memo, &memo->lines[ markRow ], memo->markCol );
   row       = MIN( MAX( memo->row, 1 ), memo->count ) - 1;
   index     = memoeditIndex( memo, &memo->lines[ row ], MAX( memo->col, 0 ) );
   if( markRow == row && markIndex == index )
      return F;

   if( markRow < row || ( markRow == row && markIndex < index ) )
   {
      *fromRow   = markRow;
      *fromIndex = markIndex;
      *toRow     = row;
      *toIndex   = index;
   }
   else
   {
      *fromRow   = row;
      *fromIndex = index;
      *toRow     = markRow;
      *toIndex   = markIndex;
   }

   return T;
}

static int memoeditDecode( const char *text, uint32_t **stream, int **positions )
{
   size_t    length   = strlen( text );
   size_t    offset   = 0;
   uint32_t *chars    = xgrabArray( length + 1, sizeof( uint32_t ) );
   int      *place    = IIF( positions, ( int * )xgrabArray( length + 1, sizeof( int ) ), NULL );
   int       count    = 0;
   int       position = 1;

   while( offset < length )
   {
      const unsigned char *p = ( const unsigned char * )text + offset;
      uint32_t             character;
      int                  taken = 1;

      if( place )
         place[ count ] = position;

      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
      {
         chars[ count++ ] = MEMOEDIT_SOFTCR;
         offset += 3;
         taken = 2;
      }
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
      {
         chars[ count++ ] = MEMOEDIT_SOFTCR;
         offset += 2;
         taken = 2;
      }
      else if( p[ 0 ] == '\r' || p[ 0 ] == '\n' )
      {
         chars[ count++ ] = '\n';
         taken            = IIF( ( p[ 1 ] == '\r' || p[ 1 ] == '\n' ) && p[ 1 ] != p[ 0 ], 2, 1 );
         offset += ( size_t )taken;
      }
      else if( utf8Decode( text, length, &offset, &character ) )
         chars[ count++ ] = character;
      else
         chars[ count++ ] = MEMOEDIT_RAW + p[ 0 ];

      position += taken;
   }

   if( place )
   {
      place[ count ] = position;
      *positions     = place;
   }

   *stream = chars;

   return count;
}

static MemoEditLine *memoeditWrap( MemoEditText *memo, int index )
{
   MemoEditLine *line;
   MemoEditLine *next;
   int           blank = 0;

   memoeditInsertLine( memo, index + 1 );
   line = &memo->lines[ index ];
   next = &memo->lines[ index + 1 ];
   for( int i = line->length; i > 0; --i )
   {
      if( line->chars[ i - 1 ] == ' ' || line->chars[ i - 1 ] == '\t' )
      {
         blank = i;
         break;
      }
   }

   if( blank > 0 )
   {
      for( int i = blank; i < line->length; ++i )
         memoeditAppend( next, line->chars[ i ] );

      line->length = blank;
   }

   next->soft = line->soft;
   line->soft = T;

   return next;
}

static int memoeditFlow( MemoEditText *memo, int index, const uint32_t *stream, int count, xBool wrap )
{
   MemoEditLine *line = &memo->lines[ index ];
   int           col  = memoeditColumns( memo, line, line->length );

   for( int i = 0; i < count; ++i )
   {
      uint32_t character = stream[ i ];
      xBool    blank     = IIF( character == ' ' || character == '\t', T, F );
      int      width;

      if( character == MEMOEDIT_SOFTCR && wrap )
         continue;

      if( character == MEMOEDIT_SOFTCR || character == '\n' )
      {
         memo->lines[ index ].soft = IIF( character == MEMOEDIT_SOFTCR, T, F );
         line                      = memoeditInsertLine( memo, ++index );
         col                       = 0;
         continue;
      }

      width = memoeditWidth( memo, character, col );
      if( wrap && col + width > memo->lineLength )
      {
         if( blank )
         {
            memoeditAppend( line, character );
            line = memoeditWrap( memo, index++ );
            col  = 0;
            continue;
         }

         line  = memoeditWrap( memo, index++ );
         col   = memoeditColumns( memo, line, line->length );
         width = memoeditWidth( memo, character, col );
      }

      memoeditAppend( line, character );
      col += width;
   }

   return index;
}

static void memoeditLoad( MemoEditText *memo, const char *text )
{
   uint32_t *stream;
   int       length = memoeditDecode( text, &stream, NULL );

   memoeditInsertLine( memo, 0 );
   memoeditFlow( memo, 0, stream, length, memo->wordWrap );
   xfree( stream );
}

static size_t memoeditEncode( char *text, uint32_t character )
{
   if( character >= MEMOEDIT_RAW )
   {
      *text = ( char )( character - MEMOEDIT_RAW );
      return 1;
   }

   return utf8Encode( text, character );
}

static char *memoeditJoin( const MemoEditText *memo )
{
   size_t size = 1;
   char  *text;
   char  *p;

   for( int i = 0; i < memo->count; ++i )
      size += ( size_t )memo->lines[ i ].length * 4 + 3;

   p = text = xgrab( size );
   for( int i = 0; i < memo->count; ++i )
   {
      const MemoEditLine *line = &memo->lines[ i ];

      for( int j = 0; j < line->length; ++j )
         p += memoeditEncode( p, line->chars[ j ] );

      if( i < memo->count - 1 )
      {
         const char *end   = IIF( line->soft, MEMOEDIT_SOFT, memo->eol );
         size_t      bytes = strlen( end );

         memcpy( p, end, bytes );
         p += bytes;
      }
   }

   *p = '\0';

   return text;
}

static void memoeditWriteCells( int row, int col, const uint32_t *cells, int count, const char *color )
{
   char *text;
   char *p;

   if( count <= 0 )
      return;

   p = text = xgrab( ( size_t )count * 4 + 1 );
   for( int i = 0; i < count; ++i )
      p += utf8Encode( p, cells[ i ] );

   *p = '\0';
   classesWrite( row, col, text, color );
   xfree( text );
}

static void memoeditDrawRow( const MemoEditText *memo, int windowRow )
{
   int       index = memo->firstRow + windowRow;
   int       last  = memo->firstCol + memo->cols;
   int       count = 0;
   int       from  = 0;
   int       to    = 0;
   int       fromRow, fromIndex, toRow, toIndex;
   uint32_t *cells = xgrabArray( ( size_t )memo->cols, sizeof( uint32_t ) );

   if( index <= memo->count )
   {
      const MemoEditLine *line = &memo->lines[ index - 1 ];
      int                 col  = 0;

      for( int i = 0; i < line->length && col < last; ++i )
      {
         uint32_t character = line->chars[ i ];
         int      width     = memoeditWidth( memo, character, col );

         if( character == '\t' )
            character = ' ';
         else if( character >= MEMOEDIT_RAW )
            character = 0xFFFD;

         for( ; width > 0 && col < last; --width, ++col )
         {
            if( col >= memo->firstCol )
               cells[ count++ ] = character;
         }
      }

      if( memoeditMarked( memo, &fromRow, &fromIndex, &toRow, &toIndex ) && index - 1 >= fromRow && index - 1 <= toRow )
      {
         from = IIF( index - 1 == fromRow, memoeditColumns( memo, line, fromIndex ), 0 ) - memo->firstCol;
         to   = IIF( index - 1 == toRow, memoeditColumns( memo, line, toIndex ), memoeditColumns( memo, line, line->length ) + 1 ) -
                memo->firstCol;
         from = MIN( MAX( from, 0 ), memo->cols );
         to   = MIN( MAX( to, from ), memo->cols );
      }
   }

   for( ; count < memo->cols; ++count )
      cells[ count ] = ' ';

   memoeditWriteCells( memo->top + windowRow, memo->left, cells, from, memo->standard );
   memoeditWriteCells( memo->top + windowRow, memo->left + from, cells + from, to - from, memo->marked );
   memoeditWriteCells( memo->top + windowRow, memo->left + to, cells + to, memo->cols - to, memo->standard );
   xfree( cells );
}

static void memoeditCursor( const MemoEditText *memo )
{
   SetPos( memo->top + memo->row - memo->firstRow, memo->left + memo->col - memo->firstCol );
}

static void memoeditDisplay( const MemoEditText *memo )
{
   DispBegin();
   for( int i = 0; i < memo->rows; ++i )
      memoeditDrawRow( memo, i );

   memoeditCursor( memo );
   DispEnd();
}

static void memoeditClamp( MemoEditText *memo )
{
   memo->row = IIF( memo->row < 1, 1, IIF( memo->row > memo->count, memo->count, memo->row ) );
   memo->col = IIF( memo->col < 0, 0, memo->col );
   if( memo->wordWrap && memo->col > memo->lineLength )
      memo->col = memo->lineLength;

   memo->col = memoeditCharStart( memo, memoeditCurrent( memo ), memo->col );

   memo->firstRow = IIF( memo->firstRow < 1, 1, memo->firstRow );
   if( memo->row < memo->firstRow )
      memo->firstRow = memo->row;
   else if( memo->row > memo->firstRow + memo->rows - 1 )
      memo->firstRow = memo->row - memo->rows + 1;

   memo->firstCol = IIF( memo->firstCol < 0, 0, memo->firstCol );
   if( memo->col < memo->firstCol )
      memo->firstCol = memo->col;
   else if( memo->col > memo->firstCol + memo->cols - 1 )
      memo->firstCol = memo->col - memo->cols + 1;
}

static void memoeditInsertShow( const MemoEditText *memo, xBool start )
{
   xBool insert = IIF( Set( _SET_INSERT, NIL ), T, F );

   SetCursor( IIF( insert, SC_INSERT, SC_NORMAL ) );
   if( ( insert || !start ) && Set( _SET_SCOREBOARD, NIL ) )
   {
      DispOutAt( 0, MaxCol() - 19, IIF( insert, "<insert>", "        " ), NULL );
      memoeditCursor( memo );
   }
}

static xBool memoeditIsKey( int key, int extended, int kx )
{
   int digit = IIF( kx == KX_HOME, '7', IIF( kx == KX_END, '1', '6' ) );

   if( !INKEY_ISEXT( extended ) )
      return IIF( key == K_HOME || key == K_END, T, F );

   if( !INKEY_ISKEY( extended ) )
      return F;

   return IIF( INKEY_VALUE( extended ) == kx || ( INKEY_VALUE( extended ) == digit && ( INKEY_FLAGS( extended ) & KF_KEYPAD ) ), T, F );
}

static int memoeditEnd( const MemoEditText *memo )
{
   const MemoEditLine *line = memoeditCurrent( memo );

   return memoeditColumns( memo, line, line->length );
}

static void memoeditRight( MemoEditText *memo )
{
   const MemoEditLine *line  = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   memo->col = IIF( index < line->length, memoeditColumns( memo, line, index + 1 ), memo->col + 1 );
}

static void memoeditLeft( MemoEditText *memo )
{
   if( memo->col > 0 )
      memo->col = memoeditCharStart( memo, memoeditCurrent( memo ), memo->col - 1 );
}

static void memoeditWordRight( MemoEditText *memo )
{
   const MemoEditLine *line  = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   if( index == line->length )
      return;

   while( index < line->length && !memoeditBlank( line, index ) )
      ++index;

   while( index < line->length && memoeditBlank( line, index ) )
      ++index;

   memo->col = memoeditColumns( memo, line, index );
}

static void memoeditWordLeft( MemoEditText *memo )
{
   const MemoEditLine *line  = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   while( index > 0 && memoeditBlank( line, index - 1 ) )
      --index;

   while( index > 0 && !memoeditBlank( line, index - 1 ) )
      --index;

   memo->col = memoeditColumns( memo, line, index );
}

static void memoeditDown( MemoEditText *memo )
{
   if( memo->editMode )
      ++memo->row;
   else if( memo->firstRow + memo->rows - 1 < memo->count )
   {
      ++memo->firstRow;
      ++memo->row;
   }
}

static void memoeditUp( MemoEditText *memo )
{
   if( memo->editMode )
      --memo->row;
   else if( memo->firstRow > 1 )
   {
      --memo->firstRow;
      --memo->row;
   }
}

static void memoeditPageDown( MemoEditText *memo )
{
   memo->firstRow = MIN( memo->firstRow + memo->rows, MAX( memo->count - memo->rows + 1, memo->firstRow ) );
   memo->row += memo->rows;
}

static void memoeditPageUp( MemoEditText *memo )
{
   memo->firstRow -= memo->rows;
   memo->row -= memo->rows;
}

static xBool memoeditClick( MemoEditText *memo )
{
   int row = MRow();
   int col = MCol();

   if( row < memo->top || row > memo->top + memo->rows - 1 || col < memo->left || col > memo->left + memo->cols - 1 )
      return F;

   memo->row = memo->firstRow + row - memo->top;
   memo->col = memo->firstCol + col - memo->left;

   return T;
}

static xBool memoeditMove( MemoEditText *memo, int key, int extended )
{
   xBool insert = IIF( memo->editMode && Set( _SET_INSERT, NIL ), T, F );

   switch( key )
   {
   case K_UP:
      memoeditUp( memo );
      break;

   case K_DOWN:
      memoeditDown( memo );
      break;

   case K_LEFT:
      memoeditLeft( memo );
      break;

   case K_RIGHT:
      memoeditRight( memo );
      break;

   case K_HOME:
      if( memoeditIsKey( key, extended, KX_HOME ) )
         memo->col = 0;
      else
         memoeditWordLeft( memo );
      break;

   case K_END:
      if( memoeditIsKey( key, extended, KX_END ) )
         memo->col = memoeditEnd( memo );
      else
         memoeditWordRight( memo );
      break;

   case K_CTRL_LEFT:
      memoeditWordLeft( memo );
      break;

   case K_CTRL_RIGHT:
      if( !memoeditIsKey( key, extended, KX_RIGHT ) )
         return F;

      memoeditWordRight( memo );
      break;

   case K_CTRL_HOME:
      memo->row = memo->firstRow;
      memo->col = 0;
      break;

   case K_CTRL_END:
      if( !memoeditIsKey( key, extended, KX_END ) )
         return F;

      memo->row = MIN( memo->firstRow + memo->rows - 1, memo->count );
      memo->col = memoeditEnd( memo );
      break;

   case K_PGUP:
      memoeditPageUp( memo );
      break;

   case K_PGDN:
      memoeditPageDown( memo );
      break;

   case K_CTRL_PGUP:
      memo->row = 1;
      memo->col = 0;
      break;

   case K_CTRL_PGDN:
      memo->row = memo->count;
      memo->col = memoeditEnd( memo );
      break;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      return memoeditClick( memo );

   case K_MWFORWARD:
      memoeditUp( memo );
      break;

   case K_MWBACKWARD:
      memoeditDown( memo );
      break;

   case K_ENTER:
      if( insert )
         return F;

      ++memo->row;
      memo->col = 0;
      break;

   case K_TAB:
      if( insert )
         return F;

      memo->col += memo->tabSize - memo->col % memo->tabSize;
      break;

   default:
      return F;
   }

   return T;
}

#define MEMOEDIT_NONE   0
#define MEMOEDIT_CURSOR 1
#define MEMOEDIT_LINE   2
#define MEMOEDIT_ALL    3

static void memoeditPad( const MemoEditText *memo, MemoEditLine *line, int col )
{
   for( int end = memoeditColumns( memo, line, line->length ); end < col; ++end )
      memoeditAppend( line, ' ' );
}

static int memoeditReform( MemoEditText *memo )
{
   int           first  = memo->row - 1;
   int           last   = first;
   int           count  = 0;
   int           cursor = memoeditIndex( memo, memoeditCurrent( memo ), memo->col );
   uint32_t     *stream;
   xBool         soft;
   MemoEditLine *line;

   if( memo->lineLength < 1 )
      return MEMOEDIT_CURSOR;

   while( last < memo->count - 1 && memo->lines[ last ].soft )
      ++last;

   for( int i = first; i <= last; ++i )
      count += memo->lines[ i ].length;

   stream = xgrabArray( ( size_t )count + 1, sizeof( uint32_t ) );
   count  = 0;
   for( int i = first; i <= last; ++i )
   {
      memcpy( stream + count, memo->lines[ i ].chars, ( size_t )memo->lines[ i ].length * sizeof( uint32_t ) );
      count += memo->lines[ i ].length;
   }

   soft = memo->lines[ last ].soft;
   for( int i = last; i >= first; --i )
      memoeditRemoveLine( memo, i );

   memoeditInsertLine( memo, first )->soft = soft;
   last                                    = memoeditFlow( memo, first, stream, count, T );
   xfree( stream );

   for( int i = first;; ++i )
   {
      line = &memo->lines[ i ];
      if( cursor < line->length || i == last || ( cursor == line->length && !line->soft ) )
      {
         memo->row = i + 1;
         memo->col = memoeditColumns( memo, line, MIN( cursor, line->length ) );
         break;
      }

      cursor -= line->length;
   }

   memo->dirty = T;

   return MEMOEDIT_ALL;
}

static int memoeditType( MemoEditText *memo, uint32_t character )
{
   MemoEditLine *line = memoeditCurrent( memo );
   int           index;

   memoeditPad( memo, line, memo->col );
   index = memoeditIndex( memo, line, memo->col );
   if( Set( _SET_INSERT, NIL ) || index == line->length )
      memoeditInsertChars( line, index, &character, 1 );
   else
      line->chars[ index ] = character;

   memo->col   = memoeditColumns( memo, line, index + 1 );
   memo->dirty = T;
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      return memoeditReform( memo );

   return MEMOEDIT_LINE;
}

static int memoeditEnter( MemoEditText *memo )
{
   if( Set( _SET_INSERT, NIL ) )
   {
      MemoEditLine *line  = memoeditCurrent( memo );
      int           index = memoeditIndex( memo, line, memo->col );
      MemoEditLine *next  = memoeditInsertLine( memo, memo->row );

      line = memoeditCurrent( memo );
      memoeditInsertChars( next, 0, line->chars + index, line->length - index );
      next->soft   = line->soft;
      line->length = index;
      line->soft   = F;
      memo->dirty  = T;
   }
   else if( memo->row == memo->count )
   {
      memoeditInsertLine( memo, memo->count );
      memo->dirty = T;
   }

   ++memo->row;
   memo->col = 0;

   return MEMOEDIT_ALL;
}

static int memoeditDelete( MemoEditText *memo )
{
   MemoEditLine *line = memoeditCurrent( memo );
   MemoEditLine *next;
   int           index = memoeditIndex( memo, line, memo->col );

   if( index < line->length )
   {
      memoeditRemoveChars( line, index, 1 );
      memo->dirty = T;
      return MEMOEDIT_LINE;
   }

   if( memo->row == memo->count )
      return MEMOEDIT_CURSOR;

   next = &memo->lines[ memo->row ];
   memoeditPad( memo, line, memo->col );
   memoeditInsertChars( line, line->length, next->chars, next->length );
   line->soft = next->soft;
   memoeditRemoveLine( memo, memo->row );
   memo->dirty = T;
   line        = memoeditCurrent( memo );
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      return memoeditReform( memo );

   return MEMOEDIT_ALL;
}

static int memoeditBackspace( MemoEditText *memo )
{
   MemoEditLine *line = memoeditCurrent( memo );
   int           index;

   if( memo->col == 0 )
      return MEMOEDIT_CURSOR;

   memo->col = memoeditCharStart( memo, line, memo->col - 1 );
   index     = memoeditIndex( memo, line, memo->col );
   if( index < line->length )
   {
      memoeditRemoveChars( line, index, 1 );
      memo->dirty = T;
   }

   return MEMOEDIT_LINE;
}

static int memoeditDeleteLine( MemoEditText *memo )
{
   if( memo->row == memo->count )
   {
      memoeditCurrent( memo )->length = 0;
      memoeditCurrent( memo )->soft   = F;
   }
   else
   {
      if( memo->row > 1 )
         memo->lines[ memo->row - 2 ].soft = memo->lines[ memo->row - 1 ].soft;

      memoeditRemoveLine( memo, memo->row - 1 );
   }

   memo->dirty = T;

   return MEMOEDIT_ALL;
}

static int memoeditDeleteWord( MemoEditText *memo )
{
   MemoEditLine *line  = memoeditCurrent( memo );
   int           index = memoeditIndex( memo, line, memo->col );
   int           end   = index;

   while( end < line->length && memoeditBlank( line, end ) )
      ++end;

   while( end < line->length && !memoeditBlank( line, end ) )
      ++end;

   if( end > index )
   {
      memoeditRemoveChars( line, index, end - index );
      memo->dirty = T;
   }

   return MEMOEDIT_LINE;
}

static int memoeditInsertToggle( MemoEditText *memo )
{
   Set( _SET_INSERT, IIF( Set( _SET_INSERT, NIL ), F, T ) );
   memoeditInsertShow( memo, F );

   return MEMOEDIT_CURSOR;
}

static int memoeditEdit( MemoEditText *memo, int key, int extended )
{
   const char *text = GtKeyChar( key );

   if( *text )
   {
      size_t   offset = 0;
      uint32_t character;

      utf8Decode( text, strlen( text ), &offset, &character );

      return memoeditType( memo, character );
   }

   switch( key )
   {
   case K_ENTER:
      return memoeditEnter( memo );

   case K_TAB:
      return IIF( Set( _SET_INSERT, NIL ), memoeditType( memo, '\t' ), MEMOEDIT_NONE );

   case K_DEL:
      return memoeditDelete( memo );

   case K_BS:
      return memoeditBackspace( memo );

   case K_CTRL_Y:
      return memoeditDeleteLine( memo );

   case K_CTRL_T:
      return memoeditDeleteWord( memo );

   case K_CTRL_B:
      return IIF( memoeditIsKey( key, extended, KX_RIGHT ), MEMOEDIT_NONE, memoeditReform( memo ) );

   case K_INS:
      return memoeditInsertToggle( memo );
   }

   return MEMOEDIT_NONE;
}

static xBool memoeditAbort( MemoEditText *memo )
{
   char *screen;
   int   answer;

   if( !memo->dirty || !Set( _SET_SCOREBOARD, NIL ) )
      return T;

   screen = SaveScreen( 0, MaxCol() - 19, 0, MaxCol() );
   DispOutAt( 0, MaxCol() - 19, "Abort Edit? (Y/N)", NULL );
   SetPos( 0, MaxCol() - 2 );
   answer = Inkey( 0, INKEY_KEYBOARD );
   RestScreen( 0, MaxCol() - 19, 0, MaxCol(), screen );
   xfree( screen );
   memoeditCursor( memo );
   if( answer != 'Y' && answer != 'y' )
      return F;

   inkeySetLast( K_ESC );

   return T;
}

static void memoeditCopy( const MemoEditText *memo )
{
   const char *eol  = Eol( NULL );
   size_t      size = 1;
   char       *text;
   char       *p;
   int         fromRow, fromIndex, toRow, toIndex;

   if( !memoeditMarked( memo, &fromRow, &fromIndex, &toRow, &toIndex ) )
      return;

   for( int i = fromRow; i <= toRow; ++i )
      size += ( size_t )memo->lines[ i ].length * 4 + strlen( eol );

   p = text = xgrab( size );
   for( int i = fromRow; i <= toRow; ++i )
   {
      const MemoEditLine *line  = &memo->lines[ i ];
      int                 first = IIF( i == fromRow, fromIndex, 0 );
      int                 last  = IIF( i == toRow, toIndex, line->length );

      for( int j = first; j < last; ++j )
         p += memoeditEncode( p, line->chars[ j ] );

      if( i < toRow && !line->soft )
      {
         memcpy( p, eol, strlen( eol ) );
         p += strlen( eol );
      }
   }

   *p = '\0';
   GtSetClipboard( text );
   xfree( text );
}

static int memoeditDeleteMarked( MemoEditText *memo )
{
   MemoEditLine *line;
   int           fromRow, fromIndex, toRow, toIndex;
   xBool         marked = memoeditMarked( memo, &fromRow, &fromIndex, &toRow, &toIndex );

   memo->markRow = 0;
   if( !marked )
      return MEMOEDIT_ALL;

   line = &memo->lines[ fromRow ];
   if( fromRow == toRow )
      memoeditRemoveChars( line, fromIndex, toIndex - fromIndex );
   else
   {
      const MemoEditLine *last = &memo->lines[ toRow ];

      line->length = fromIndex;
      memoeditInsertChars( line, fromIndex, last->chars + toIndex, last->length - toIndex );
      line->soft = last->soft;
      for( int i = toRow; i > fromRow; --i )
         memoeditRemoveLine( memo, i );
   }

   memo->row   = fromRow + 1;
   memo->col   = memoeditColumns( memo, line, fromIndex );
   memo->dirty = T;
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      memoeditReform( memo );

   return MEMOEDIT_ALL;
}

static int memoeditPaste( MemoEditText *memo )
{
   const char   *text = GtGetClipboard();
   MemoEditLine *line;
   uint32_t     *stream;
   uint32_t     *tail;
   int           count, index, rest, last;
   xBool         soft;

   if( !text || !*text )
      return MEMOEDIT_CURSOR;

   count = memoeditDecode( text, &stream, NULL );
   memoeditDeleteMarked( memo );

   line = memoeditCurrent( memo );
   memoeditPad( memo, line, memo->col );
   index = memoeditIndex( memo, line, memo->col );
   rest  = line->length - index;
   tail  = xgrabArray( ( size_t )rest + 1, sizeof( uint32_t ) );
   memcpy( tail, line->chars + index, ( size_t )rest * sizeof( uint32_t ) );
   soft         = line->soft;
   line->length = index;
   line->soft   = F;

   last      = memoeditFlow( memo, memo->row - 1, stream, count, memo->wordWrap );
   line      = &memo->lines[ last ];
   memo->row = last + 1;
   memo->col = memoeditColumns( memo, line, line->length );
   memoeditInsertChars( line, line->length, tail, rest );
   line->soft = soft;
   xfree( tail );
   xfree( stream );
   memo->dirty = T;
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      memoeditReform( memo );

   return MEMOEDIT_ALL;
}

static void memoeditMarkWord( MemoEditText *memo )
{
   const MemoEditLine *line;
   int                 from, to;

   memoeditClamp( memo );
   line = memoeditCurrent( memo );
   from = to = memoeditIndex( memo, line, memo->col );
   while( from > 0 && !memoeditBlank( line, from - 1 ) )
      --from;

   while( to < line->length && !memoeditBlank( line, to ) )
      ++to;

   memo->markRow = memo->row;
   memo->markCol = memoeditColumns( memo, line, from );
   memo->col     = memoeditColumns( memo, line, to );
}

static void memoeditDrag( MemoEditText *memo )
{
   int row = MRow() - memo->top;
   int col = MCol() - memo->left;

   if( !memo->markRow )
   {
      memo->markRow = memo->row;
      memo->markCol = memo->col;
   }

   memo->row = memo->firstRow + MIN( MAX( row, -1 ), memo->rows );
   memo->col = memo->firstCol + MIN( MAX( col, -1 ), memo->cols );
}

static xBool memoeditMarks( int key, int extended, int flags )
{
   int kx = IIF( INKEY_ISKEY( extended ), INKEY_VALUE( extended ), 0 );

   if( !( flags & KF_SHIFT ) )
      return F;

   return IIF( key == K_LBUTTONDOWN || ( kx >= KX_UP && kx <= KX_PGDN ), T, F );
}

static int memoeditBlock( MemoEditText *memo, int key, int extended, int flags )
{
   int   kx    = IIF( INKEY_ISKEY( extended ), INKEY_VALUE( extended ), 0 );
   xBool shift = IIF( flags & KF_SHIFT, T, F );
   int   fromRow, fromIndex, toRow, toIndex;

   if( key == K_CTRL_INS )
   {
      memoeditCopy( memo );
      return MEMOEDIT_CURSOR;
   }

   if( kx == KX_INS && shift )
      return IIF( memo->editMode, memoeditPaste( memo ), MEMOEDIT_CURSOR );

   if( !memo->editMode || !memoeditMarked( memo, &fromRow, &fromIndex, &toRow, &toIndex ) )
      return MEMOEDIT_NONE;

   if( key == K_DEL || key == K_BS )
   {
      if( kx == KX_DEL && shift )
         memoeditCopy( memo );

      return memoeditDeleteMarked( memo );
   }

   if( *GtKeyChar( key ) )
      memoeditDeleteMarked( memo );

   return MEMOEDIT_NONE;
}

static int memoeditDefault( MemoEditText *memo, int key, int extended, xBool ask )
{
   int refresh = MEMOEDIT_NONE;

   if( key == K_CTRL_W && !memoeditIsKey( key, extended, KX_END ) )
   {
      memo->saved    = T;
      memo->finished = T;
      return MEMOEDIT_CURSOR;
   }

   if( key == K_ESC )
   {
      if( !memo->editMode || !ask || memoeditAbort( memo ) )
         memo->finished = T;

      return MEMOEDIT_CURSOR;
   }

   if( memo->editMode )
      refresh = memoeditEdit( memo, key, extended );

   if( refresh == MEMOEDIT_NONE && memoeditMove( memo, key, extended ) )
      refresh = MEMOEDIT_CURSOR;

   return refresh;
}

static xBool memoeditConfigurable( const MemoEditText *memo, int key, int extended )
{
   if( !memo->editMode )
      return F;

   switch( key )
   {
   case K_CTRL_Y:
   case K_CTRL_T:
   case K_INS:
   case K_ESC:
      return T;

   case K_CTRL_B:
      return IIF( memoeditIsKey( key, extended, KX_RIGHT ), F, T );

   case K_CTRL_W:
      return IIF( memoeditIsKey( key, extended, KX_END ), F, T );
   }

   return F;
}

static int memoeditCall( MemoEditText *memo, int mode )
{
   int cursor = SetCursor( NIL );
   int answer = memo->userFunction( mode, memo->row, memo->col, memo->cargo );

   SetCursor( cursor );
   memoeditCursor( memo );

   return answer;
}

static int memoeditAnswer( MemoEditText *memo, int key, int extended, int answer, xBool configurable )
{
   switch( answer )
   {
   case ME_DEFAULT:
      return IIF( configurable, memoeditDefault( memo, key, extended, F ), MEMOEDIT_NONE );

   case ME_DATA:
      if( memo->editMode && *GtKeyChar( key ) )
         return memoeditEdit( memo, key, extended );

      return MEMOEDIT_NONE;

   case ME_TOGGLEWRAP:
      memo->wordWrap = IIF( !memo->wordWrap && memo->lineLength >= 1, T, F );
      return MEMOEDIT_CURSOR;

   case ME_WORDRIGHT:
      memoeditWordRight( memo );
      return MEMOEDIT_CURSOR;

   case ME_BOTTOMRIGHT:
      memo->row = MIN( memo->firstRow + memo->rows - 1, memo->count );
      memo->col = memoeditEnd( memo );
      return MEMOEDIT_CURSOR;
   }

   if( answer >= 1 && answer <= 31 )
      return memoeditDefault( memo, answer, answer, F );

   return MEMOEDIT_NONE;
}

static void memoeditInit( MemoEditText *memo, const char *text )
{
   xBool wrap = memo->wordWrap;

   for( ;; )
   {
      int answer = memoeditCall( memo, ME_INIT );

      if( answer == K_INS )
      {
         if( memo->editMode )
            Set( _SET_INSERT, IIF( Set( _SET_INSERT, NIL ), F, T ) );
      }
      else if( answer == ME_TOGGLEWRAP )
         memo->wordWrap = IIF( !memo->wordWrap && memo->lineLength >= 1, T, F );
      else if( answer != ME_TOGGLESCROLL )
         break;
   }

   if( memo->wordWrap != wrap )
   {
      memoeditFreeLines( memo );
      memoeditLoad( memo, text );
      memoeditClamp( memo );
   }
}

static void memoeditRun( MemoEditText *memo )
{
   xBool idle = T;

   while( !memo->finished )
   {
      int   extended;
      int   key;
      int   flags;
      int   firstRow = memo->firstRow;
      int   firstCol = memo->firstCol;
      int   refresh;
      xBool marked = IIF( memo->markRow, T, F );
      xBool configurable;

      if( memo->userFunction && idle && NextKey() == 0 )
         memoeditCall( memo, ME_IDLE );

      idle     = T;
      extended = Inkey( 0, INKEY_KEYBOARD | INKEY_MOVE | INKEY_LDOWN | INKEY_LUP | INKEY_RDOWN | INKEY_MMIDDLE | INKEY_MWHEEL | INKEY_EXT );
      key      = IIF( INKEY_ISEXT( extended ), inkeyKeyStd( extended ), extended );
      flags    = IIF( INKEY_ISEXT( extended ) && !INKEY_ISMOUSEPOS( extended ), INKEY_FLAGS( extended ), 0 );
      if( key == K_MBUTTONUP )
         continue;

      if( key == K_LBUTTONUP || ( key == K_MOUSEMOVE && !memo->drag ) )
      {
         memo->drag = IIF( key == K_LBUTTONUP, F, memo->drag );
         idle       = F;
         continue;
      }

      if( key == K_MOUSEMOVE )
      {
         memoeditDrag( memo );
         idle    = F;
         refresh = MEMOEDIT_ALL;
      }
      else
      {
         if( classesSetKey( key ) )
            continue;

         refresh = memoeditBlock( memo, key, extended, flags );
      }

      if( refresh == MEMOEDIT_NONE )
      {
         if( !memoeditMarks( key, extended, flags ) )
            memo->markRow = 0;
         else if( !memo->markRow )
         {
            memo->markRow = memo->row;
            memo->markCol = memo->col;
         }

         configurable = memoeditConfigurable( memo, key, extended );
         if( memo->userFunction && configurable )
            refresh = MEMOEDIT_NONE;
         else
            refresh = memoeditDefault( memo, key, extended, T );

         if( memo->userFunction && refresh == MEMOEDIT_NONE )
         {
            int answer = memoeditCall( memo, IIF( memo->dirty, ME_UNKEYX, ME_UNKEY ) );

            refresh = memoeditAnswer( memo, key, extended, answer, configurable );
         }

         if( refresh != MEMOEDIT_NONE && key == K_LBUTTONDOWN )
            memo->drag = T;
         else if( refresh != MEMOEDIT_NONE && key == K_LDBLCLK )
            memoeditMarkWord( memo );
      }

      if( marked || memo->markRow )
         refresh = MEMOEDIT_ALL;

      if( refresh == MEMOEDIT_NONE || memo->finished )
         continue;

      memoeditClamp( memo );
      DispBegin();
      if( refresh == MEMOEDIT_ALL || memo->firstRow != firstRow || memo->firstCol != firstCol )
         memoeditDisplay( memo );
      else
      {
         if( refresh == MEMOEDIT_LINE )
            memoeditDrawRow( memo, memo->row - memo->firstRow );

         memoeditCursor( memo );
      }

      DispEnd();
   }
}

static const char *memoeditKeep( char **buffer, char *result )
{
   xfree( *buffer );
   *buffer = result;

   return result;
}

const char *MemoEdit( const char *text, int top, int left, int bottom, int right, int editMode, MemoEditBlock userFunction, int lineLength,
                      int tabSize, int textBufferRow, int textBufferColumn, int windowRow, int windowColumn, void *cargo )
{
   static char *buffer;
   MemoEditText memo;
   char        *result;
   char        *own;

   text   = IIF( text, text, "" );
   top    = IIF( top == NIL || top < 0, 0, top );
   left   = IIF( left == NIL || left < 0, 0, left );
   bottom = IIF( bottom == NIL || bottom > MaxRow(), MaxRow(), bottom );
   right  = IIF( right == NIL || right > MaxCol(), MaxCol(), right );
   if( bottom < top || right < left )
      return memoeditKeep( &buffer, xstrdup( text ) );

   own  = xstrdup( text );
   text = own;

   memset( &memo, 0, sizeof( memo ) );
   memo.top        = top;
   memo.left       = left;
   memo.rows       = bottom - top + 1;
   memo.cols       = right - left + 1;
   memo.lineLength = IIF( lineLength == NIL, right - left, lineLength );
   memo.wordWrap   = IIF( memo.lineLength >= 1, T, F );
   memo.tabSize    = IIF( tabSize == NIL || tabSize < 1, 4, tabSize );
   if( memo.wordWrap && memo.tabSize > memo.lineLength )
      memo.tabSize = memo.lineLength;

   memo.editMode = IIF( editMode == NIL || editMode, T, F );
   memo.eol      = Eol( text );
   memo.row      = IIF( textBufferRow == NIL, 1, textBufferRow );
   memo.col      = IIF( textBufferColumn == NIL, 0, textBufferColumn );
   memo.firstRow = memo.row - IIF( windowRow == NIL, 0, windowRow );
   memo.firstCol = memo.col - IIF( windowColumn == NIL, memo.col, windowColumn );
   classesColor( SetColor( NULL ), 1, memo.standard, sizeof( memo.standard ) );
   classesColor( SetColor( NULL ), 2, memo.marked, sizeof( memo.marked ) );

   memoeditLoad( &memo, text );
   memoeditClamp( &memo );

   if( userFunction == ME_DISPLAY )
      memoeditDisplay( &memo );
   else
   {
      int cursor = SetCursor( NIL );

      memo.userFunction = userFunction;
      memo.cargo        = cargo;
      if( userFunction )
         memoeditInit( &memo, text );

      memoeditDisplay( &memo );
      if( memo.editMode )
         memoeditInsertShow( &memo, T );

      memoeditRun( &memo );
      SetCursor( cursor );
   }

   if( memo.saved )
   {
      result = memoeditJoin( &memo );
      xfree( own );
   }
   else
      result = own;

   memoeditFreeLines( &memo );

   return memoeditKeep( &buffer, result );
}

typedef struct
{
   uint32_t *chars;
   int      *positions;
   int       count;
   int       lineLength;
   int       tabSize;
   xBool     wrap;
} MemoEditLines;

typedef struct
{
   int start;
   int end;
   int next;
} MemoEditSpan;

static void memoeditLinesOpen( MemoEditLines *lines, const char *text, int lineLength, int tabSize, int wrap )
{
   lines->count      = memoeditDecode( IIF( text, text, "" ), &lines->chars, &lines->positions );
   lines->lineLength = IIF( lineLength == NIL || lineLength < 1, 79, lineLength );
   lines->tabSize    = IIF( tabSize == NIL || tabSize < 1, 4, tabSize );
   lines->wrap       = IIF( wrap == NIL || wrap, T, F );
   if( lines->wrap && lines->tabSize > lines->lineLength )
      lines->tabSize = lines->lineLength;
}

static void memoeditLinesClose( MemoEditLines *lines )
{
   xfree( lines->chars );
   xfree( lines->positions );
}

static int memoeditLinesWidth( const MemoEditLines *lines, uint32_t character, int col )
{
   return IIF( character == '\t', lines->tabSize - col % lines->tabSize, 1 );
}

static xBool memoeditLinesSpan( const MemoEditLines *lines, int first, MemoEditSpan *span )
{
   int col   = 0;
   int blank = -1;
   int i;

   if( first >= lines->count )
      return F;

   span->start = first;
   for( i = first; i < lines->count; ++i )
   {
      uint32_t character = lines->chars[ i ];
      xBool    isBlank   = IIF( character == ' ' || character == '\t', T, F );
      int      width;

      if( character == MEMOEDIT_SOFTCR && lines->wrap )
         continue;

      if( character == MEMOEDIT_SOFTCR || character == '\n' )
      {
         span->end  = i;
         span->next = i + 1;
         return T;
      }

      width = memoeditLinesWidth( lines, character, col );
      if( lines->wrap && col + width > lines->lineLength && i > first )
      {
         if( isBlank )
         {
            span->end = span->next = i + 1;
            return T;
         }

         span->end = span->next = IIF( blank > first, blank, i );
         return T;
      }

      if( isBlank )
         blank = i + 1;

      col += width;
   }

   span->end = span->next = i;

   return T;
}

static xBool memoeditLinesFind( const MemoEditLines *lines, int number, MemoEditSpan *span )
{
   int first = 0;

   if( number < 1 )
      return F;

   while( memoeditLinesSpan( lines, first, span ) )
   {
      if( --number == 0 )
         return T;

      first = span->next;
   }

   return F;
}

static char *memoeditReplace( const char *text, const char *hard, const char *soft )
{
   size_t length     = strlen( text );
   size_t hardLength = IIF( hard, strlen( hard ), 0 );
   size_t softLength = strlen( soft );
   size_t size       = length + 1;
   size_t used       = 0;
   char  *result     = xgrab( size );

   for( size_t offset = 0; offset < length; )
   {
      const unsigned char *p         = ( const unsigned char * )text + offset;
      const char          *put       = NULL;
      size_t               putLength = 0;
      size_t               taken     = 1;

      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
      {
         put       = soft;
         putLength = softLength;
         taken     = 3;
      }
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
      {
         put       = soft;
         putLength = softLength;
         taken     = 2;
      }
      else if( p[ 0 ] == '\r' || p[ 0 ] == '\n' )
      {
         taken     = IIF( ( p[ 1 ] == '\r' || p[ 1 ] == '\n' ) && p[ 1 ] != p[ 0 ], 2, 1 );
         put       = IIF( hard, hard, ( const char * )p );
         putLength = IIF( hard, hardLength, taken );
      }
      else
      {
         uint32_t character;
         size_t   start = offset;

         utf8Decode( text, length, &offset, &character );
         memcpy( result + used, text + start, offset - start );
         used += offset - start;
         continue;
      }

      if( putLength > taken )
      {
         size += putLength - taken;
         result = xrealloc( result, size );
      }

      memcpy( result + used, put, putLength );
      used += putLength;
      offset += taken;
   }

   result[ used ] = '\0';

   return result;
}

static const char *memoeditHardEol( const char *text )
{
   size_t length = strlen( text );
   xBool  lf     = F;
   xBool  cr     = F;

   for( size_t offset = 0; offset < length; )
   {
      const unsigned char *p = ( const unsigned char * )text + offset;
      uint32_t             character;

      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
         offset += 3;
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
         offset += 2;
      else if( p[ 0 ] == '\r' && p[ 1 ] == '\n' )
         return "\r\n";
      else if( p[ 0 ] == '\n' )
      {
         lf = T;
         ++offset;
      }
      else if( p[ 0 ] == '\r' )
      {
         cr = T;
         ++offset;
      }
      else
         utf8Decode( text, length, &offset, &character );
   }

   if( lf )
      return "\n";

   if( cr )
      return "\r";

   return Eol( NULL );
}

const char *HardCR( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return memoeditKeep( &buffer, memoeditReplace( text, NULL, memoeditHardEol( text ) ) );
}

const char *MemoLine( const char *text, int lineLength, int lineNumber, int tabSize, int wrap )
{
   static char  *buffer;
   MemoEditLines lines;
   MemoEditSpan  span;
   char         *result;
   size_t        used = 0;
   int           col  = 0;

   memoeditLinesOpen( &lines, text, lineLength, tabSize, wrap );
   if( !memoeditLinesFind( &lines, lineNumber, &span ) )
   {
      memoeditLinesClose( &lines );
      return "";
   }

   result = xgrab( ( size_t )lines.lineLength * 4 + 1 );
   for( int i = span.start; i < span.end && col < lines.lineLength; ++i )
   {
      uint32_t character = lines.chars[ i ];

      if( character == MEMOEDIT_SOFTCR )
         continue;

      if( character == '\t' )
      {
         for( int width = memoeditLinesWidth( &lines, character, col ); width > 0 && col < lines.lineLength; --width, ++col )
            result[ used++ ] = ' ';
      }
      else
      {
         used += memoeditEncode( result + used, character );
         ++col;
      }
   }

   for( ; col < lines.lineLength; ++col )
      result[ used++ ] = ' ';

   result[ used ] = '\0';
   memoeditLinesClose( &lines );

   return memoeditKeep( &buffer, result );
}

const char *MemoTran( const char *text, const char *hardCR, const char *softCR )
{
   static char *buffer;

   return memoeditKeep( &buffer, memoeditReplace( IIF( text, text, "" ), IIF( hardCR, hardCR, ";" ), IIF( softCR, softCR, " " ) ) );
}

int MLCount( const char *text, int lineLength, int tabSize, int wrap )
{
   MemoEditLines lines;
   MemoEditSpan  span;
   int           first = 0;
   int           count = 0;

   memoeditLinesOpen( &lines, text, lineLength, tabSize, wrap );
   while( memoeditLinesSpan( &lines, first, &span ) )
   {
      ++count;
      first = span.next;
   }

   memoeditLinesClose( &lines );

   return count;
}

int MLCToPos( const char *text, int lineLength, int line, int col, int tabSize, int wrap )
{
   MemoEditLines lines;
   MemoEditSpan  span;
   int           position;

   memoeditLinesOpen( &lines, text, lineLength, tabSize, wrap );
   if( !memoeditLinesFind( &lines, IIF( line < 1, 1, line ), &span ) )
      position = lines.positions[ lines.count ];
   else
   {
      int i  = span.start;
      int at = 0;

      for( ; i < span.end; ++i )
      {
         if( lines.chars[ i ] == MEMOEDIT_SOFTCR )
            continue;

         at += memoeditLinesWidth( &lines, lines.chars[ i ], at );
         if( at > col )
            break;
      }

      position = lines.positions[ i ];
   }

   memoeditLinesClose( &lines );

   return position;
}

int MLPos( const char *text, int lineLength, int line, int tabSize, int wrap )
{
   return MLCToPos( text, lineLength, line, 0, tabSize, wrap );
}

void MPosToLC( const char *text, int lineLength, int position, int tabSize, int wrap, int *line, int *col )
{
   MemoEditLines lines;
   MemoEditSpan  span;
   int           first  = 0;
   int           number = 0;
   int           at     = 0;

   memoeditLinesOpen( &lines, text, lineLength, tabSize, wrap );
   while( memoeditLinesSpan( &lines, first, &span ) )
   {
      ++number;
      at = 0;
      for( int i = span.start; i < span.end && lines.positions[ i ] < position; ++i )
      {
         if( lines.chars[ i ] != MEMOEDIT_SOFTCR )
            at += memoeditLinesWidth( &lines, lines.chars[ i ], at );
      }

      if( span.next >= lines.count || position < lines.positions[ span.next ] )
         break;

      first = span.next;
   }

   memoeditLinesClose( &lines );

   if( line )
      *line = IIF( number, number, 1 );

   if( col )
      *col = at;
}

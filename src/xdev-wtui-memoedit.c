/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-memoedit.c
 *
 */

/* MemoEdit(): a text editor in a window of the screen; Ctrl+W ends with the edited text, Esc
   gives up with the text as it came; a user function may take over the keys */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-memoedit.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

/* A byte that is not correct UTF-8 is kept as MEMOEDIT_RAW + the byte, so that it goes back
   into the text as it came */
#define MEMOEDIT_RAW     0x110000

/* A soft carriage return of the text while it is decoded */
#define MEMOEDIT_SOFTCR  0x110100

/* The soft carriage return in the result: U+008D in UTF-8 and LF */
#define MEMOEDIT_SOFT    "\xC2\x8D\n"

/* One line of the text */
typedef struct
{
   uint32_t *chars;      /* the characters, tabs included */
   int       length;     /* the characters of the line */
   int       capacity;   /* the room in chars */
   xBool     soft;       /* T: the line ends with a soft carriage return */
} MemoEditLine;

/* The state of one MemoEdit() */
typedef struct
{
   MemoEditLine *lines;
   int           count;        /* the lines of the text, at least one */
   int           capacity;     /* the room in lines */
   int           top;
   int           left;
   int           rows;         /* the rows of the window */
   int           cols;         /* the columns of the window */
   int           firstRow;     /* the line on the top row of the window, from 1 */
   int           firstCol;     /* the column of the text on the left column of the window, from 0 */
   int           row;          /* the line of the cursor, from 1 */
   int           col;          /* the column of the cursor in the text, from 0 */
   int           lineLength;   /* the columns of a line before it wraps */
   int           tabSize;      /* the columns between two tab stops */
   xBool         editMode;     /* F: the text can only be browsed */
   xBool         wordWrap;
   xBool         saved;        /* T: ended with Ctrl+W */
   xBool         dirty;        /* T: the text has been changed */
   xBool         finished;     /* T: Ctrl+W or Esc ended editing */
   MemoEditBlock userFunction; /* NULL: none */
   void         *cargo;        /* for the user function */
   const char   *eol;          /* the hard carriage return of the result */
   char          standard[ CLRSTR_LEN ];
} MemoEditText;

/* ---------------------------------------------------------------------------------------------
   MemoEdit: the lines
   --------------------------------------------------------------------------------------------- */

// Room in line for length characters
static void memoeditReserve( MemoEditLine *line, int length )
{
   if( length > line->capacity )
   {
      line->capacity = length + 16;
      line->chars = xrealloc( line->chars, ( size_t )line->capacity * sizeof( uint32_t ) );
   }
}

// Add character at the end of line
static void memoeditAppend( MemoEditLine *line, uint32_t character )
{
   memoeditReserve( line, line->length + 1 );
   line->chars[ line->length++ ] = character;
}

// A new empty line at index, from 0; the pointer is valid until the next line is added
static MemoEditLine *memoeditInsertLine( MemoEditText *memo, int index )
{
   MemoEditLine *line;

   if( memo->count == memo->capacity )
   {
      memo->capacity = memo->capacity * 2 + 16;
      memo->lines = xrealloc( memo->lines, ( size_t )memo->capacity * sizeof( MemoEditLine ) );
   }

   memmove( &memo->lines[ index + 1 ], &memo->lines[ index ], ( size_t )( memo->count - index ) * sizeof( MemoEditLine ) );
   ++memo->count;
   line = &memo->lines[ index ];
   memset( line, 0, sizeof( MemoEditLine ) );

   return line;
}

// Remove the line at index, from 0
static void memoeditRemoveLine( MemoEditText *memo, int index )
{
   xfree( memo->lines[ index ].chars );
   --memo->count;
   memmove( &memo->lines[ index ], &memo->lines[ index + 1 ], ( size_t )( memo->count - index ) * sizeof( MemoEditLine ) );
}

// Put count characters into line at index, from 0; the characters from index move right
static void memoeditInsertChars( MemoEditLine *line, int index, const uint32_t *chars, int count )
{
   if( count <= 0 )
      return;

   memoeditReserve( line, line->length + count );
   memmove( line->chars + index + count, line->chars + index, ( size_t )( line->length - index ) * sizeof( uint32_t ) );
   memcpy( line->chars + index, chars, ( size_t )count * sizeof( uint32_t ) );
   line->length += count;
}

// Take count characters out of line at index, from 0
static void memoeditRemoveChars( MemoEditLine *line, int index, int count )
{
   memmove( line->chars + index, line->chars + index + count, ( size_t )( line->length - index - count ) * sizeof( uint32_t ) );
   line->length -= count;
}

// Release the lines of the text
static void memoeditFreeLines( MemoEditText *memo )
{
   for( int i = 0; i < memo->count; ++i )
      xfree( memo->lines[ i ].chars );

   xfree( memo->lines );
   memo->lines = NULL;
   memo->count = 0;
   memo->capacity = 0;
}

// The columns that character takes on the screen at column col of a line: a tab reaches the next
// tab stop, any other character one column
static int memoeditWidth( const MemoEditText *memo, uint32_t character, int col )
{
   return IIF( character == '\t', memo->tabSize - col % memo->tabSize, 1 );
}

// The columns of the first count characters of line on the screen
static int memoeditColumns( const MemoEditText *memo, const MemoEditLine *line, int count )
{
   int col = 0;

   for( int i = 0; i < count; ++i )
      col += memoeditWidth( memo, line->chars[ i ], col );

   return col;
}

// The index, from 0, of the character of line that covers column col; the length of the line
// when col is at or after its end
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

// The column where the character of line that covers column col begins; col itself when it is at
// or after the end of the line
static int memoeditCharStart( const MemoEditText *memo, const MemoEditLine *line, int col )
{
   int index = memoeditIndex( memo, line, col );

   return IIF( index < line->length, memoeditColumns( memo, line, index ), col );
}

// T: the character at index, from 0, of line is a blank (space or tab)
static xBool memoeditBlank( const MemoEditLine *line, int index )
{
   return IIF( line->chars[ index ] == ' ' || line->chars[ index ] == '\t', T, F );
}

// The line of the cursor
static MemoEditLine *memoeditCurrent( const MemoEditText *memo )
{
   return &memo->lines[ memo->row - 1 ];
}

/* ---------------------------------------------------------------------------------------------
   MemoEdit: the text in and out
   --------------------------------------------------------------------------------------------- */

// The characters of text in *stream (to be freed with xfree()): a soft carriage return (U+008D
// or the old byte 0x8D, followed by LF) as MEMOEDIT_SOFTCR, a hard one (CR LF, LF CR, LF or CR)
// as LF, a byte that is not correct UTF-8 as MEMOEDIT_RAW + the byte. With positions not NULL
// *positions (to be freed with xfree()) gets the position, from 1, in characters of text, of each
// of them, and one more past the end of text; a carriage return of two characters counts two.
// The number of characters
static int memoeditDecode( const char *text, uint32_t **stream, int **positions )
{
   size_t    length = strlen( text );
   size_t    offset = 0;
   uint32_t *chars = xgrabArray( length + 1, sizeof( uint32_t ) );
   int      *place = IIF( positions, ( int * )xgrabArray( length + 1, sizeof( int ) ), NULL );
   int       count = 0;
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
         taken = IIF( ( p[ 1 ] == '\r' || p[ 1 ] == '\n' ) && p[ 1 ] != p[ 0 ], 2, 1 );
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
      *positions = place;
   }

   *stream = chars;

   return count;
}

// Break the line at index, from 0, that has no room for the next character: after its last blank
// (space or tab), else at its end; what follows the blank goes to a new line after it, and the
// line ends with a soft carriage return. The new line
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

// Add the count characters of stream at the end of the line at index, from 0, and of new lines
// after it: a hard carriage return (LF) or a soft one (MEMOEDIT_SOFTCR) of the stream starts a new
// line. With wrap a soft carriage return of the stream is dropped and the lines wrap at lineLength
// columns: a word that does not fit goes to the next line, a blank that does not fit stays at the
// end of the line; without wrap the soft carriage returns of the stream stay. The index of the
// last line
static int memoeditFlow( MemoEditText *memo, int index, const uint32_t *stream, int count, xBool wrap )
{
   MemoEditLine *line = &memo->lines[ index ];
   int           col = memoeditColumns( memo, line, line->length );

   for( int i = 0; i < count; ++i )
   {
      uint32_t character = stream[ i ];
      xBool    blank = IIF( character == ' ' || character == '\t', T, F );
      int      width;

      if( character == MEMOEDIT_SOFTCR && wrap )
         continue;

      if( character == MEMOEDIT_SOFTCR || character == '\n' )
      {
         memo->lines[ index ].soft = IIF( character == MEMOEDIT_SOFTCR, T, F );
         line = memoeditInsertLine( memo, ++index );
         col = 0;
         continue;
      }

      width = memoeditWidth( memo, character, col );
      if( wrap && col + width > memo->lineLength )
      {
         if( blank )
         {
            memoeditAppend( line, character );
            line = memoeditWrap( memo, index++ );
            col = 0;
            continue;
         }

         line = memoeditWrap( memo, index++ );
         col = memoeditColumns( memo, line, line->length );
         width = memoeditWidth( memo, character, col );
      }

      memoeditAppend( line, character );
      col += width;
   }

   return index;
}

// Load text into the lines, with word wrap as memoeditFlow() does; there is always at least one
// line
static void memoeditLoad( MemoEditText *memo, const char *text )
{
   uint32_t *stream;
   int       length = memoeditDecode( text, &stream, NULL );

   memoeditInsertLine( memo, 0 );
   memoeditFlow( memo, 0, stream, length, memo->wordWrap );
   xfree( stream );
}

// Write character into text in UTF-8; the number of bytes
static size_t memoeditEncode( char *text, uint32_t character )
{
   if( character >= MEMOEDIT_RAW )
   {
      *text = ( char )( character - MEMOEDIT_RAW );
      return 1;
   }

   return utf8Encode( text, character );
}

// The lines as one text (to be freed with xfree()): a soft carriage return after a line that
// has one, the hard carriage return of the text after the others, none after the last line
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
         const char *end = IIF( line->soft, MEMOEDIT_SOFT, memo->eol );
         size_t      bytes = strlen( end );

         memcpy( p, end, bytes );
         p += bytes;
      }
   }

   *p = '\0';

   return text;
}

/* ---------------------------------------------------------------------------------------------
   MemoEdit: display
   --------------------------------------------------------------------------------------------- */

// Draw the row of the window, from 0, in the standard color: the columns of its line from
// firstCol, tabs as spaces, a byte that is not correct UTF-8 as U+FFFD, spaces after the end of
// the line and below the last line
static void memoeditDrawRow( const MemoEditText *memo, int windowRow )
{
   int   index = memo->firstRow + windowRow;
   int   last = memo->firstCol + memo->cols;
   int   cells = 0;
   char *text = xgrab( ( size_t )memo->cols * 4 + 1 );
   char *p = text;

   if( index <= memo->count )
   {
      const MemoEditLine *line = &memo->lines[ index - 1 ];
      int                 col = 0;

      for( int i = 0; i < line->length && col < last; ++i )
      {
         uint32_t character = line->chars[ i ];
         int      width = memoeditWidth( memo, character, col );

         if( character == '\t' )
            character = ' ';
         else if( character >= MEMOEDIT_RAW )
            character = 0xFFFD;

         for( ; width > 0 && col < last; --width, ++col )
         {
            if( col >= memo->firstCol )
            {
               p += utf8Encode( p, character );
               ++cells;
            }
         }
      }
   }

   for( ; cells < memo->cols; ++cells )
      *p++ = ' ';

   *p = '\0';
   classesWrite( memo->top + windowRow, memo->left, text, memo->standard );
   xfree( text );
}

// Put the cursor on its place in the window
static void memoeditCursor( const MemoEditText *memo )
{
   SetPos( memo->top + memo->row - memo->firstRow, memo->left + memo->col - memo->firstCol );
}

// Draw the whole window and put the cursor on its place
static void memoeditDisplay( const MemoEditText *memo )
{
   DispBegin();
   for( int i = 0; i < memo->rows; ++i )
      memoeditDrawRow( memo, i );

   memoeditCursor( memo );
   DispEnd();
}

// Keep the cursor in the text and the window on the cursor: the line from 1 to the last one,
// the column from 0, with word wrap up to lineLength, inside a tab on its beginning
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

// Show the insert mode: the cursor shape, and with Set( _SET_SCOREBOARD ) "<insert>" on row 0
// when it is on, else spaces in its place (at the start nothing)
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

/* ---------------------------------------------------------------------------------------------
   MemoEdit: keys
   --------------------------------------------------------------------------------------------- */

// T: key is the key kx (KX_...) of the keyboard, not the letter with Ctrl that has the same code
// (Home and Ctrl+A, End and Ctrl+F, Ctrl+Right and Ctrl+B, Ctrl+End and Ctrl+W), as extended
// tells. A code that is not extended (KEYBOARD, a value of the user function) is Home (1) and
// End (6), but Ctrl+B (2) and Ctrl+W (23): ME_WORDRIGHT and ME_BOTTOMRIGHT stand for the others.
// The digit of the keypad in place of the key (7 Home, 1 End, 6 Right) counts as the key
static xBool memoeditIsKey( int key, int extended, int kx )
{
   int digit = IIF( kx == KX_HOME, '7', IIF( kx == KX_END, '1', '6' ) );

   if( !INKEY_ISEXT( extended ) )
      return IIF( key == K_HOME || key == K_END, T, F );

   if( !INKEY_ISKEY( extended ) )
      return F;

   return IIF( INKEY_VALUE( extended ) == kx || ( INKEY_VALUE( extended ) == digit && ( INKEY_FLAGS( extended ) & KF_KEYPAD ) ), T, F );
}

// The end of the line of the cursor, as a column
static int memoeditEnd( const MemoEditText *memo )
{
   const MemoEditLine *line = memoeditCurrent( memo );

   return memoeditColumns( memo, line, line->length );
}

// Right: the next column, over a tab to its end
static void memoeditRight( MemoEditText *memo )
{
   const MemoEditLine *line = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   memo->col = IIF( index < line->length, memoeditColumns( memo, line, index + 1 ), memo->col + 1 );
}

// Left: the column before, over a tab to its beginning; nothing on the first column
static void memoeditLeft( MemoEditText *memo )
{
   if( memo->col > 0 )
      memo->col = memoeditCharStart( memo, memoeditCurrent( memo ), memo->col - 1 );
}

// Ctrl+Right and Ctrl+F: the beginning of the next word of the line, else the end of the line
static void memoeditWordRight( MemoEditText *memo )
{
   const MemoEditLine *line = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   if( index == line->length )
      return;

   while( index < line->length && !memoeditBlank( line, index ) )
      ++index;

   while( index < line->length && memoeditBlank( line, index ) )
      ++index;

   memo->col = memoeditColumns( memo, line, index );
}

// Ctrl+Left and Ctrl+A: the beginning of the word before the cursor in the line, else the
// beginning of the line
static void memoeditWordLeft( MemoEditText *memo )
{
   const MemoEditLine *line = memoeditCurrent( memo );
   int                 index = memoeditIndex( memo, line, memo->col );

   while( index > 0 && memoeditBlank( line, index - 1 ) )
      --index;

   while( index > 0 && !memoeditBlank( line, index - 1 ) )
      --index;

   memo->col = memoeditColumns( memo, line, index );
}

// Down: the next line; in browse mode the text scrolls one line up in the window and the cursor
// stays on its row, until the last line shows on the bottom row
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

// Up: the line before; in browse mode the text scrolls one line down in the window and the cursor
// stays on its row, until the first line shows on the top row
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

// PgDn: the next window of the text, the cursor on the same row of the window; at the end of the
// text the cursor goes down to the last line
static void memoeditPageDown( MemoEditText *memo )
{
   memo->firstRow = MIN( memo->firstRow + memo->rows, MAX( memo->count - memo->rows + 1, memo->firstRow ) );
   memo->row += memo->rows;
}

// PgUp: the window of the text before, the cursor on the same row of the window; at the beginning
// of the text the cursor goes up to the first line
static void memoeditPageUp( MemoEditText *memo )
{
   memo->firstRow -= memo->rows;
   memo->row -= memo->rows;
}

// A click (also a double click) of the left button of the mouse in the window: the cursor goes to
// the clicked place, below the last line on the last line; F outside the window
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

// The keys that move the cursor; Enter and Tab only in browse mode and with the insert mode off;
// a click of the left button in the window, the wheel of the mouse as Up and Down. F for any other
// key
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

/* ---------------------------------------------------------------------------------------------
   MemoEdit: editing
   --------------------------------------------------------------------------------------------- */

/* What has to be drawn again after a key */
#define MEMOEDIT_NONE    0   /* the key was not handled */
#define MEMOEDIT_CURSOR  1   /* only the cursor */
#define MEMOEDIT_LINE    2   /* the line of the cursor */
#define MEMOEDIT_ALL     3   /* the whole window */

// Fill line with spaces up to column col
static void memoeditPad( const MemoEditText *memo, MemoEditLine *line, int col )
{
   for( int end = memoeditColumns( memo, line, line->length ); end < col; ++end )
      memoeditAppend( line, ' ' );
}

// Reform the paragraph from the line of the cursor to its hard carriage return or the end of the
// text at lineLength columns, as memoeditFlow() wraps, also without word wrap; the cursor stays at
// the same character of the text (after the end of its line: at the end of the line), at the end
// of a wrapped line on the beginning of the next one. Nothing when lineLength is less than 1
static int memoeditReform( MemoEditText *memo )
{
   int           first = memo->row - 1;
   int           last = first;
   int           count = 0;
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
   count = 0;
   for( int i = first; i <= last; ++i )
   {
      memcpy( stream + count, memo->lines[ i ].chars, ( size_t )memo->lines[ i ].length * sizeof( uint32_t ) );
      count += memo->lines[ i ].length;
   }

   soft = memo->lines[ last ].soft;
   for( int i = last; i >= first; --i )
      memoeditRemoveLine( memo, i );

   memoeditInsertLine( memo, first )->soft = soft;
   last = memoeditFlow( memo, first, stream, count, T );
   xfree( stream );

   for( int i = first; ; ++i )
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

// Type character at the cursor: in insert mode the rest of the line moves right, in overstrike
// mode it replaces the character under the cursor; after the end of the line the line is filled
// with spaces up to the cursor first. With word wrap a line longer than lineLength columns makes
// the paragraph reform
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

   memo->col = memoeditColumns( memo, line, index + 1 );
   memo->dirty = T;
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      return memoeditReform( memo );

   return MEMOEDIT_LINE;
}

// Enter: in insert mode the line breaks at the cursor, in overstrike mode the cursor goes to the
// next line, and on the last line an empty line is added first
static int memoeditEnter( MemoEditText *memo )
{
   if( Set( _SET_INSERT, NIL ) )
   {
      MemoEditLine *line = memoeditCurrent( memo );
      int           index = memoeditIndex( memo, line, memo->col );
      MemoEditLine *next = memoeditInsertLine( memo, memo->row );

      line = memoeditCurrent( memo );
      memoeditInsertChars( next, 0, line->chars + index, line->length - index );
      next->soft = line->soft;
      line->length = index;
      line->soft = F;
      memo->dirty = T;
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

// Del: the character under the cursor goes; at or after the end of the line the next line joins
// it at the cursor, filled with spaces up to there, and with word wrap a line longer than
// lineLength columns makes the paragraph reform; nothing at the end of the text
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
   line = memoeditCurrent( memo );
   if( memo->wordWrap && memoeditColumns( memo, line, line->length ) > memo->lineLength )
      return memoeditReform( memo );

   return MEMOEDIT_ALL;
}

// Backspace: the cursor goes one column left, over a tab to its beginning, and the character
// there goes; nothing on the first column, after the end of the line only the cursor moves
static int memoeditBackspace( MemoEditText *memo )
{
   MemoEditLine *line = memoeditCurrent( memo );
   int           index;

   if( memo->col == 0 )
      return MEMOEDIT_CURSOR;

   memo->col = memoeditCharStart( memo, line, memo->col - 1 );
   index = memoeditIndex( memo, line, memo->col );
   if( index < line->length )
   {
      memoeditRemoveChars( line, index, 1 );
      memo->dirty = T;
   }

   return MEMOEDIT_LINE;
}

// Ctrl+Y: the line of the cursor goes; the last line only gets empty
static int memoeditDeleteLine( MemoEditText *memo )
{
   if( memo->row == memo->count )
   {
      memoeditCurrent( memo )->length = 0;
      memoeditCurrent( memo )->soft = F;
   }
   else
      memoeditRemoveLine( memo, memo->row - 1 );

   memo->dirty = T;

   return MEMOEDIT_ALL;
}

// Ctrl+T: the blanks from the cursor and the word after them go
static int memoeditDeleteWord( MemoEditText *memo )
{
   MemoEditLine *line = memoeditCurrent( memo );
   int           index = memoeditIndex( memo, line, memo->col );
   int           end = index;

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

// Ins and Ctrl+V: switch the insert mode and show it
static int memoeditInsertToggle( MemoEditText *memo )
{
   Set( _SET_INSERT, IIF( Set( _SET_INSERT, NIL ), F, T ) );
   memoeditInsertShow( memo, F );

   return MEMOEDIT_CURSOR;
}

// The keys that change the text in edit mode: a character, Enter, Tab with the insert mode on
// (a tab character), Del, Backspace, Ctrl+Y, Ctrl+T, Ctrl+B (not Ctrl+Right, which has its code),
// Ins and Ctrl+V. What has to be drawn again, MEMOEDIT_NONE for any other key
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

// Esc: after a change, with Set( _SET_SCOREBOARD ) on, "Abort Edit? (Y/N)" on row 0 asks first,
// and only Y (LastKey() gives Esc then) ends; row 0 comes back as it was. T when editing ends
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

/* ---------------------------------------------------------------------------------------------
   MemoEdit: the keys
   --------------------------------------------------------------------------------------------- */

// The default action of key: Ctrl+W ends with the text, Esc ends without it (in edit mode, when
// ask is T, after the question of memoeditAbort()), the other keys edit or move. What has to be
// drawn again, MEMOEDIT_NONE for a key that MemoEdit() does not know
static int memoeditDefault( MemoEditText *memo, int key, int extended, xBool ask )
{
   int refresh = MEMOEDIT_NONE;

   if( key == K_CTRL_W && !memoeditIsKey( key, extended, KX_END ) )
   {
      memo->saved = T;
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

// T: key goes to the user function before its default action, in edit mode: Ctrl+Y, Ctrl+T,
// Ctrl+B, Ins and Ctrl+V, Ctrl+W and Esc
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

// Call the user function with mode, the line (from 1) and the column (from 0) of the cursor and
// cargo; the cursor shape and place come back afterwards. Its answer
static int memoeditCall( MemoEditText *memo, int mode )
{
   int cursor = SetCursor( NIL );
   int answer = memo->userFunction( mode, memo->row, memo->col, memo->cargo );

   SetCursor( cursor );
   memoeditCursor( memo );

   return answer;
}

// Do what the user function answered to key: ME_DEFAULT the default action of a configurable key
// (Esc without the question), ME_DATA types the character of the key, ME_TOGGLEWRAP switches word
// wrap (on only when lineLength is at least 1), ME_WORDRIGHT and ME_BOTTOMRIGHT move as Ctrl+Right
// and Ctrl+End, 1 to 31 the default action of that key (Esc without the question); ME_IGNORE,
// ME_TOGGLESCROLL and any other value nothing. What has to be drawn again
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

// ME_INIT: the user function is called before the window is drawn, again and again while it
// answers K_INS (switches the insert mode in edit mode), ME_TOGGLEWRAP (switches word wrap) or
// ME_TOGGLESCROLL (nothing); with word wrap switched the text loads again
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

// Read keys until Ctrl+W (saved is set to T) or Esc. A key with a block of SetKey() runs it first;
// the block that takes the key (T) keeps it from MemoEdit(). With a user function it is called in
// ME_IDLE when no key waits, and in ME_UNKEY (ME_UNKEYX after a change) for a configurable key and
// for a key that MemoEdit() does not know; without one such a key does nothing. Of the mouse it
// reads the buttons going down and the wheel, not the moves and the buttons going up. The window
// is drawn again when it scrolls or a change needs it, else only the line of the cursor or nothing
static void memoeditRun( MemoEditText *memo )
{
   while( !memo->finished )
   {
      int   extended;
      int   key;
      int   firstRow = memo->firstRow;
      int   firstCol = memo->firstCol;
      int   refresh;
      xBool configurable;

      if( memo->userFunction && NextKey() == 0 )
         memoeditCall( memo, ME_IDLE );

      extended = Inkey( 0, INKEY_KEYBOARD | INKEY_LDOWN | INKEY_RDOWN | INKEY_MMIDDLE | INKEY_MWHEEL | INKEY_EXT );
      key = IIF( INKEY_ISEXT( extended ), inkeyKeyStd( extended ), extended );
      if( key == K_MBUTTONUP )
         continue;

      if( classesSetKey( key ) )
         continue;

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

/* ---------------------------------------------------------------------------------------------
   MemoEdit
   --------------------------------------------------------------------------------------------- */

// Keep result in the buffer of MemoEdit() in place of the old one, which is freed only now, so
// that text may be the old result; result
static const char *memoeditKeep( char **buffer, char *result )
{
   xfree( *buffer );
   *buffer = result;

   return result;
}

// Edit text (NULL: "") in the window top, left, bottom, right (NIL: 0, 0, MaxRow(), MaxCol(); cut
// to the screen) in the standard color of SetColor(); the window is not saved and gets no border.
// editMode F (NIL: T) only browses the text. userFunction ME_DISPLAY only draws the text and
// ends; another userFunction (NULL: none) gets the mode (ME_INIT, ME_IDLE, ME_UNKEY, ME_UNKEYX),
// the line (from 1) and the column (from 0) of the cursor and cargo, and answers with ME_... or
// a key code from 1 to 31. Lines longer than lineLength columns (NIL: right - left; less than 1: no word wrap) wrap
// at a blank with a soft carriage return; a soft carriage return of text (U+008D or the old byte
// 0x8D, followed by LF) is dropped and the text wraps again. Tabs stay in the text and reach the
// next tab stop of tabSize columns (NIL or less than 1: 4) on the screen. The cursor starts on
// line textBufferRow (from 1; NIL: 1), column textBufferColumn (from 0; NIL: 0), on the row
// windowRow and the column windowColumn of the window (from 0; NIL: 0 and textBufferColumn).
// Ctrl+W ends with the edited text: soft carriage returns as U+008D in UTF-8 and LF, hard ones
// as Eol( text ). Esc ends with a copy of text. The result is kept in a buffer of MemoEdit(),
// valid until the next call
const char *MemoEdit( const char *text, int top, int left, int bottom, int right, int editMode, MemoEditBlock userFunction, int lineLength, int tabSize, int textBufferRow, int textBufferColumn, int windowRow, int windowColumn, void *cargo )
{
   static char *buffer;
   MemoEditText memo;
   char        *result;

   text = IIF( text, text, "" );
   top = IIF( top == NIL, 0, top );
   left = IIF( left == NIL, 0, left );
   bottom = IIF( bottom == NIL || bottom > MaxRow(), MaxRow(), bottom );
   right = IIF( right == NIL || right > MaxCol(), MaxCol(), right );
   if( bottom < top || right < left )
      return memoeditKeep( &buffer, xstrdup( text ) );

   memset( &memo, 0, sizeof( memo ) );
   memo.top = top;
   memo.left = left;
   memo.rows = bottom - top + 1;
   memo.cols = right - left + 1;
   memo.lineLength = IIF( lineLength == NIL, right - left, lineLength );
   memo.wordWrap = IIF( memo.lineLength >= 1, T, F );
   memo.tabSize = IIF( tabSize == NIL || tabSize < 1, 4, tabSize );
   if( memo.wordWrap && memo.tabSize > memo.lineLength )
      memo.tabSize = memo.lineLength;

   memo.editMode = IIF( editMode == NIL || editMode, T, F );
   memo.eol = Eol( text );
   memo.row = IIF( textBufferRow == NIL, 1, textBufferRow );
   memo.col = IIF( textBufferColumn == NIL, 0, textBufferColumn );
   memo.firstRow = memo.row - IIF( windowRow == NIL, 0, windowRow );
   memo.firstCol = memo.col - IIF( windowColumn == NIL, memo.col, windowColumn );
   classesColor( SetColor( NULL ), 1, memo.standard, sizeof( memo.standard ) );

   memoeditLoad( &memo, text );
   memoeditClamp( &memo );

   if( userFunction == ME_DISPLAY )
      memoeditDisplay( &memo );
   else
   {
      int cursor = SetCursor( NIL );

      memo.userFunction = userFunction;
      memo.cargo = cargo;
      if( userFunction )
         memoeditInit( &memo, text );

      memoeditDisplay( &memo );
      if( memo.editMode )
         memoeditInsertShow( &memo, T );

      memoeditRun( &memo );
      SetCursor( cursor );
   }

   result = IIF( memo.saved, memoeditJoin( &memo ), xstrdup( text ) );
   memoeditFreeLines( &memo );

   return memoeditKeep( &buffer, result );
}

/* ---------------------------------------------------------------------------------------------
   MemoEdit: the lines of a text, as MemoEdit() shows them (MemoLine(), MLCount(), MLPos(),
   MLCToPos(), MPosToLC()); the positions count characters of UTF-8 from 1, the columns from 0
   --------------------------------------------------------------------------------------------- */

/* A text cut into lines */
typedef struct
{
   uint32_t *chars;      /* the characters, as memoeditDecode() gives them */
   int      *positions;  /* the position of each character in the text, one more past the end */
   int       count;      /* the characters */
   int       lineLength; /* the columns of a line */
   int       tabSize;
   xBool     wrap;       /* T: word wrap, the soft carriage returns are dropped */
} MemoEditLines;

/* One line of MemoEditLines: the characters from start to end (not past), without the soft
   carriage returns among them, then the next line from next */
typedef struct
{
   int start;
   int end;
   int next;
} MemoEditSpan;

// Cut text into lines of lineLength columns (NIL or less than 1: 79) with tabs of tabSize columns
// (NIL or less than 1: 4, no more than lineLength with word wrap); wrap NIL is T
static void memoeditLinesOpen( MemoEditLines *lines, const char *text, int lineLength, int tabSize, int wrap )
{
   lines->count = memoeditDecode( IIF( text, text, "" ), &lines->chars, &lines->positions );
   lines->lineLength = IIF( lineLength == NIL || lineLength < 1, 79, lineLength );
   lines->tabSize = IIF( tabSize == NIL || tabSize < 1, 4, tabSize );
   lines->wrap = IIF( wrap == NIL || wrap, T, F );
   if( lines->wrap && lines->tabSize > lines->lineLength )
      lines->tabSize = lines->lineLength;
}

// Release the characters of lines
static void memoeditLinesClose( MemoEditLines *lines )
{
   xfree( lines->chars );
   xfree( lines->positions );
}

// The columns of character at column col of a line
static int memoeditLinesWidth( const MemoEditLines *lines, uint32_t character, int col )
{
   return IIF( character == '\t', lines->tabSize - col % lines->tabSize, 1 );
}

// The line that begins at the character first, as memoeditFlow() makes it: it ends at a carriage
// return (a soft one only without word wrap); with word wrap a character that does not fit in
// lineLength columns breaks it after its last blank (else before the character), and a blank
// that does not fit stays at its end. F when first is past the last character
static xBool memoeditLinesSpan( const MemoEditLines *lines, int first, MemoEditSpan *span )
{
   int col = 0;
   int blank = -1;
   int i;

   if( first >= lines->count )
      return F;

   span->start = first;
   for( i = first; i < lines->count; ++i )
   {
      uint32_t character = lines->chars[ i ];
      xBool    isBlank = IIF( character == ' ' || character == '\t', T, F );
      int      width;

      if( character == MEMOEDIT_SOFTCR && lines->wrap )
         continue;

      if( character == MEMOEDIT_SOFTCR || character == '\n' )
      {
         span->end = i;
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

// The line number (from 1) of lines into span; F when the text has fewer lines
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

// Text with each soft carriage return (U+008D or the old byte 0x8D, followed by LF) replaced by
// soft and each hard one (CR LF, LF CR, LF or CR) by hard (NULL: the hard ones stay as they are)
// (to be freed with xfree())
static char *memoeditReplace( const char *text, const char *hard, const char *soft )
{
   size_t length = strlen( text );
   size_t hardLength = IIF( hard, strlen( hard ), 0 );
   size_t softLength = strlen( soft );
   size_t size = length + 1;
   size_t used = 0;
   char  *result = xgrab( size );

   for( size_t offset = 0; offset < length; )
   {
      const unsigned char *p = ( const unsigned char * )text + offset;
      const char          *put = NULL;
      size_t               putLength = 0;
      size_t               taken = 1;

      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
      {
         put = soft;
         putLength = softLength;
         taken = 3;
      }
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
      {
         put = soft;
         putLength = softLength;
         taken = 2;
      }
      else if( p[ 0 ] == '\r' || p[ 0 ] == '\n' )
      {
         taken = IIF( ( p[ 1 ] == '\r' || p[ 1 ] == '\n' ) && p[ 1 ] != p[ 0 ], 2, 1 );
         put = IIF( hard, hard, ( const char * )p );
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

// The line end of the hard carriage returns of text, as Eol() gives it for text without its soft
// carriage returns
static const char *memoeditHardEol( const char *text )
{
   xBool lf = F;
   xBool cr = F;

   for( const unsigned char *p = ( const unsigned char * )text; *p; ++p )
   {
      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
         p += 2;
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
         p += 1;
      else if( p[ 0 ] == '\r' && p[ 1 ] == '\n' )
         return "\r\n";
      else if( *p == '\n' )
         lf = T;
      else if( *p == '\r' )
         cr = T;
   }

   if( lf )
      return "\n";

   if( cr )
      return "\r";

   return Eol( NULL );
}

/* ---------------------------------------------------------------------------------------------
   MemoEdit: the functions of the lines of a text
   --------------------------------------------------------------------------------------------- */

// Text with each soft carriage return made hard: the line end of the hard carriage returns of
// text ("\r\n" when one of them is CR LF, else LF, else CR), the line end of the system when it
// has none. The result is valid until the next call of HardCR()
const char *HardCR( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return memoeditKeep( &buffer, memoeditReplace( text, NULL, memoeditHardEol( text ) ) );
}

// Line lineNumber (from 1) of text as MemoEdit() shows it in lines of lineLength columns (NIL or
// less than 1: 79), with tabs of tabSize columns (NIL or less than 1: 4) as spaces, filled with
// spaces to lineLength columns or cut to them; wrap F (NIL: T) breaks the lines only at the
// carriage returns. "" when the text has fewer lines. The result is valid until the next call of
// MemoLine()
const char *MemoLine( const char *text, int lineLength, int lineNumber, int tabSize, int wrap )
{
   static char  *buffer;
   MemoEditLines lines;
   MemoEditSpan  span;
   char         *result;
   size_t        used = 0;
   int           col = 0;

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

// Text with each hard carriage return (CR LF, LF CR, LF or CR) replaced by hardCR (NULL: ";")
// and each soft one (U+008D or the old byte 0x8D, followed by LF) by softCR (NULL: " "). The
// result is valid until the next call of MemoTran()
const char *MemoTran( const char *text, const char *hardCR, const char *softCR )
{
   static char *buffer;

   return memoeditKeep( &buffer, memoeditReplace( IIF( text, text, "" ), IIF( hardCR, hardCR, ";" ), IIF( softCR, softCR, " " ) ) );
}

// The number of lines of text as MemoEdit() shows it, with the arguments of MemoLine(); 0 for
// an empty text; a carriage return at the end of the text starts no line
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

// The position (from 1, in characters) in text of column col (from 0) of line (from 1), with the
// arguments of MemoLine(); a column past the end of the line gives the position of the end of
// the line; a line after the last one gives the position past the end of the text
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
      int i = span.start;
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

// The position (from 1, in characters) in text of the beginning of line (from 1), with the
// arguments of MemoLine(); a line after the last one gives the position past the end of the text
int MLPos( const char *text, int lineLength, int line, int tabSize, int wrap )
{
   return MLCToPos( text, lineLength, line, 0, tabSize, wrap );
}

// The line (from 1) and the column (from 0) of the character at position (from 1, in
// characters) of text into *line and *col (either may be NULL), with the arguments of
// MemoLine(); a position before the text is its beginning, one past the end is the end of the
// last line; line 1, column 0 for an empty text
void MPosToLC( const char *text, int lineLength, int position, int tabSize, int wrap, int *line, int *col )
{
   MemoEditLines lines;
   MemoEditSpan  span;
   int           first = 0;
   int           number = 0;
   int           at = 0;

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

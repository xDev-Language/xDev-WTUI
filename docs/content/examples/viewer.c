/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: viewer.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * viewer.png
 * $DOCEND$
 */

// A text file viewer: opens the file given on the command line and lets the user browse its
// contents with the keys and the mouse. The starts of the lines are found once; a line is read
// from the file only when it is shown, so a file of any size opens at once. The line ends may be
// CR LF, LF or CR, also mixed in one file.

#include "xdev-wtui.h"
#include "xdev-fileio.h"
#include "xdev-inkey.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define READ_CHUNK   65536
#define DETECT_CHUNK 4096
#define WHEEL_STEP   3
#define VIEW_EVENTS  ( INKEY_KEYBOARD + INKEY_LDOWN + INKEY_MWHEEL + INKEY_GTEVENT )

#define COLOR_PAGE    "N/W"  /* the text of the page */
#define COLOR_CURRENT "N/BG" /* the current line */
#define COLOR_STATUS  "W+/B" /* the status line */

static int         handle     = -1;
static const char *eol        = "";
static int64_t     fileSize   = 0;
static int64_t    *lineStart  = NULL; /* the start of each line, and after the last line its end */
static int         lineStarts = 0;    /* the number of the starts in lineStart */
static int         lineRoom   = 0;    /* the room for the starts in lineStart */

static int topLine = 1;
static int curLine = 1;
static int leftCol = 0;

static const char *viewerOpenErrorText( int error );
static const char *viewerDetectEol( void );
static const char *viewerEolName( void );
static void        viewerIndexLines( void );
static void        viewerAddLine( int64_t start );
static int         viewerLineCount( void );
static const char *viewerReadLine( int line, int maxBytes );
static int         viewerPageHeight( void );
static void        viewerGoToLine( int line );
static void        viewerScrollLines( int lines );
static void        viewerDisplayPage( void );
static void        viewerDisplayStatus( void );
static const char *viewerNumberText( int64_t value );
static void       *viewerResize( void *memory, size_t size );

int main( int argc, char *argv[] )
{
   xBool       running = T;
   int         maxRow  = 0;
   int         maxCol  = 0;
   const char *line;

   SetColor( COLOR_PAGE );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );

   if( argc < 2 )
   {
      QOut( "" );
      QOut( " Usage: viewer <cFileName>" );
      QOut( "" );
      QOut( "        where <cFileName> is the name of the file you want to browse" );
      QOut( "" );
      Inkey( 0, NIL );
      return 0;
   }

   if( ( handle = FOpen( argv[ 1 ], NIL ) ) < 0 )
   {
      if( FError() != 0 )
      {
         char message[ 128 ];

         snprintf( message, sizeof( message ), "Cannot open file, error:\n\n%s", viewerOpenErrorText( FError() ) );
         Alert( message, NULL );
      }

      return 1;
   }

   eol = viewerDetectEol();

   viewerIndexLines();

   GtSetTitle( argv[ 1 ] );

   while( running )
   {
      if( maxRow != MaxRow() || maxCol != MaxCol() )
      {
         maxRow = MaxRow();
         maxCol = MaxCol();
         viewerGoToLine( curLine );
      }

      viewerDisplayPage();

      switch( Inkey( 0, VIEW_EVENTS ) )
      {
      case K_ESC:
      case K_CLOSE:
         running = F;
         break;

      case K_UP:
         viewerGoToLine( curLine - 1 );
         break;

      case K_DOWN:
         viewerGoToLine( curLine + 1 );
         break;

      case K_PGUP:
         viewerScrollLines( -viewerPageHeight() );
         break;

      case K_PGDN:
         viewerScrollLines( viewerPageHeight() );
         break;

      case K_MWFORWARD:
         viewerScrollLines( -WHEEL_STEP );
         break;

      case K_MWBACKWARD:
         viewerScrollLines( WHEEL_STEP );
         break;

      case K_CTRL_HOME:
      case K_CTRL_PGUP:
         viewerGoToLine( 1 );
         break;

      case K_CTRL_END:
      case K_CTRL_PGDN:
         viewerGoToLine( viewerLineCount() );
         break;

      case K_LEFT:
         leftCol = ( int )Max( 0, leftCol - 1 );
         break;

      case K_RIGHT:
         if( viewerLineCount() > 0 && leftCol < Len( viewerReadLine( curLine, NIL ) ) )
            ++leftCol;
         break;

      case K_HOME:
         leftCol = 0;
         break;

      case K_END:
         if( viewerLineCount() > 0 )
         {
            line    = viewerReadLine( curLine, NIL );
            leftCol = ( int )Max( 0, Len( line ) - ( MaxCol() + 1 ) );
         }
         break;

      case K_LBUTTONDOWN:
         if( MRow() < viewerPageHeight() )
            viewerGoToLine( topLine + MRow() );
         break;
      }
   }

   FClose( handle );

   return 0;
}

// The text of an error of FOpen()
static const char *viewerOpenErrorText( int error )
{
   static const struct
   {
      int         number;
      const char *text;
   } errors[] = {
      { 0,  "Successful"                                   },
      { 2,  "File not found"                               },
      { 3,  "Path not found"                               },
      { 4,  "Too many files open"                          },
      { 5,  "Access denied"                                },
      { 6,  "Invalid handle"                               },
      { 8,  "Insufficient memory"                          },
      { 15, "Invalid drive specified"                      },
      { 19, "Attempted to write to a write-protected disk" },
      { 21, "Drive not ready"                              },
      { 23, "Data CRC error"                               },
      { 29, "Write fault"                                  },
      { 30, "Read fault"                                   },
      { 32, "Sharing violation"                            },
      { 33, "Lock Violation"                               }
   };

   static char number[ 16 ];

   for( size_t i = 0; i < sizeof( errors ) / sizeof( errors[ 0 ] ); ++i )
   {
      if( errors[ i ].number == error )
         return errors[ i ].text;
   }

   /* Will display the error number that is not in the array errors */
   snprintf( number, sizeof( number ), "%d", error );

   return number;
}

// The line end of the file: from the first piece of the file that has a line end; the line end of
// the system when the file has none
static const char *viewerDetectEol( void )
{
   char        buffer[ DETECT_CHUNK + 2 ];
   const char *found = Eol( NULL );
   int         count;

   while( ( count = FRead( handle, buffer, DETECT_CHUNK ) ) > 0 )
   {
      if( buffer[ count - 1 ] == '\r' )
         count += FRead( handle, buffer + count, 1 ); /* the LF of a CR LF cut at the end of the piece */

      if( memchr( buffer, '\n', ( size_t )count ) || memchr( buffer, '\r', ( size_t )count ) )
      {
         for( int i = 0; i < count; ++i )
         {
            if( buffer[ i ] == '\0' )
               buffer[ i ] = ' '; /* a zero byte would end the text for Eol() */
         }

         buffer[ count ] = '\0';
         found           = Eol( buffer );
         break;
      }
   }

   FSeek( handle, 0, FS_SET );

   return found;
}

// The name of the line end of the file for the status line
static const char *viewerEolName( void )
{
   if( strcmp( eol, "\r\n" ) == 0 )
      return "CRLF";

   if( strcmp( eol, "\n" ) == 0 )
      return "LF";

   return "CR";
}

// Find the starts of all the lines of the file: after each last character of the line end (LF for
// CR LF and LF, CR for CR); a last line without a line end ends at the end of the file
static void viewerIndexLines( void )
{
   static char buffer[ READ_CHUNK ];
   char        search = eol[ strlen( eol ) - 1 ];
   int64_t     offset = 0;
   int         count;

   fileSize   = FSeek( handle, 0, FS_END );
   lineStarts = 0;
   viewerAddLine( 0 );
   FSeek( handle, 0, FS_SET );

   while( offset < fileSize )
   {
      count = FRead( handle, buffer, READ_CHUNK );
      if( count <= 0 )
         break;

      for( const char *found = memchr( buffer, search, ( size_t )count ); found;
           found             = memchr( found + 1, search, ( size_t )( count - ( found + 1 - buffer ) ) ) )
         viewerAddLine( offset + ( found - buffer ) + 1 );

      offset += count;
   }

   if( lineStart[ lineStarts - 1 ] < fileSize )
      viewerAddLine( fileSize );
}

// Add the start of a line at the end of lineStart
static void viewerAddLine( int64_t start )
{
   if( lineStarts == lineRoom )
   {
      lineRoom  = IIF( lineRoom == 0, 1024, lineRoom * 2 );
      lineStart = viewerResize( lineStart, ( size_t )lineRoom * sizeof( lineStart[ 0 ] ) );
   }

   lineStart[ lineStarts++ ] = start;
}

// The number of the lines of the file
static int viewerLineCount( void )
{
   return lineStarts - 1;
}

// The text of line (from 1) without its line end, which each line may have its own (LF, CR LF or
// CR); with maxBytes not NIL at most its first maxBytes bytes. The result is valid until the next
// call
static const char *viewerReadLine( int line, int maxBytes )
{
   static char *text;
   int64_t      total = lineStart[ line ] - lineStart[ line - 1 ]; /* the bytes with the line end */
   xBool        whole = maxBytes == NIL || total <= ( int64_t )maxBytes + 2;
   int          bytes = ( int )IIF( whole, Min( total, INT_MAX - 1 ), maxBytes );

   text = viewerResize( text, ( size_t )bytes + 1 );
   FSeek( handle, lineStart[ line - 1 ], FS_SET );
   bytes = FRead( handle, text, bytes );

   if( whole )
   {
      if( bytes > 0 && text[ bytes - 1 ] == '\n' )
         --bytes;

      if( bytes > 0 && text[ bytes - 1 ] == '\r' )
         --bytes;

      if( maxBytes != NIL )
         bytes = ( int )Min( bytes, maxBytes );
   }

   text[ bytes ] = '\0';

   return text;
}

// The number of the rows of the page: all but the status line
static int viewerPageHeight( void )
{
   return MaxRow();
}

// Make line the current line, kept between the first and the last line, and move the page so that it shows it
static void viewerGoToLine( int line )
{
   curLine = ( int )Max( 1, Min( line, viewerLineCount() ) );

   if( curLine < topLine )
      topLine = curLine;
   else if( curLine >= topLine + viewerPageHeight() )
      topLine = curLine - viewerPageHeight() + 1;

   topLine = ( int )Max( 1, Min( topLine, viewerLineCount() - viewerPageHeight() + 1 ) );
}

// Move the page and the current line by lines, up when it is less than 0
static void viewerScrollLines( int lines )
{
   topLine += lines;
   viewerGoToLine( curLine + lines );
}

// Show the page from topLine, the current line in its own color, and the status line
static void viewerDisplayPage( void )
{
   int         width = MaxCol() + 1;
   const char *color;
   int         line;

   DispBegin();

   for( int row = 0; row < viewerPageHeight(); ++row )
   {
      line  = topLine + row;
      color = IIF( line == curLine, COLOR_CURRENT, COLOR_PAGE );
      SetPos( row, 0 );
      DispOut( Replicate( " ", width ), color );
      if( line <= viewerLineCount() )
      {
         SetPos( row, 0 );
         DispOut( SubStr( viewerReadLine( line, ( int )Min( ( ( int64_t )leftCol + width ) * 4, INT_MAX - 3 ) ), leftCol + 1, NIL ),
                  color );
      }
   }

   viewerDisplayStatus();

   DispEnd();
}

// Show the status line in the last row, piece after piece from its first column
static void viewerDisplayStatus( void )
{
   SetPos( MaxRow(), 0 );
   DispOut( Replicate( " ", MaxCol() + 1 ), COLOR_STATUS );

   SetPos( MaxRow(), 0 );
   DispOut( " Line(", COLOR_STATUS );
   DispOut( viewerNumberText( IIF( viewerLineCount() > 0, curLine, 0 ) ), COLOR_STATUS );
   DispOut( "/", COLOR_STATUS );
   DispOut( viewerNumberText( viewerLineCount() ), COLOR_STATUS );
   DispOut( ")", COLOR_STATUS );
   DispOut( " Col(", COLOR_STATUS );
   DispOut( viewerNumberText( leftCol + 1 ), COLOR_STATUS );
   DispOut( ")", COLOR_STATUS );
   DispOut( " EOL(", COLOR_STATUS );
   DispOut( viewerEolName(), COLOR_STATUS );
   DispOut( ")", COLOR_STATUS );
   DispOut( " Pointer(", COLOR_STATUS );
   DispOut( viewerNumberText( lineStart[ curLine - 1 ] ), COLOR_STATUS );
   DispOut( ")", COLOR_STATUS );
   DispOut( " Size(", COLOR_STATUS );
   DispOut( viewerNumberText( fileSize ), COLOR_STATUS );
   DispOut( ")", COLOR_STATUS );
}

// A number with spaces between the thousands. The result is valid until the next call
static const char *viewerNumberText( int64_t value )
{
   return LTrim( TransformN( ( double )value, "9 999 999 999" ) );
}

// memory made size bytes large; the program ends when there is no memory
static void *viewerResize( void *memory, size_t size )
{
   void *result = realloc( memory, size );

   if( !result )
   {
      Alert( "Not enough memory", NULL );
      exit( 1 );
   }

   return result;
}

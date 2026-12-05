/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-tbrowse.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The room for one color of the colorSpec */
#define TBROWSE_COLOR 64

/* ---------------------------------------------------------------------------------------------
   TBrowse: texts and colors
   --------------------------------------------------------------------------------------------- */

// The copy of a text of TBrowseInstance; NULL gives the default
static char *tbrowseText( const char *text, const char *standard )
{
   return xstrdup( IIF( text, text, standard ) );
}

// Replace a text of the browse by a copy of text; NULL gives standard; the copy comes first, so
// text may be the old text itself
static void tbrowseSetText( char **field, const char *text, const char *standard )
{
   char *copy = tbrowseText( text, standard );

   xfree( *field );
   *field = copy;
}

// The width of a text in characters
static int tbrowseLength( const char *text )
{
   int length = 0;

   for( const unsigned char *p = ( const unsigned char * )IIF( text, text, "" ); *p; ++p )
      length += ( *p & 0xC0 ) != 0x80;

   return length;
}

// T when the border has 0 or 8 characters
static xBool tbrowseBorderValid( const char *border )
{
   int length = tbrowseLength( border );

   return IIF( length == 0 || length == 8, T, F );
}

// A copy of text cut or filled with spaces to width characters
static char *tbrowseFit( const char *text, int width )
{
   char *fitted;
   char *p;
   int   count = 0;

   text = IIF( text, text, "" );
   width = IIF( width > 0, width, 0 );
   fitted = xgrab( strlen( text ) + ( size_t )width + 1 );
   p = fitted;

   while( *text && count < width )
   {
      *p++ = *text++;
      while( ( ( unsigned char )*text & 0xC0 ) == 0x80 )
         *p++ = *text++;

      ++count;
   }

   while( count++ < width )
      *p++ = ' ';

   *p = 0;

   return fitted;
}

// A copy of the line number line of text, from 1; the lines end with '\n'
static char *tbrowseLine( const char *text, int line )
{
   const char *start = IIF( text, text, "" );
   size_t      length;
   char       *copy;

   for( int i = 1; i < line; ++i )
   {
      start = strchr( start, '\n' );
      if( !start )
         return xstrdup( "" );

      ++start;
   }

   length = strcspn( start, "\n" );
   copy = xgrab( length + 1 );
   memcpy( copy, start, length );
   copy[ length ] = 0;

   return copy;
}

// The number of lines of text, and the width of the widest one into width; a '\n' at the end
// makes no new line
static int tbrowseLineCount( const char *text, int *width )
{
   size_t length = strlen( IIF( text, text, "" ) );
   int    count;

   *width = 0;
   if( length == 0 )
      return 0;

   if( text[ length - 1 ] == '\n' )
      --length;

   count = 1;
   for( size_t i = 0; i < length; ++i )
      count += text[ i ] == '\n';

   for( int i = 1; i <= count; ++i )
   {
      char *line = tbrowseLine( text, i );
      int   size = tbrowseLength( line );

      *width = IIF( size > *width, size, *width );
      xfree( line );
   }

   return count;
}

// A text made of count copies of text
static char *tbrowseRepeat( const char *text, int count )
{
   size_t length = strlen( text );
   char  *repeated;

   count = IIF( count > 0, count, 0 );
   repeated = xgrab( length * ( size_t )count + 1 );
   *repeated = 0;

   for( int i = 0; i < count; ++i )
      memcpy( repeated + length * ( size_t )i, text, length + 1 );

   return repeated;
}

// A copy of the last character of text; " " for an empty text
static char *tbrowseLastChar( const char *text )
{
   const char *p = text + strlen( text );

   if( p == text )
      return xstrdup( " " );

   do
      --p;
   while( p > text && ( ( unsigned char )*p & 0xC0 ) == 0x80 );

   return xstrdup( p );
}

// The color number index, from 1, of the colorSpec of the browse, into color; a missing color
// gives the first one; NULL: no colors at all, the current color
static const char *tbrowseColor( const TBrowse *browse, int index, char *color )
{
   const char *p = browse->colorSpec;
   size_t      length;

   for( int i = 1; i < index && p; ++i )
   {
      p = strchr( p, ',' );
      if( p )
         ++p;
   }

   if( !p || *p == ',' || *p == 0 )
      p = browse->colorSpec;

   length = strcspn( p, "," );
   length = IIF( length < TBROWSE_COLOR - 1, length, TBROWSE_COLOR - 1 );
   memcpy( color, p, length );
   color[ length ] = 0;

   return IIF( *color, color, NULL );
}

// The value of the current row in column as a new text formatted with the picture of the column
// (Transform()), and as an item for the color block when value is not NULL
static char *tbrowseValue( TBColumn *column, ITEM *value )
{
   switch( column->type )
   {
   case 'C':
   {
      const char *string = IIF( column->block.c, column->block.c( column ), NULL );

      string = IIF( string, string, "" );
      if( value )
         ItemPutC( value, string );

      return xstrdup( TransformC( string, column->picture ) );
   }

   case 'D':
   {
      int date = IIF( column->block.d, column->block.d( column ), 0 );

      if( value )
         ItemPutD( value, date );

      return xstrdup( TransformD( date, column->picture ) );
   }

   case 'L':
   {
      xBool logical = column->block.l && column->block.l( column );

      if( value )
         ItemPutL( value, logical );

      return xstrdup( TransformL( logical, column->picture ) );
   }

   default:
   {
      double number = IIF( column->block.n, column->block.n( column ), 0 );

      if( value )
         ItemPutND( value, number );

      return xstrdup( TransformN( number, column->picture ) );
   }
   }
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: internals
   --------------------------------------------------------------------------------------------- */

// The column separator before column, from 1: its own or the one of the browse
static const char *tbrowseColSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->colSep;

   return IIF( sep, sep, browse->colSep );
}

// The heading separator under column, from 1: its own or the one of the browse
static const char *tbrowseHeadSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->headSep;

   return IIF( sep, sep, browse->headSep );
}

// The footing separator over column, from 1: its own or the one of the browse
static const char *tbrowseFootSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->footSep;

   return IIF( sep, sep, browse->footSep );
}

// The width of the column separator before column, from 1
static int tbrowseSepWidth( const TBrowse *browse, int column )
{
   return tbrowseLength( tbrowseColSep( browse, column ) );
}

// The cell at row and column, from 1
static TBrowseCell *tbrowseCell( const TBrowse *browse, int row, int column )
{
   return &browse->cells[ ( row - 1 ) * browse->layout + column - 1 ];
}

// The layout must be computed again: the coordinates, the separators, the colors or the columns
// have changed
static void tbrowseChanged( TBrowse *browse )
{
   browse->configured = F;
   browse->stable = F;
}

// Move the data source rows forward (backward if negative) with the skip block; the rows really
// moved
static int tbrowseSkip( TBrowse *browse, int rows )
{
   if( rows == 0 || !browse->skipBlock )
      return 0;

   return browse->skipBlock( browse, rows );
}

// Move the data source to the row of the cursor
static void tbrowseSync( TBrowse *browse )
{
   browse->bufPos += tbrowseSkip( browse, browse->rowPos - browse->bufPos );
   browse->rowPos = browse->bufPos;
}

// Release the cells
static void tbrowseFreeCells( TBrowse *browse )
{
   if( browse->cells )
   {
      for( int i = 0; i < browse->rows * browse->layout; ++i )
         xfree( browse->cells[ i ].text );
   }

   xfree( browse->cells );
   browse->cells = NULL;
}

// Write text at row and col with the color number colorIndex of the colorSpec, cut at the right
// edge of the browse
static void tbrowsePut( TBrowse *browse, int row, int col, const char *text, int colorIndex )
{
   char  color[ TBROWSE_COLOR ];
   char *fitted;
   int   width;

   if( col > browse->areaRight )
      return;

   width = tbrowseLength( text );
   width = IIF( width < browse->areaRight - col + 1, width, browse->areaRight - col + 1 );
   fitted = tbrowseFit( text, width );
   SetPos( row, col );
   DispOut( fitted, tbrowseColor( browse, colorIndex, color ) );
   xfree( fitted );
}

// Clear rows screen rows from top inside the border, with the first color
static void tbrowseClearRows( TBrowse *browse, int top, int rows )
{
   char *blank = tbrowseFit( "", browse->areaRight - browse->areaLeft + 1 );

   for( int i = 0; i < rows; ++i )
      tbrowsePut( browse, top + i, browse->areaLeft, blank, 1 );

   xfree( blank );
}

// Compute the layout: the area inside the border, the lines of the headings and footings, the
// width of each column and the number of data rows; every row is read and drawn again
static void tbrowseConfigure( TBrowse *browse )
{
   int   border = IIF( tbrowseLength( browse->border ) > 0, 1, 0 );
   int   count = browse->colCount;
   xBool headSep = tbrowseLength( browse->headSep ) > 0;
   xBool footSep = tbrowseLength( browse->footSep ) > 0;

   tbrowseSync( browse );
   browse->areaTop = browse->nTop + border;
   browse->areaLeft = browse->nLeft + border;
   browse->areaBottom = browse->nBottom - border;
   browse->areaRight = browse->nRight - border;
   browse->headRows = 0;
   browse->footRows = 0;
   tbrowseFreeCells( browse );
   browse->layout = count;
   browse->colWidth = xrealloc( browse->colWidth, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->cellWidth = xrealloc( browse->cellWidth, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->cellPos = xrealloc( browse->cellPos, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->colX = xrealloc( browse->colX, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->sepX = xrealloc( browse->sepX, ( size_t )( count + 1 ) * sizeof( int ) );

   for( int i = 1; i <= count; ++i )
   {
      TBColumn *column = browse->columns[ i - 1 ];
      char     *text = tbrowseValue( column, NULL );
      int       cell = tbrowseLength( text );
      int       width = cell;
      int       lineWidth;
      int       lines;

      xfree( text );
      lines = tbrowseLineCount( column->heading, &lineWidth );
      browse->headRows = IIF( lines > browse->headRows, lines, browse->headRows );
      width = IIF( lineWidth > width, lineWidth, width );
      lines = tbrowseLineCount( column->footing, &lineWidth );
      browse->footRows = IIF( lines > browse->footRows, lines, browse->footRows );
      width = IIF( lineWidth > width, lineWidth, width );
      headSep = headSep || tbrowseLength( column->headSep ) > 0;
      footSep = footSep || tbrowseLength( column->footSep ) > 0;

      if( column->width != NIL )
      {
         if( column->width > 0 )
         {
            width = column->width;
            if( column->width < cell || column->type == 'C' )
               cell = column->width;
         }
         else
            cell = 0;
      }

      browse->colWidth[ i - 1 ] = width;
      browse->cellWidth[ i - 1 ] = cell;
      browse->cellPos[ i - 1 ] = 0;
      if( cell > 0 && width > cell )
      {
         if( column->type == 'N' )
            browse->cellPos[ i - 1 ] = width - cell;
         else if( column->type == 'L' )
            browse->cellPos[ i - 1 ] = ( width - cell ) / 2;
      }

      browse->colX[ i - 1 ] = -1;
      browse->sepX[ i - 1 ] = -1;
   }

   browse->headSepRows = IIF( headSep, 1, 0 );
   browse->footSepRows = IIF( footSep, 1, 0 );
   browse->dataTop = browse->areaTop + browse->headRows + browse->headSepRows;
   browse->rowCount = browse->areaBottom - browse->dataTop + 1 - browse->footSepRows - browse->footRows;
   browse->rowCount = IIF( browse->rowCount < 0, 0, browse->rowCount );
   browse->rowPos = IIF( browse->rowPos > browse->rowCount, browse->rowCount, browse->rowPos );
   browse->rowPos = IIF( browse->rowPos < 1, 1, browse->rowPos );
   browse->bufPos = browse->rowPos;
   browse->rows = browse->rowCount;
   browse->cells = xgrabz( ( size_t )( browse->rows * browse->layout + 1 ) * sizeof( TBrowseCell ) );
   browse->rowRead = xrealloc( browse->rowRead, ( size_t )( browse->rows + 1 ) * sizeof( xBool ) );
   browse->rowShown = xrealloc( browse->rowShown, ( size_t )( browse->rows + 1 ) * sizeof( xBool ) );

   for( int i = 0; i < browse->rows; ++i )
      browse->rowRead[ i ] = browse->rowShown[ i ] = F;

   browse->configured = T;
   browse->reread = T;
   browse->framesShown = F;
   browse->litRow = 0;
   browse->stable = F;
}

// The free width of the browse with the frozen columns and the columns from first to last
static int tbrowseFreeWidth( const TBrowse *browse, int freeze, int first, int last )
{
   int   width = browse->areaRight - browse->areaLeft + 1;
   xBool start = T;

   for( int i = 1; i <= last; ++i )
   {
      if( i <= freeze || i >= first )
      {
         width -= browse->colWidth[ i - 1 ] + IIF( start, 0, tbrowseSepWidth( browse, i ) );
         start = F;
      }
   }

   return width;
}

// The last column that fits on the screen after the frozen columns, from first
static int tbrowseLastColumn( const TBrowse *browse, int freeze, int first )
{
   int last = first;

   if( first > browse->colCount )
      return browse->colCount;

   while( last < browse->colCount && tbrowseFreeWidth( browse, freeze, first, last + 1 ) >= 0 )
      ++last;

   return last;
}

// Choose the visible columns around the cursor column and their screen columns; leftVisible and
// rightVisible
static void tbrowseArrange( TBrowse *browse )
{
   int   count = browse->colCount;
   int   freeze = IIF( browse->freeze < 0, 0, IIF( browse->freeze > count, count, browse->freeze ) );
   xBool start = T;
   int   first;
   int   last;
   int   pad;
   int   x;

   if( count == 0 )
   {
      browse->leftVisible = 0;
      browse->rightVisible = 0;
      return;
   }

   browse->colPos = IIF( browse->colPos > count, count, browse->colPos );
   browse->colPos = IIF( browse->colPos < 1, 1, browse->colPos );
   first = IIF( browse->leftVisible < count, browse->leftVisible, count );
   first = IIF( first > freeze + 1, first, freeze + 1 );
   if( !browse->panning && browse->colPos > freeze && browse->colPos < first )
      first = browse->colPos;

   last = tbrowseLastColumn( browse, freeze, first );
   while( browse->panning > 0 && last <= browse->rightVisible && first < count )
   {
      ++first;
      last = tbrowseLastColumn( browse, freeze, first );
   }

   if( browse->panning )
   {
      if( browse->colPos > freeze )
      {
         browse->colPos = IIF( browse->colPos < last, browse->colPos, last );
         browse->colPos = IIF( browse->colPos > first, browse->colPos, first );
      }
   }
   else
   {
      while( browse->colPos > last && first < count )
      {
         ++first;
         last = tbrowseLastColumn( browse, freeze, first );
      }
   }

   browse->panning = 0;
   while( first > freeze + 1 && tbrowseFreeWidth( browse, freeze, first - 1, last ) >= 0 )
      --first;

   pad = tbrowseFreeWidth( browse, freeze, first, last ) / 2;
   pad = IIF( pad < 0, 0, pad );
   x = browse->areaLeft;

   for( int i = 1; i <= count; ++i )
   {
      int colX = -1;
      int sepX = -1;

      if( i <= freeze || ( i >= first && i <= last ) )
      {
         if( !start )
         {
            sepX = x;
            x += tbrowseSepWidth( browse, i );
         }

         if( i == first )
            x += pad;

         colX = x;
         x += browse->colWidth[ i - 1 ];
         start = F;
      }

      if( colX != browse->colX[ i - 1 ] || sepX != browse->sepX[ i - 1 ] )
      {
         browse->colX[ i - 1 ] = colX;
         browse->sepX[ i - 1 ] = sepX;
         browse->framesShown = F;
      }
   }

   browse->leftVisible = IIF( first <= count, first, 0 );
   browse->rightVisible = IIF( first <= count, last, 0 );
}

// Shift the read rows up (shift > 0) or down (shift < 0); the rows that come in must be read
static void tbrowseShiftRows( TBrowse *browse, int shift )
{
   int rows = browse->rows;
   int layout = browse->layout;
   int size = IIF( shift < 0, -shift, shift );

   if( size >= rows )
   {
      for( int i = 0; i < rows; ++i )
         browse->rowRead[ i ] = F;
   }
   else if( shift > 0 )
   {
      for( int i = 0; i < shift * layout; ++i )
         xfree( browse->cells[ i ].text );

      memmove( browse->cells, &browse->cells[ shift * layout ], ( size_t )( ( rows - shift ) * layout ) * sizeof( TBrowseCell ) );
      memset( &browse->cells[ ( rows - shift ) * layout ], 0, ( size_t )( shift * layout ) * sizeof( TBrowseCell ) );
      memmove( browse->rowRead, &browse->rowRead[ shift ], ( size_t )( rows - shift ) * sizeof( xBool ) );
      for( int i = rows - shift; i < rows; ++i )
         browse->rowRead[ i ] = F;
   }
   else
   {
      for( int i = ( rows - size ) * layout; i < rows * layout; ++i )
         xfree( browse->cells[ i ].text );

      memmove( &browse->cells[ size * layout ], browse->cells, ( size_t )( ( rows - size ) * layout ) * sizeof( TBrowseCell ) );
      memset( browse->cells, 0, ( size_t )( size * layout ) * sizeof( TBrowseCell ) );
      memmove( &browse->rowRead[ size ], browse->rowRead, ( size_t )( rows - size ) * sizeof( xBool ) );
      for( int i = 0; i < size; ++i )
         browse->rowRead[ i ] = F;
   }

   for( int i = 0; i < rows; ++i )
      browse->rowShown[ i ] = F;
}

// Carry out the rows to move of TBrowseUp(), TBrowseDown(), TBrowsePageUp() and
// TBrowsePageDown(); hitTop and hitBottom
static void tbrowseMoveRows( TBrowse *browse )
{
   int   move = browse->rowMove + browse->rowPos - browse->bufPos;
   int   newPos = browse->rowPos + browse->rowMove;
   xBool setPos = T;
   int   shift = 0;
   int   moved;

   browse->hitTop = F;
   browse->hitBottom = F;
   if( newPos < 1 )
   {
      if( browse->rowMove < -1 )
         move -= browse->rowPos - 1;
   }
   else if( newPos > browse->dataRows )
   {
      if( browse->rowMove > 1 )
         move += browse->dataRows - browse->rowPos;
   }
   else
      browse->rowPos = newPos;

   browse->rowMove = 0;
   moved = tbrowseSkip( browse, move );
   if( moved > 0 )
   {
      int limit = IIF( browse->bufPos + moved < browse->rowCount, browse->bufPos + moved, browse->rowCount );

      for( int i = browse->dataRows + 1; i <= limit; ++i )
         browse->rowRead[ i - 1 ] = F;

      browse->bufPos += moved;
      if( browse->bufPos > browse->rowCount )
      {
         shift = browse->bufPos - browse->rowCount;
         browse->bufPos = browse->rowCount;
         setPos = F;
      }

      if( browse->bufPos > browse->dataRows )
      {
         browse->dataRows = browse->bufPos;
         if( moved != move )
            setPos = F;
      }
   }
   else if( moved < 0 )
   {
      browse->bufPos += moved;
      if( browse->bufPos < 1 )
      {
         browse->dataRows = IIF( browse->dataRows - browse->bufPos + 1 < browse->rowCount, browse->dataRows - browse->bufPos + 1, browse->rowCount );
         shift = browse->bufPos - 1;
         browse->bufPos = 1;
         setPos = F;
      }
   }
   else if( move > 0 )
   {
      browse->hitBottom = browse->bufPos == browse->rowPos;
      browse->dataRows = browse->bufPos;
      for( int i = browse->dataRows + 1; i <= browse->rowCount; ++i )
         browse->rowRead[ i - 1 ] = F;
   }
   else if( move < 0 )
   {
      browse->hitTop = browse->bufPos == browse->rowPos;
      if( browse->bufPos > 1 )
      {
         shift = browse->bufPos - 1;
         browse->bufPos = 1;
      }
   }

   if( shift != 0 )
      tbrowseShiftRows( browse, shift );

   if( setPos )
      browse->rowPos = browse->bufPos;
}

// Read every row again: the data source goes back to the first row of the screen
static void tbrowseRefill( TBrowse *browse )
{
   tbrowseSync( browse );
   browse->rowPos = 1 - tbrowseSkip( browse, 1 - browse->rowPos );
   browse->bufPos = 1;
   browse->dataRows = browse->rowCount;
   browse->reread = F;

   for( int i = 0; i < browse->rows; ++i )
      browse->rowRead[ i ] = F;
}

// Read the cells of row from the data source, with the blocks and the color blocks of the columns
static void tbrowseReadRow( TBrowse *browse, int row )
{
   xBool data = row <= browse->dataRows;

   if( data && row != browse->bufPos )
   {
      browse->bufPos += tbrowseSkip( browse, row - browse->bufPos );
      if( browse->bufPos != row )
      {
         browse->dataRows = browse->bufPos;
         data = F;
      }
   }

   for( int i = 1; i <= browse->colCount; ++i )
   {
      TBColumn    *column = browse->columns[ i - 1 ];
      TBrowseCell *cell = tbrowseCell( browse, row, i );

      xfree( cell->text );
      cell->standard = column->defColor[ 0 ];
      cell->selected = column->defColor[ 1 ];

      if( data )
      {
         ITEM *value = IIF( column->colorBlock, ItemNew( NULL ), NULL );
         char *text = tbrowseValue( column, value );

         cell->text = tbrowseFit( text, browse->cellWidth[ i - 1 ] );
         xfree( text );

         if( column->colorBlock )
         {
            int colors[ 4 ];

            memcpy( colors, column->defColor, sizeof( colors ) );
            column->colorBlock( column, value, colors );
            cell->standard = colors[ 0 ];
            cell->selected = colors[ 1 ];
         }

         ItemRelease( value );
      }
      else
         cell->text = tbrowseFit( "", browse->cellWidth[ i - 1 ] );
   }

   browse->rowRead[ row - 1 ] = T;
   browse->rowShown[ row - 1 ] = F;
}

// Draw a heading or a footing of column, rows lines from top
static void tbrowseDrawTitle( TBrowse *browse, int column, const char *text, int top, int rows, int colorIndex )
{
   int width;
   int count = tbrowseLineCount( text, &width );

   for( int i = 1; i <= rows; ++i )
   {
      char *line = IIF( i <= count, tbrowseLine( text, i ), xstrdup( "" ) );
      char *fitted = tbrowseFit( line, browse->colWidth[ column - 1 ] );

      tbrowsePut( browse, top + i - 1, browse->colX[ column - 1 ], fitted, colorIndex );
      xfree( fitted );
      xfree( line );
   }
}

// Draw the heading separator (head T) or the footing separator line at row
static void tbrowseDrawSeparator( TBrowse *browse, int row, xBool head )
{
   int   last = 0;
   xBool start = T;

   for( int i = 1; i <= browse->colCount; ++i )
   {
      if( browse->colX[ i - 1 ] >= 0 )
         last = i;
   }

   for( int i = 1; i <= browse->colCount; ++i )
   {
      const char *sep;
      char       *fill;
      char       *text;
      int         end;

      if( browse->colX[ i - 1 ] < 0 )
         continue;

      sep = IIF( head, tbrowseHeadSep( browse, i ), tbrowseFootSep( browse, i ) );
      fill = tbrowseLastChar( sep );
      end = browse->colX[ i - 1 ] + browse->colWidth[ i - 1 ];

      if( start )
      {
         text = tbrowseRepeat( fill, end - browse->areaLeft );
         tbrowsePut( browse, row, browse->areaLeft, text, 1 );
         xfree( text );
      }
      else
      {
         int   gap = browse->colX[ i - 1 ] - browse->sepX[ i - 1 ];
         char *front = tbrowseFit( sep, IIF( tbrowseSepWidth( browse, i ) < gap, tbrowseSepWidth( browse, i ), gap ) );
         char *rest = tbrowseRepeat( fill, gap - tbrowseLength( front ) + browse->colWidth[ i - 1 ] );

         tbrowsePut( browse, row, browse->sepX[ i - 1 ], front, 1 );
         tbrowsePut( browse, row, browse->sepX[ i - 1 ] + tbrowseLength( front ), rest, 1 );
         xfree( front );
         xfree( rest );
      }

      if( i == last )
      {
         text = tbrowseRepeat( fill, browse->areaRight - end + 1 );
         tbrowsePut( browse, row, end, text, 1 );
         xfree( text );
      }

      xfree( fill );
      start = F;
   }
}

// Draw the border, the headings, the footings and their separators
static void tbrowseDrawFrames( TBrowse *browse )
{
   int footTop = browse->areaBottom - browse->footRows + 1;

   if( tbrowseLength( browse->border ) > 0 )
   {
      char color[ TBROWSE_COLOR ];

      DispBox( browse->nTop, browse->nLeft, browse->nBottom, browse->nRight, browse->border, tbrowseColor( browse, 1, color ) );
   }

   tbrowseClearRows( browse, browse->areaTop, browse->headRows + browse->headSepRows );
   tbrowseClearRows( browse, browse->areaBottom - browse->footRows - browse->footSepRows + 1, browse->footRows + browse->footSepRows );

   for( int i = 1; i <= browse->colCount; ++i )
   {
      if( browse->colX[ i - 1 ] >= 0 )
      {
         TBColumn *column = browse->columns[ i - 1 ];

         tbrowseDrawTitle( browse, i, column->heading, browse->areaTop, browse->headRows, column->defColor[ 2 ] );
         tbrowseDrawTitle( browse, i, column->footing, footTop, browse->footRows, column->defColor[ 3 ] );
      }
   }

   if( browse->headSepRows > 0 )
      tbrowseDrawSeparator( browse, browse->areaTop + browse->headRows, T );

   if( browse->footSepRows > 0 )
      tbrowseDrawSeparator( browse, browse->areaBottom - browse->footRows, F );

   browse->framesShown = T;
   for( int i = 0; i < browse->rows; ++i )
      browse->rowShown[ i ] = F;
}

// Draw the cell at row and column, from 1, standard or selected
static void tbrowseDrawCell( TBrowse *browse, int row, int column, xBool selected )
{
   TBrowseCell *cell = tbrowseCell( browse, row, column );
   int          screenRow = browse->dataTop + row - 1;
   int          x = browse->colX[ column - 1 ];

   if( !selected )
   {
      char *blank = tbrowseFit( "", browse->colWidth[ column - 1 ] );

      tbrowsePut( browse, screenRow, x, blank, cell->standard );
      xfree( blank );
   }

   if( cell->text && browse->cellWidth[ column - 1 ] > 0 )
      tbrowsePut( browse, screenRow, x + browse->cellPos[ column - 1 ], cell->text, IIF( selected, cell->selected, cell->standard ) );
}

// Draw the data row row, from 1, with its column separators
static void tbrowseDrawRow( TBrowse *browse, int row )
{
   tbrowseClearRows( browse, browse->dataTop + row - 1, 1 );

   for( int i = 1; i <= browse->colCount; ++i )
   {
      if( browse->sepX[ i - 1 ] >= 0 )
         tbrowsePut( browse, browse->dataTop + row - 1, browse->sepX[ i - 1 ], tbrowseColSep( browse, i ), 1 );

      if( browse->colX[ i - 1 ] >= 0 )
         tbrowseDrawCell( browse, row, i, F );
   }

   browse->rowShown[ row - 1 ] = T;
   if( row == browse->litRow )
      browse->litRow = 0;
}

// T: the cursor is on a cell that was read and is on the screen
static xBool tbrowseOnCell( const TBrowse *browse )
{
   if( !browse->configured || browse->rowPos < 1 || browse->rowPos > browse->rows || browse->colPos < 1 || browse->colPos > browse->layout )
      return F;

   return browse->rowRead[ browse->rowPos - 1 ] && browse->colX[ browse->colPos - 1 ] >= 0;
}

// The place of key in the dictionary of TBrowseSetKey(); -1: not there
static int tbrowseKeyIndex( const TBrowse *browse, int key )
{
   for( int i = 0; i < browse->keyCount; ++i )
   {
      if( browse->keys[ i ].key == key )
         return i;
   }

   return -1;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: the default keys of TBrowseSetKey()
   --------------------------------------------------------------------------------------------- */

static int tbrowseKeyDown( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseDown( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyEnd( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseEnd( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyGoBottom( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseGoBottom( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyGoTop( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseGoTop( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyHome( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseHome( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyLeft( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseLeft( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPageDown( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePageDown( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPageUp( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePageUp( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPanEnd( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePanEnd( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPanHome( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePanHome( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPanLeft( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePanLeft( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyPanRight( TBrowse *browse, int key )
{
   ( void )key;
   TBrowsePanRight( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyRight( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseRight( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyUp( TBrowse *browse, int key )
{
   ( void )key;
   TBrowseUp( browse );

   return TBR_CONTINUE;
}

static int tbrowseKeyExit( TBrowse *browse, int key )
{
   ( void )browse;
   ( void )key;

   return TBR_EXIT;
}

// The left mouse button: the cursor goes to the cell under the mouse; TBR_EXCEPTION outside the
// cells
static int tbrowseKeyMouse( TBrowse *browse, int key )
{
   int count;

   ( void )key;
   if( TBrowseHitTest( browse, MRow(), MCol() ) != HTCELL )
      return TBR_EXCEPTION;

   for( count = browse->mRowPos - browse->rowPos; count < 0; ++count )
      TBrowseUp( browse );

   for( ; count > 0; --count )
      TBrowseDown( browse );

   for( count = browse->mColPos - browse->colPos; count < 0; ++count )
      TBrowseLeft( browse );

   for( ; count > 0; --count )
      TBrowseRight( browse );

   return TBR_CONTINUE;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a TBrowse object, its texts and its columns
void TBrowseFree( TBrowse *browse )
{
   if( !browse )
      return;

   for( int i = 0; i < browse->colCount; ++i )
      TBColumnFree( browse->columns[ i ] );

   tbrowseFreeCells( browse );
   xfree( browse->colWidth );
   xfree( browse->cellWidth );
   xfree( browse->cellPos );
   xfree( browse->colX );
   xfree( browse->sepX );
   xfree( browse->rowRead );
   xfree( browse->rowShown );
   xfree( browse->keys );
   xfree( browse->styles );
   xfree( browse->columns );
   xfree( browse->colorSpec );
   xfree( browse->border );
   xfree( browse->colSep );
   xfree( browse->headSep );
   xfree( browse->footSep );
   xfree( browse->message );
   xfree( browse );
}

// Create a new TBrowse object; NIL coordinates give the whole screen; instance NULL, or its NULL
// texts and blocks and zero numbers, keep the defaults (rowPos and colPos below 1 give 1, a
// border not of 0 or 8 characters gives the default, no border); TBrowseFree() releases it
TBrowse *TBrowseNew( int top, int left, int bottom, int right, const TBrowseInstance *instance )
{
   static const TBrowseInstance standard;
   static const TBrowseKey      keys[] = {
      { K_DOWN,        tbrowseKeyDown },
      { K_END,         tbrowseKeyEnd },
      { K_CTRL_PGDN,   tbrowseKeyGoBottom },
      { K_CTRL_PGUP,   tbrowseKeyGoTop },
      { K_HOME,        tbrowseKeyHome },
      { K_LEFT,        tbrowseKeyLeft },
      { K_PGDN,        tbrowseKeyPageDown },
      { K_PGUP,        tbrowseKeyPageUp },
      { K_CTRL_END,    tbrowseKeyPanEnd },
      { K_CTRL_HOME,   tbrowseKeyPanHome },
      { K_CTRL_LEFT,   tbrowseKeyPanLeft },
      { K_CTRL_RIGHT,  tbrowseKeyPanRight },
      { K_RIGHT,       tbrowseKeyRight },
      { K_UP,          tbrowseKeyUp },
      { K_ESC,         tbrowseKeyExit },
      { K_LBUTTONDOWN, tbrowseKeyMouse }
   };
   TBrowse *browse = xgrabz( sizeof( TBrowse ) );

   if( !instance )
      instance = &standard;

   browse->nTop = IIF( top == NIL, 0, top );
   browse->nLeft = IIF( left == NIL, 0, left );
   browse->nBottom = IIF( bottom == NIL, MaxRow(), bottom );
   browse->nRight = IIF( right == NIL, MaxCol(), right );
   browse->colorSpec = tbrowseText( instance->colorSpec, SetColor( NULL ) );
   browse->border = xstrdup( IIF( instance->border && tbrowseBorderValid( instance->border ), instance->border, "" ) );
   browse->colSep = tbrowseText( instance->colSep, " " );
   browse->headSep = tbrowseText( instance->headSep, "" );
   browse->footSep = tbrowseText( instance->footSep, "" );
   browse->message = tbrowseText( instance->message, "" );
   browse->freeze = instance->freeze;
   browse->rowPos = IIF( instance->rowPos < 1, 1, instance->rowPos );
   browse->colPos = IIF( instance->colPos < 1, 1, instance->colPos );
   browse->goTopBlock = instance->goTopBlock;
   browse->goBottomBlock = instance->goBottomBlock;
   browse->skipBlock = instance->skipBlock;
   browse->cargo = instance->cargo;
   browse->autoLite = T;
   browse->bufPos = 1;
   browse->keyCount = ( int )( sizeof( keys ) / sizeof( keys[ 0 ] ) );
   browse->keys = xgrab( sizeof( keys ) );
   memcpy( browse->keys, keys, sizeof( keys ) );

   return browse;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: columns
   --------------------------------------------------------------------------------------------- */

// Add a column at the end of the browse; the browse owns it from now on and TBrowseFree()
// releases it; F with no browse or no column
xBool TBrowseAddColumn( TBrowse *browse, TBColumn *column )
{
   return TBrowseInsColumn( browse, TBrowseGetColCount( browse ) + 1, column );
}

// Remove the column at position, from 1, and give it back: the caller owns it again and
// releases it with TBColumnFree(); NULL with no browse or a position out of range
TBColumn *TBrowseDelColumn( TBrowse *browse, int position )
{
   TBColumn *column = TBrowseGetColumn( browse, position );

   if( !column )
      return NULL;

   memmove( &browse->columns[ position - 1 ], &browse->columns[ position ], ( size_t )( browse->colCount - position ) * sizeof( TBColumn * ) );
   --browse->colCount;
   tbrowseChanged( browse );

   return column;
}

// The number of columns of the browse; 0 with no browse
int TBrowseGetColCount( const TBrowse *browse )
{
   return IIF( browse, browse->colCount, 0 );
}

// The column at position, from 1; NULL with no browse or a position out of range; the column
// stays owned by the browse
TBColumn *TBrowseGetColumn( const TBrowse *browse, int position )
{
   if( !browse || position < 1 || position > browse->colCount )
      return NULL;

   return browse->columns[ position - 1 ];
}

// Insert a column at position, from 1 to the number of columns + 1; the browse owns it from now
// on and TBrowseFree() releases it; F with no browse, no column or a position out of range, and
// then the caller still owns the column
xBool TBrowseInsColumn( TBrowse *browse, int position, TBColumn *column )
{
   if( !browse || !column || position < 1 || position > browse->colCount + 1 )
      return F;

   if( browse->colCount >= browse->capacity )
   {
      browse->capacity += 8;
      browse->columns = xrealloc( browse->columns, ( size_t )browse->capacity * sizeof( TBColumn * ) );
   }

   memmove( &browse->columns[ position ], &browse->columns[ position - 1 ], ( size_t )( browse->colCount - position + 1 ) * sizeof( TBColumn * ) );
   browse->columns[ position - 1 ] = column;
   ++browse->colCount;
   tbrowseChanged( browse );

   return T;
}

// Replace the column at position, from 1, and give back the old one: the browse owns the new
// column, the caller owns the old one and releases it with TBColumnFree(); NULL with no browse,
// no column or a position out of range, and then the caller still owns the new column
TBColumn *TBrowseSetColumn( TBrowse *browse, int position, TBColumn *column )
{
   TBColumn *old = TBrowseGetColumn( browse, position );

   if( !old || !column )
      return NULL;

   browse->columns[ position - 1 ] = column;
   tbrowseChanged( browse );

   return old;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: instance variables
   --------------------------------------------------------------------------------------------- */

// T: the current cell is highlighted; F with no browse
xBool TBrowseGetAutoLite( const TBrowse *browse )
{
   return IIF( browse, browse->autoLite, F );
}

// The characters drawn around the browse; "": none; NULL with no browse
const char *TBrowseGetBorder( const TBrowse *browse )
{
   return IIF( browse, browse->border, NULL );
}

// The cargo of the browse, the data of its blocks; NULL with no browse
void *TBrowseGetCargo( const TBrowse *browse )
{
   return IIF( browse, browse->cargo, NULL );
}

// The color table of the browse; NULL with no browse
const char *TBrowseGetColorSpec( const TBrowse *browse )
{
   return IIF( browse, browse->colorSpec, NULL );
}

// The column of the cursor, from 1; 0 with no browse
int TBrowseGetColPos( const TBrowse *browse )
{
   return IIF( browse, browse->colPos, 0 );
}

// The column separator of the browse; NULL with no browse
const char *TBrowseGetColSep( const TBrowse *browse )
{
   return IIF( browse, browse->colSep, NULL );
}

// The footing separator of the browse; NULL with no browse
const char *TBrowseGetFootSep( const TBrowse *browse )
{
   return IIF( browse, browse->footSep, NULL );
}

// The number of frozen columns on the left; 0 with no browse
int TBrowseGetFreeze( const TBrowse *browse )
{
   return IIF( browse, browse->freeze, 0 );
}

// The block of TBrowseGoBottom(); NULL: none or no browse
TBrowseGoBlock TBrowseGetGoBottomBlock( const TBrowse *browse )
{
   return IIF( browse, browse->goBottomBlock, NULL );
}

// The block of TBrowseGoTop(); NULL: none or no browse
TBrowseGoBlock TBrowseGetGoTopBlock( const TBrowse *browse )
{
   return IIF( browse, browse->goTopBlock, NULL );
}

// The heading separator of the browse; NULL with no browse
const char *TBrowseGetHeadSep( const TBrowse *browse )
{
   return IIF( browse, browse->headSep, NULL );
}

// T: the end of the data was reached; F with no browse
xBool TBrowseGetHitBottom( const TBrowse *browse )
{
   return IIF( browse, browse->hitBottom, F );
}

// T: the beginning of the data was reached; F with no browse
xBool TBrowseGetHitTop( const TBrowse *browse )
{
   return IIF( browse, browse->hitTop, F );
}

// The leftmost unfrozen column on the screen; 0: every column is frozen, or no browse
int TBrowseGetLeftVisible( const TBrowse *browse )
{
   return IIF( browse, browse->leftVisible, 0 );
}

// The column of the browse under the mouse; 0 with no browse
int TBrowseGetMColPos( const TBrowse *browse )
{
   return IIF( browse, browse->mColPos, 0 );
}

// The text for the status bar; NULL with no browse
const char *TBrowseGetMessage( const TBrowse *browse )
{
   return IIF( browse, browse->message, NULL );
}

// The data row of the browse under the mouse; 0 with no browse
int TBrowseGetMRowPos( const TBrowse *browse )
{
   return IIF( browse, browse->mRowPos, 0 );
}

// The bottom row of the browse; 0 with no browse
int TBrowseGetNBottom( const TBrowse *browse )
{
   return IIF( browse, browse->nBottom, 0 );
}

// The left column of the browse; 0 with no browse
int TBrowseGetNLeft( const TBrowse *browse )
{
   return IIF( browse, browse->nLeft, 0 );
}

// The right column of the browse; 0 with no browse
int TBrowseGetNRight( const TBrowse *browse )
{
   return IIF( browse, browse->nRight, 0 );
}

// The top row of the browse; 0 with no browse
int TBrowseGetNTop( const TBrowse *browse )
{
   return IIF( browse, browse->nTop, 0 );
}

// The rightmost unfrozen column on the screen; 0: every visible column is frozen, or no browse
int TBrowseGetRightVisible( const TBrowse *browse )
{
   return IIF( browse, browse->rightVisible, 0 );
}

// The number of data rows on the screen; 0 with no browse
int TBrowseGetRowCount( const TBrowse *browse )
{
   return IIF( browse, browse->rowCount, 0 );
}

// The data row of the cursor, from 1; 0 with no browse
int TBrowseGetRowPos( const TBrowse *browse )
{
   return IIF( browse, browse->rowPos, 0 );
}

// The block that moves the data source; NULL: none or no browse
TBrowseSkipBlock TBrowseGetSkipBlock( const TBrowse *browse )
{
   return IIF( browse, browse->skipBlock, NULL );
}

// T: the browse is stable, everything is on the screen; F with no browse
xBool TBrowseGetStable( const TBrowse *browse )
{
   return IIF( browse, browse->stable, F );
}

// Set the highlighting of the current cell
xBool TBrowseSetAutoLite( TBrowse *browse, xBool autoLite )
{
   if( !browse )
      return F;

   browse->autoLite = autoLite;
   browse->stable = F;

   return T;
}

// Set the characters drawn around the browse: "" none or 8 characters; NULL: ""; F with another
// length
xBool TBrowseSetBorder( TBrowse *browse, const char *border )
{
   if( !browse || ( border && !tbrowseBorderValid( border ) ) )
      return F;

   tbrowseSetText( &browse->border, border, "" );
   tbrowseChanged( browse );

   return T;
}

// Set the cargo of the browse, the data of its blocks; the library does not own it
xBool TBrowseSetCargo( TBrowse *browse, void *cargo )
{
   if( !browse )
      return F;

   browse->cargo = cargo;

   return T;
}

// Set the color table of the browse; NULL: SetColor()
xBool TBrowseSetColorSpec( TBrowse *browse, const char *colorSpec )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->colorSpec, colorSpec, SetColor( NULL ) );
   tbrowseChanged( browse );

   return T;
}

// Set the column of the cursor, from 1
xBool TBrowseSetColPos( TBrowse *browse, int colPos )
{
   if( !browse )
      return F;

   browse->colPos = colPos;
   browse->stable = F;

   return T;
}

// Set the column separator of the browse; NULL: " "
xBool TBrowseSetColSep( TBrowse *browse, const char *colSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->colSep, colSep, " " );
   tbrowseChanged( browse );

   return T;
}

// Set the footing separator of the browse; NULL: ""
xBool TBrowseSetFootSep( TBrowse *browse, const char *footSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->footSep, footSep, "" );
   tbrowseChanged( browse );

   return T;
}

// Set the number of frozen columns on the left
xBool TBrowseSetFreeze( TBrowse *browse, int freeze )
{
   if( !browse )
      return F;

   browse->freeze = freeze;
   browse->stable = F;

   return T;
}

// Set the block of TBrowseGoBottom(); NULL: none
xBool TBrowseSetGoBottomBlock( TBrowse *browse, TBrowseGoBlock block )
{
   if( !browse )
      return F;

   browse->goBottomBlock = block;

   return T;
}

// Set the block of TBrowseGoTop(); NULL: none
xBool TBrowseSetGoTopBlock( TBrowse *browse, TBrowseGoBlock block )
{
   if( !browse )
      return F;

   browse->goTopBlock = block;

   return T;
}

// Set the heading separator of the browse; NULL: ""
xBool TBrowseSetHeadSep( TBrowse *browse, const char *headSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->headSep, headSep, "" );
   tbrowseChanged( browse );

   return T;
}

// Set the text for the status bar; NULL: ""
xBool TBrowseSetMessage( TBrowse *browse, const char *message )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->message, message, "" );

   return T;
}

// Set the bottom row of the browse
xBool TBrowseSetNBottom( TBrowse *browse, int nBottom )
{
   if( !browse )
      return F;

   browse->nBottom = nBottom;
   tbrowseChanged( browse );

   return T;
}

// Set the left column of the browse
xBool TBrowseSetNLeft( TBrowse *browse, int nLeft )
{
   if( !browse )
      return F;

   browse->nLeft = nLeft;
   tbrowseChanged( browse );

   return T;
}

// Set the right column of the browse
xBool TBrowseSetNRight( TBrowse *browse, int nRight )
{
   if( !browse )
      return F;

   browse->nRight = nRight;
   tbrowseChanged( browse );

   return T;
}

// Set the top row of the browse
xBool TBrowseSetNTop( TBrowse *browse, int nTop )
{
   if( !browse )
      return F;

   browse->nTop = nTop;
   tbrowseChanged( browse );

   return T;
}

// Set the data row of the cursor, from 1
xBool TBrowseSetRowPos( TBrowse *browse, int rowPos )
{
   if( !browse )
      return F;

   browse->rowPos = rowPos;
   browse->stable = F;

   return T;
}

// Set the block that moves the data source; NULL: none
xBool TBrowseSetSkipBlock( TBrowse *browse, TBrowseSkipBlock block )
{
   if( !browse )
      return F;

   browse->skipBlock = block;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: stabilization and drawing
   --------------------------------------------------------------------------------------------- */

// Change the two colors, standard and selected, of the cells from rect[ 0 ], rect[ 1 ] to
// rect[ 2 ], rect[ 3 ] (top row, left column, bottom row, right column, from 1); the cells are
// drawn again by the next stabilization; F with no browse
xBool TBrowseColorRect( TBrowse *browse, const int rect[ 4 ], const int colors[ 2 ] )
{
   if( !browse || !rect || !colors )
      return F;

   if( !browse->configured )
      return T;

   for( int row = IIF( rect[ 0 ] > 1, rect[ 0 ], 1 ); row <= rect[ 2 ] && row <= browse->rows; ++row )
   {
      if( !browse->rowRead[ row - 1 ] )
         continue;

      for( int column = IIF( rect[ 1 ] > 1, rect[ 1 ], 1 ); column <= rect[ 3 ] && column <= browse->layout; ++column )
      {
         tbrowseCell( browse, row, column )->standard = colors[ 0 ];
         tbrowseCell( browse, row, column )->selected = colors[ 1 ];
      }

      browse->rowShown[ row - 1 ] = F;
   }

   browse->stable = F;

   return T;
}

// The width of column, from 1, on the screen; 0 with no browse or a column out of range
int TBrowseColWidth( TBrowse *browse, int column )
{
   if( !browse )
      return 0;

   if( !browse->configured )
      tbrowseConfigure( browse );

   return IIF( column >= 1 && column <= browse->layout, browse->colWidth[ column - 1 ], 0 );
}

// Compute the layout again now; needed after a change of a column that is already in the browse
// (TBColumnSet...); every row is read and drawn again; F with no browse
xBool TBrowseConfigure( TBrowse *browse )
{
   if( !browse )
      return F;

   tbrowseConfigure( browse );

   return T;
}

// Draw the current cell without the highlight; F with no browse or no cell on the screen
xBool TBrowseDeHilite( TBrowse *browse )
{
   if( !browse || !tbrowseOnCell( browse ) )
      return F;

   tbrowseDrawCell( browse, browse->rowPos, browse->colPos, F );
   browse->litRow = 0;

   return T;
}

// Stabilize the browse to the end: everything is on the screen; F with no browse
xBool TBrowseForceStable( TBrowse *browse )
{
   if( !browse )
      return F;

   while( !TBrowseStabilize( browse ) )
      ;

   return T;
}

// Draw the current cell highlighted and put the cursor on it; F with no browse or no cell on the
// screen
xBool TBrowseHilite( TBrowse *browse )
{
   if( !browse || !tbrowseOnCell( browse ) )
      return F;

   tbrowseDrawCell( browse, browse->rowPos, browse->colPos, T );
   SetPos( browse->dataTop + browse->rowPos - 1, browse->colX[ browse->colPos - 1 ] + browse->cellPos[ browse->colPos - 1 ] );
   browse->litRow = browse->rowPos;
   browse->litCol = browse->colPos;

   return T;
}

// Draw everything again by the next stabilization, without reading the data again; F with no
// browse
xBool TBrowseInvalidate( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->framesShown = F;
   browse->stable = F;

   return T;
}

// Read and draw every row again by the next stabilization; F with no browse
xBool TBrowseRefreshAll( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->reread = T;
   browse->stable = F;

   return T;
}

// Read and draw the current row again by the next stabilization; F with no browse
xBool TBrowseRefreshCurrent( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->configured && browse->rowPos >= 1 && browse->rowPos <= browse->rows )
      browse->rowRead[ browse->rowPos - 1 ] = F;

   browse->stable = F;

   return T;
}

// Do one step of the stabilization: compute the layout if needed, carry out the moves, draw the
// frames, then read and draw one row; T when the browse is stable, with the current cell
// highlighted if autoLite is T; F while there is still work, or with no browse
xBool TBrowseStabilize( TBrowse *browse )
{
   if( !browse )
      return F;

   if( !browse->configured )
      tbrowseConfigure( browse );

   DispBegin();
   tbrowseArrange( browse );
   if( browse->litRow > 0 && ( !browse->stable || browse->litRow != browse->rowPos || browse->litCol != browse->colPos ) )
   {
      browse->rowShown[ browse->litRow - 1 ] = F;
      browse->litRow = 0;
   }

   if( browse->jumpTo != 0 )
   {
      browse->hitTop = F;
      browse->hitBottom = F;
      if( browse->jumpTo < 0 && browse->goTopBlock )
         browse->goTopBlock( browse );
      else if( browse->jumpTo > 0 && browse->goBottomBlock )
         browse->goBottomBlock( browse );

      browse->rowPos = IIF( browse->jumpTo < 0, 1, browse->rowCount );
      browse->bufPos = browse->rowPos;
      browse->jumpTo = 0;
      browse->rowMove = 0;
      browse->reread = T;
   }
   else if( browse->rowMove != 0 )
      tbrowseMoveRows( browse );

   if( browse->reread )
      tbrowseRefill( browse );

   if( !browse->framesShown )
      tbrowseDrawFrames( browse );

   for( int row = 1; row <= browse->rowCount; ++row )
   {
      if( !browse->rowRead[ row - 1 ] || !browse->rowShown[ row - 1 ] )
      {
         if( !browse->rowRead[ row - 1 ] )
            tbrowseReadRow( browse, row );

         tbrowseDrawRow( browse, row );
         browse->stable = F;
         DispEnd();

         return F;
      }
   }

   browse->rowPos = IIF( browse->rowPos > browse->dataRows, browse->dataRows, browse->rowPos );
   browse->rowPos = IIF( browse->rowPos < 1, 1, browse->rowPos );
   tbrowseSync( browse );
   if( browse->autoLite && browse->litRow == 0 )
      TBrowseHilite( browse );

   browse->stable = T;
   DispEnd();

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: cursor movement; the next stabilization carries it out
   --------------------------------------------------------------------------------------------- */

// Move the cursor down one row; F with no browse
xBool TBrowseDown( TBrowse *browse )
{
   if( !browse )
      return F;

   ++browse->rowMove;
   browse->stable = F;

   return T;
}

// Move the cursor to the rightmost visible column; F with no browse
xBool TBrowseEnd( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos = browse->rightVisible;
   browse->stable = F;

   return T;
}

// Move the data source to its last row with goBottomBlock; F with no browse
xBool TBrowseGoBottom( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->jumpTo = 1;
   browse->stable = F;

   return T;
}

// Move the data source to its first row with goTopBlock; F with no browse
xBool TBrowseGoTop( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->jumpTo = -1;
   browse->stable = F;

   return T;
}

// Move the cursor to the leftmost visible column; F with no browse
xBool TBrowseHome( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos = browse->leftVisible;
   browse->stable = F;

   return T;
}

// Move the cursor left one column; F with no browse
xBool TBrowseLeft( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->colPos > 1 )
      --browse->colPos;

   browse->stable = F;

   return T;
}

// Move the data source down one screen of rows; F with no browse
xBool TBrowsePageDown( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->rowMove += browse->rowCount;
   browse->stable = F;

   return T;
}

// Move the data source up one screen of rows; F with no browse
xBool TBrowsePageUp( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->rowMove -= browse->rowCount;
   browse->stable = F;

   return T;
}

// Move the cursor to the last column, scrolling the columns; F with no browse
xBool TBrowsePanEnd( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos = browse->colCount;
   browse->leftVisible = browse->colCount;
   browse->stable = F;

   return T;
}

// Move the cursor to the first column, scrolling the columns; F with no browse
xBool TBrowsePanHome( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos = 1;
   browse->leftVisible = 1;
   browse->stable = F;

   return T;
}

// Scroll the unfrozen columns one to the right, so the view moves left; the cursor stays on the
// screen; F with no browse
xBool TBrowsePanLeft( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->leftVisible > browse->freeze + 1 )
   {
      --browse->leftVisible;
      browse->panning = -1;
   }

   browse->stable = F;

   return T;
}

// Scroll the unfrozen columns one to the left, so the view moves right; the cursor stays on the
// screen; F with no browse
xBool TBrowsePanRight( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->rightVisible < browse->colCount )
   {
      ++browse->leftVisible;
      browse->panning = 1;
   }

   browse->stable = F;

   return T;
}

// Move the cursor right one column; F with no browse
xBool TBrowseRight( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->colPos < browse->colCount )
      ++browse->colPos;

   browse->stable = F;

   return T;
}

// Move the cursor up one row; F with no browse
xBool TBrowseUp( TBrowse *browse )
{
   if( !browse )
      return F;

   --browse->rowMove;
   browse->stable = F;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: keys and mouse
   --------------------------------------------------------------------------------------------- */

// Evaluate the block of key in the dictionary of TBrowseSetKey(), or the block of key 0 for the
// keys that are not there; TBR_EXIT, TBR_CONTINUE, or TBR_EXCEPTION when no block takes the key
// or with no browse
int TBrowseApplyKey( TBrowse *browse, int key )
{
   int index;

   if( !browse )
      return TBR_EXCEPTION;

   index = tbrowseKeyIndex( browse, key );
   if( index < 0 )
      index = tbrowseKeyIndex( browse, 0 );

   if( index < 0 )
      return TBR_EXCEPTION;

   return browse->keys[ index ].block( browse, key );
}

// The block of key in the dictionary of TBrowseSetKey(); NULL: none, or no browse
TBrowseKeyBlock TBrowseGetKey( const TBrowse *browse, int key )
{
   int index;

   if( !browse )
      return NULL;

   index = tbrowseKeyIndex( browse, key );

   return IIF( index >= 0, browse->keys[ index ].block, NULL );
}

// Where the screen position row, col is in the browse, HTCELL, HTHEADING...; on a cell it sets
// mRowPos and mColPos; HTNOWHERE outside the browse, before the first stabilization, or with no
// browse
int TBrowseHitTest( TBrowse *browse, int row, int col )
{
   if( !browse || !browse->configured || row < browse->nTop || row > browse->nBottom || col < browse->nLeft || col > browse->nRight )
      return HTNOWHERE;

   if( row < browse->areaTop )
      return IIF( col < browse->areaLeft, HTTOPLEFT, IIF( col > browse->areaRight, HTTOPRIGHT, HTTOP ) );

   if( row > browse->areaBottom )
      return IIF( col < browse->areaLeft, HTBOTTOMLEFT, IIF( col > browse->areaRight, HTBOTTOMRIGHT, HTBOTTOM ) );

   if( col < browse->areaLeft )
      return HTLEFT;

   if( col > browse->areaRight )
      return HTRIGHT;

   if( row < browse->areaTop + browse->headRows )
      return HTHEADING;

   if( row < browse->dataTop )
      return HTHEADSEP;

   if( row >= browse->dataTop + browse->rowCount + browse->footSepRows )
      return HTFOOTING;

   if( row >= browse->dataTop + browse->rowCount )
      return HTFOOTSEP;

   for( int i = 1; i <= browse->layout; ++i )
   {
      if( browse->colX[ i - 1 ] >= 0 && col >= browse->colX[ i - 1 ] && col < browse->colX[ i - 1 ] + browse->colWidth[ i - 1 ] )
      {
         browse->mRowPos = row - browse->dataTop + 1;
         browse->mColPos = i;

         return HTCELL;
      }

      if( browse->sepX[ i - 1 ] >= 0 && col >= browse->sepX[ i - 1 ] && col < browse->sepX[ i - 1 ] + tbrowseSepWidth( browse, i ) )
         return HTCOLSEP;
   }

   return HTNOWHERE;
}

// Set the block of key in the dictionary of TBrowseApplyKey(); key 0 takes the keys that are not
// in the dictionary; a NULL block removes the key; gives the previous block, NULL: none, or no
// browse
TBrowseKeyBlock TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block )
{
   TBrowseKeyBlock old;
   int             index;

   if( !browse )
      return NULL;

   index = tbrowseKeyIndex( browse, key );
   old = IIF( index >= 0, browse->keys[ index ].block, NULL );

   if( !block )
   {
      if( index >= 0 )
      {
         --browse->keyCount;
         memmove( &browse->keys[ index ], &browse->keys[ index + 1 ], ( size_t )( browse->keyCount - index ) * sizeof( TBrowseKey ) );
      }
   }
   else if( index >= 0 )
      browse->keys[ index ].block = block;
   else
   {
      browse->keys = xrealloc( browse->keys, ( size_t )( browse->keyCount + 1 ) * sizeof( TBrowseKey ) );
      browse->keys[ browse->keyCount ].key = key;
      browse->keys[ browse->keyCount++ ].block = block;
   }

   return old;
}

/* ---------------------------------------------------------------------------------------------
   TBrowse: styles
   --------------------------------------------------------------------------------------------- */

// Set a style of the browse, from 1 to 4096, to setting T or F, or only read it with setting NIL;
// gives the setting of the style; a new style is F; F with no browse or a style out of range;
// the styles only describe the browse, the browse does not use them (TBR_APPEND...:
// xdev-wtui-tbrowse.h)
xBool TBrowseSetStyle( TBrowse *browse, int style, int setting )
{
   if( !browse || style < 1 || style > 4096 )
      return F;

   if( style > browse->styleCount && setting == NIL )
      return F;

   if( style > browse->styleCount )
   {
      browse->styles = xrealloc( browse->styles, ( size_t )style * sizeof( xBool ) );

      for( int i = browse->styleCount; i < style; ++i )
         browse->styles[ i ] = F;

      browse->styleCount = style;
   }

   if( setting != NIL )
      browse->styles[ style - 1 ] = IIF( setting, T, F );

   return browse->styles[ style - 1 ];
}

#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-tbrowse.h"

#define TBROWSE_COLOR 64

typedef struct
{
   int             key;
   TBrowseKeyBlock block;
} TBrowseKey;

typedef struct
{
   char *text;
   int   standard;
   int   selected;
   xBool rect;
} TBrowseCell;

struct TBrowse
{
   int              nTop;
   int              nLeft;
   int              nBottom;
   int              nRight;
   char            *colorSpec;
   char            *border;
   char            *colSep;
   char            *headSep;
   char            *footSep;
   char            *message;
   int              freeze;
   void            *cargo;
   xBool            autoLite;
   int              rowPos;
   int              colPos;
   TBColumn       **columns;
   int              colCount;
   int              capacity;
   TBrowseSkipBlock skipBlock;
   TBrowseGoBlock   goTopBlock;
   TBrowseGoBlock   goBottomBlock;
   xBool            stable;
   xBool            hitTop;
   xBool            hitBottom;
   int              rowCount;
   int              leftVisible;
   int              rightVisible;
   TBrowseKey      *keys;
   int              keyCount;
   xBool           *styles;
   int              styleCount;

   xBool        configured;
   xBool        framesShown;
   xBool        reread;
   int          areaTop;
   int          areaLeft;
   int          areaBottom;
   int          areaRight;
   int          headRows;
   int          headSepRows;
   int          footSepRows;
   int          footRows;
   int          dataTop;
   int          layout;
   int         *colWidth;
   int         *cellWidth;
   int         *cellPos;
   int         *colX;
   int         *sepX;
   int          rows;
   TBrowseCell *cells;
   xBool       *rowRead;
   xBool       *rowShown;
   int          dataRows;
   int          bufPos;
   int          rowMove;
   xBool        rowPaging;
   int          jumpTo;
   int          panning;
   int          litRow;
   int          litCol;
};

static char *tbrowseText( const char *text, const char *standard )
{
   return xstrdup( IIF( text, text, standard ) );
}

static void tbrowseSetText( char **field, const char *text, const char *standard )
{
   char *copy = tbrowseText( text, standard );

   xfree( *field );
   *field = copy;
}

static int tbrowseLength( const char *text )
{
   int length = 0;

   for( const unsigned char *p = ( const unsigned char * )IIF( text, text, "" ); *p; ++p )
      length += ( *p & 0xC0 ) != 0x80;

   return length;
}

static xBool tbrowseBorderValid( const char *border )
{
   int length = tbrowseLength( border );

   return IIF( length == 0 || length == 8, T, F );
}

static char *tbrowseFit( const char *text, int width )
{
   char *fitted;
   char *p;
   int   count = 0;

   text   = IIF( text, text, "" );
   width  = IIF( width > 0, width, 0 );
   fitted = xgrab( strlen( text ) + ( size_t )width + 1 );
   p      = fitted;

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
   copy   = xgrab( length + 1 );
   memcpy( copy, start, length );
   copy[ length ] = 0;

   return copy;
}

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

static char *tbrowseRepeat( const char *text, int count )
{
   size_t length = strlen( text );
   char  *repeated;

   count     = IIF( count > 0, count, 0 );
   repeated  = xgrab( length * ( size_t )count + 1 );
   *repeated = 0;

   for( int i = 0; i < count; ++i )
      memcpy( repeated + length * ( size_t )i, text, length + 1 );

   return repeated;
}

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

static const char *tbrowseColSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->colSep;

   return IIF( sep, sep, browse->colSep );
}

static const char *tbrowseHeadSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->headSep;

   return IIF( sep, sep, browse->headSep );
}

static const char *tbrowseFootSep( const TBrowse *browse, int column )
{
   const char *sep = browse->columns[ column - 1 ]->footSep;

   return IIF( sep, sep, browse->footSep );
}

static int tbrowseSepWidth( const TBrowse *browse, int column )
{
   return tbrowseLength( tbrowseColSep( browse, column ) );
}

static TBrowseCell *tbrowseCell( const TBrowse *browse, int row, int column )
{
   return &browse->cells[ ( row - 1 ) * browse->layout + column - 1 ];
}

static void tbrowseChanged( TBrowse *browse )
{
   browse->configured = F;
   browse->stable     = F;
}

static void tbrowseMoved( TBrowse *browse )
{
   browse->hitTop    = F;
   browse->hitBottom = F;
   browse->stable    = F;
}

static int tbrowseSkip( TBrowse *browse, int rows )
{
   int moved;

   if( rows == 0 || !browse->skipBlock )
      return 0;

   moved = browse->skipBlock( browse, rows );
   if( rows > 0 )
      return IIF( moved < 0, 0, IIF( moved > rows, rows, moved ) );

   return IIF( moved > 0, 0, IIF( moved < rows, rows, moved ) );
}

static void tbrowseSync( TBrowse *browse )
{
   browse->bufPos += tbrowseSkip( browse, browse->rowPos - browse->bufPos );
   browse->rowPos = browse->bufPos;
}

static void tbrowseFreeCells( TBrowseCell *cells, int count )
{
   if( cells )
   {
      for( int i = 0; i < count; ++i )
         xfree( cells[ i ].text );
   }

   xfree( cells );
}

static void tbrowsePut( TBrowse *browse, int row, int col, const char *text, int colorIndex )
{
   char  color[ TBROWSE_COLOR ];
   char *fitted;
   int   width;

   if( col > browse->areaRight )
      return;

   width  = tbrowseLength( text );
   width  = IIF( width < browse->areaRight - col + 1, width, browse->areaRight - col + 1 );
   fitted = tbrowseFit( text, width );
   SetPos( row, col );
   DispOut( fitted, tbrowseColor( browse, colorIndex, color ) );
   xfree( fitted );
}

static void tbrowseClearRows( TBrowse *browse, int top, int rows )
{
   char *blank = tbrowseFit( "", browse->areaRight - browse->areaLeft + 1 );

   for( int i = 0; i < rows; ++i )
      tbrowsePut( browse, top + i, browse->areaLeft, blank, 1 );

   xfree( blank );
}

static int tbrowseRowLayout( const TBrowse *browse, int *headRows, int *headSepRows, int *footSepRows, int *footRows )
{
   int   border  = IIF( tbrowseLength( browse->border ) > 0, 1, 0 );
   xBool headSep = tbrowseLength( browse->headSep ) > 0;
   xBool footSep = tbrowseLength( browse->footSep ) > 0;
   int   width;
   int   rows;

   *headRows = 0;
   *footRows = 0;
   for( int i = 1; i <= browse->colCount; ++i )
   {
      const TBColumn *column = browse->columns[ i - 1 ];
      int             lines  = tbrowseLineCount( column->heading, &width );

      *headRows = IIF( lines > *headRows, lines, *headRows );
      lines     = tbrowseLineCount( column->footing, &width );
      *footRows = IIF( lines > *footRows, lines, *footRows );
      headSep   = headSep || tbrowseLength( column->headSep ) > 0;
      footSep   = footSep || tbrowseLength( column->footSep ) > 0;
   }

   *headSepRows = IIF( headSep, 1, 0 );
   *footSepRows = IIF( footSep, 1, 0 );
   rows         = browse->nBottom - browse->nTop + 1 - 2 * border - *headRows - *headSepRows - *footSepRows - *footRows;

   return IIF( rows < 0, 0, rows );
}

static void tbrowseConfigure( TBrowse *browse )
{
   int          border    = IIF( tbrowseLength( browse->border ) > 0, 1, 0 );
   int          count     = browse->colCount;
   TBrowseCell *oldCells  = browse->cells;
   int          oldRows   = browse->rows;
   int          oldLayout = browse->layout;

   if( oldCells )
      tbrowseSync( browse );
   browse->areaTop    = browse->nTop + border;
   browse->areaLeft   = browse->nLeft + border;
   browse->areaBottom = browse->nBottom - border;
   browse->areaRight  = browse->nRight - border;
   browse->rowCount   = tbrowseRowLayout( browse, &browse->headRows, &browse->headSepRows, &browse->footSepRows, &browse->footRows );
   browse->layout     = count;
   browse->colWidth   = xrealloc( browse->colWidth, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->cellWidth  = xrealloc( browse->cellWidth, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->cellPos    = xrealloc( browse->cellPos, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->colX       = xrealloc( browse->colX, ( size_t )( count + 1 ) * sizeof( int ) );
   browse->sepX       = xrealloc( browse->sepX, ( size_t )( count + 1 ) * sizeof( int ) );

   for( int i = 1; i <= count; ++i )
   {
      TBColumn *column = browse->columns[ i - 1 ];
      char     *text   = tbrowseValue( column, NULL );
      int       cell   = tbrowseLength( text );
      int       width  = cell;
      int       lineWidth;

      xfree( text );
      tbrowseLineCount( column->heading, &lineWidth );
      width = IIF( lineWidth > width, lineWidth, width );
      tbrowseLineCount( column->footing, &lineWidth );
      width = IIF( lineWidth > width, lineWidth, width );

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

      browse->colWidth[ i - 1 ]  = width;
      browse->cellWidth[ i - 1 ] = cell;
      browse->cellPos[ i - 1 ]   = 0;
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

   browse->dataTop  = browse->areaTop + browse->headRows + browse->headSepRows;
   browse->rowPos   = IIF( browse->rowPos > browse->rowCount, browse->rowCount, browse->rowPos );
   browse->rowPos   = IIF( browse->rowPos < 1, 1, browse->rowPos );
   browse->bufPos   = browse->rowPos;
   browse->rows     = browse->rowCount;
   browse->cells    = xgrabz( ( size_t )( browse->rows * browse->layout + 1 ) * sizeof( TBrowseCell ) );
   browse->rowRead  = xrealloc( browse->rowRead, ( size_t )( browse->rows + 1 ) * sizeof( xBool ) );
   browse->rowShown = xrealloc( browse->rowShown, ( size_t )( browse->rows + 1 ) * sizeof( xBool ) );

   if( oldCells && oldRows == browse->rows && oldLayout == browse->layout )
   {
      for( int i = 0; i < browse->rows * browse->layout; ++i )
      {
         if( oldCells[ i ].rect )
         {
            browse->cells[ i ].standard = oldCells[ i ].standard;
            browse->cells[ i ].selected = oldCells[ i ].selected;
            browse->cells[ i ].rect     = T;
         }
      }
   }

   tbrowseFreeCells( oldCells, oldRows * oldLayout );
   for( int i = 0; i < browse->rows; ++i )
      browse->rowRead[ i ] = browse->rowShown[ i ] = F;

   browse->configured  = T;
   browse->reread      = T;
   browse->framesShown = F;
   browse->litRow      = 0;
   browse->stable      = F;
}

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

static int tbrowseLastColumn( const TBrowse *browse, int freeze, int first )
{
   int last = first;

   if( first > browse->colCount )
      return browse->colCount;

   while( last < browse->colCount && tbrowseFreeWidth( browse, freeze, first, last + 1 ) >= 0 )
      ++last;

   return last;
}

static void tbrowseArrange( TBrowse *browse )
{
   int   count  = browse->colCount;
   int   freeze = IIF( browse->freeze < 0, 0, IIF( browse->freeze > count, count, browse->freeze ) );
   xBool start  = T;
   int   first;
   int   last;
   int   pad;
   int   x;

   if( count == 0 )
   {
      browse->leftVisible  = 0;
      browse->rightVisible = 0;
      return;
   }

   browse->colPos = IIF( browse->colPos > count, count, browse->colPos );
   browse->colPos = IIF( browse->colPos < 1, 1, browse->colPos );
   first          = IIF( browse->leftVisible < count, browse->leftVisible, count );
   first          = IIF( first > freeze + 1, first, freeze + 1 );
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
   x   = browse->areaLeft;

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
         browse->framesShown   = F;
      }
   }

   browse->leftVisible  = IIF( first <= count, first, 0 );
   browse->rightVisible = IIF( first <= count, last, 0 );
}

static void tbrowseShiftRows( TBrowse *browse, int shift )
{
   int rows   = browse->rows;
   int layout = browse->layout;
   int size   = IIF( shift < 0, -shift, shift );

   if( size >= rows )
   {
      for( int i = 0; i < rows; ++i )
         browse->rowRead[ i ] = F;

      for( int i = 0; i < rows * layout; ++i )
         browse->cells[ i ].rect = F;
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

static void tbrowseMoveRows( TBrowse *browse )
{
   int   move   = browse->rowMove + browse->rowPos - browse->bufPos;
   int   newPos = browse->rowPos + browse->rowMove;
   int   last   = IIF( browse->rowCount < 1, 1, browse->rowCount );
   xBool paging = browse->rowPaging;
   xBool setPos = T;
   int   shift  = 0;
   int   moved;

   browse->hitTop    = F;
   browse->hitBottom = F;
   if( newPos < 1 )
   {
      if( paging )
         move -= browse->rowPos - 1;
   }
   else if( newPos > browse->dataRows )
   {
      if( paging )
         move += browse->dataRows - browse->rowPos;
   }
   else
      browse->rowPos = newPos;

   browse->rowMove   = 0;
   browse->rowPaging = F;
   moved             = tbrowseSkip( browse, move );
   if( moved > 0 )
   {
      int limit = IIF( browse->bufPos + moved < browse->rowCount, browse->bufPos + moved, browse->rowCount );

      for( int i = browse->dataRows + 1; i <= limit; ++i )
         browse->rowRead[ i - 1 ] = F;

      browse->bufPos += moved;
      if( browse->bufPos > last )
      {
         shift          = browse->bufPos - last;
         browse->bufPos = last;
         setPos         = F;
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
         browse->dataRows =
            IIF( browse->dataRows - browse->bufPos + 1 < browse->rowCount, browse->dataRows - browse->bufPos + 1, browse->rowCount );
         shift          = browse->bufPos - 1;
         browse->bufPos = 1;
         setPos         = F;
      }
   }
   else if( move > 0 )
   {
      browse->hitBottom = browse->bufPos == browse->rowPos;
      browse->dataRows  = browse->bufPos;
      for( int i = browse->dataRows + 1; i <= browse->rowCount; ++i )
         browse->rowRead[ i - 1 ] = F;
   }
   else if( move < 0 )
   {
      browse->hitTop = browse->bufPos == browse->rowPos;
      if( browse->bufPos > 1 )
      {
         shift          = browse->bufPos - 1;
         browse->bufPos = 1;
      }
   }

   if( !paging && moved != 0 && moved != move )
   {
      browse->hitTop    = move < 0;
      browse->hitBottom = move > 0;
   }

   if( shift != 0 )
      tbrowseShiftRows( browse, shift );

   if( setPos || !paging )
      browse->rowPos = browse->bufPos;
}

static void tbrowseRefill( TBrowse *browse )
{
   if( browse->skipBlock )
      browse->skipBlock( browse, 0 );

   tbrowseSync( browse );
   browse->rowPos   = 1 - tbrowseSkip( browse, 1 - browse->rowPos );
   browse->bufPos   = 1;
   browse->dataRows = browse->rowCount;
   browse->reread   = F;

   for( int i = 0; i < browse->rows; ++i )
      browse->rowRead[ i ] = F;
}

static void tbrowseReadRow( TBrowse *browse, int row )
{
   xBool data = row <= browse->dataRows;

   if( data && row != browse->bufPos )
   {
      browse->bufPos += tbrowseSkip( browse, row - browse->bufPos );
      if( browse->bufPos != row )
      {
         browse->dataRows = browse->bufPos;
         data             = F;
      }
   }

   for( int i = 1; i <= browse->colCount; ++i )
   {
      TBColumn    *column = browse->columns[ i - 1 ];
      TBrowseCell *cell   = tbrowseCell( browse, row, i );

      xfree( cell->text );
      if( !cell->rect )
      {
         cell->standard = column->defColor[ 0 ];
         cell->selected = column->defColor[ 1 ];
      }

      if( data )
      {
         ITEM *value = IIF( column->colorBlock, ItemNew( NULL ), NULL );
         char *text  = tbrowseValue( column, value );

         cell->text = tbrowseFit( text, browse->cellWidth[ i - 1 ] );
         xfree( text );

         if( column->colorBlock )
         {
            int colors[ 4 ];

            memcpy( colors, column->defColor, sizeof( colors ) );
            column->colorBlock( column, value, colors );
            if( !cell->rect )
            {
               cell->standard = colors[ 0 ];
               cell->selected = colors[ 1 ];
            }
         }

         ItemRelease( value );
      }
      else
         cell->text = tbrowseFit( "", browse->cellWidth[ i - 1 ] );
   }

   browse->rowRead[ row - 1 ]  = T;
   browse->rowShown[ row - 1 ] = F;
}

static void tbrowseDrawTitle( TBrowse *browse, int column, const char *text, int top, int rows, int colorIndex )
{
   int width;
   int count = tbrowseLineCount( text, &width );

   for( int i = 1; i <= rows; ++i )
   {
      char *line   = IIF( i <= count, tbrowseLine( text, i ), xstrdup( "" ) );
      char *fitted = tbrowseFit( line, browse->colWidth[ column - 1 ] );

      tbrowsePut( browse, top + i - 1, browse->colX[ column - 1 ], fitted, colorIndex );
      xfree( fitted );
      xfree( line );
   }
}

static void tbrowseDrawSeparator( TBrowse *browse, int row, xBool head )
{
   int   last  = 0;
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

      sep  = IIF( head, tbrowseHeadSep( browse, i ), tbrowseFootSep( browse, i ) );
      fill = tbrowseLastChar( sep );
      end  = browse->colX[ i - 1 ] + browse->colWidth[ i - 1 ];

      if( start )
      {
         text = tbrowseRepeat( fill, end - browse->areaLeft );
         tbrowsePut( browse, row, browse->areaLeft, text, 1 );
         xfree( text );
      }
      else
      {
         int   gap   = browse->colX[ i - 1 ] - browse->sepX[ i - 1 ];
         char *front = tbrowseFit( sep, IIF( tbrowseSepWidth( browse, i ) < gap, tbrowseSepWidth( browse, i ), gap ) );
         char *rest  = tbrowseRepeat( fill, gap - tbrowseLength( front ) + browse->colWidth[ i - 1 ] );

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

static void tbrowseDrawCell( TBrowse *browse, int row, int column, xBool selected )
{
   TBrowseCell *cell      = tbrowseCell( browse, row, column );
   int          screenRow = browse->dataTop + row - 1;
   int          x         = browse->colX[ column - 1 ];

   if( !selected )
   {
      char *blank = tbrowseFit( "", browse->colWidth[ column - 1 ] );

      tbrowsePut( browse, screenRow, x, blank, cell->standard );
      xfree( blank );
   }

   if( cell->text && browse->cellWidth[ column - 1 ] > 0 )
      tbrowsePut( browse, screenRow, x + browse->cellPos[ column - 1 ], cell->text, IIF( selected, cell->selected, cell->standard ) );
}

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

static xBool tbrowseOnCell( const TBrowse *browse )
{
   if( !browse->configured || browse->rowPos < 1 || browse->rowPos > browse->rows || browse->colPos < 1 || browse->colPos > browse->layout )
      return F;

   return browse->rowRead[ browse->rowPos - 1 ] && browse->colX[ browse->colPos - 1 ] >= 0;
}

static int tbrowseKeyIndex( const TBrowse *browse, int key )
{
   for( int i = 0; i < browse->keyCount; ++i )
   {
      if( browse->keys[ i ].key == key )
         return i;
   }

   return -1;
}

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

static int tbrowseKeyMouse( TBrowse *browse, int key )
{
   int count;

   ( void )key;
   if( TBrowseHitTest( browse, MRow(), MCol() ) != HTCELL )
      return TBR_EXCEPTION;

   for( count = TBrowseGetMRowPos( browse ) - browse->rowPos; count < 0; ++count )
      TBrowseUp( browse );

   for( ; count > 0; --count )
      TBrowseDown( browse );

   for( count = TBrowseGetMColPos( browse ) - browse->colPos; count < 0; ++count )
      TBrowseLeft( browse );

   for( ; count > 0; --count )
      TBrowseRight( browse );

   return TBR_CONTINUE;
}

void TBrowseFree( TBrowse *browse )
{
   if( !browse )
      return;

   for( int i = 0; i < browse->colCount; ++i )
      TBColumnFree( browse->columns[ i ] );

   tbrowseFreeCells( browse->cells, browse->rows * browse->layout );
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

TBrowse *TBrowseNew( int top, int left, int bottom, int right, const TBrowseInstance *instance )
{
   static const TBrowseInstance standard;
   static const TBrowseKey      keys[] = {
      { K_DOWN,        tbrowseKeyDown     },
      { K_END,         tbrowseKeyEnd      },
      { K_CTRL_PGDN,   tbrowseKeyGoBottom },
      { K_CTRL_PGUP,   tbrowseKeyGoTop    },
      { K_HOME,        tbrowseKeyHome     },
      { K_LEFT,        tbrowseKeyLeft     },
      { K_PGDN,        tbrowseKeyPageDown },
      { K_PGUP,        tbrowseKeyPageUp   },
      { K_CTRL_END,    tbrowseKeyPanEnd   },
      { K_CTRL_HOME,   tbrowseKeyPanHome  },
      { K_CTRL_LEFT,   tbrowseKeyPanLeft  },
      { K_CTRL_RIGHT,  tbrowseKeyPanRight },
      { K_RIGHT,       tbrowseKeyRight    },
      { K_UP,          tbrowseKeyUp       },
      { K_ESC,         tbrowseKeyExit     },
      { K_LBUTTONDOWN, tbrowseKeyMouse    }
   };
   TBrowse *browse = xgrabz( sizeof( TBrowse ) );

   if( !instance )
      instance = &standard;

   browse->nTop          = IIF( top == NIL, 0, top );
   browse->nLeft         = IIF( left == NIL, 0, left );
   browse->nBottom       = IIF( bottom == NIL, MaxRow(), bottom );
   browse->nRight        = IIF( right == NIL, MaxCol(), right );
   browse->colorSpec     = tbrowseText( instance->colorSpec, SetColor( NULL ) );
   browse->border        = xstrdup( IIF( instance->border && tbrowseBorderValid( instance->border ), instance->border, "" ) );
   browse->colSep        = tbrowseText( instance->colSep, " " );
   browse->headSep       = tbrowseText( instance->headSep, "" );
   browse->footSep       = tbrowseText( instance->footSep, "" );
   browse->message       = tbrowseText( instance->message, "" );
   browse->freeze        = instance->freeze;
   browse->rowPos        = IIF( instance->rowPos < 1, 1, instance->rowPos );
   browse->colPos        = IIF( instance->colPos < 1, 1, instance->colPos );
   browse->goTopBlock    = instance->goTopBlock;
   browse->goBottomBlock = instance->goBottomBlock;
   browse->skipBlock     = instance->skipBlock;
   browse->cargo         = instance->cargo;
   browse->autoLite      = T;
   browse->bufPos        = 1;
   browse->keyCount      = ( int )( sizeof( keys ) / sizeof( keys[ 0 ] ) );
   browse->keys          = xgrab( sizeof( keys ) );
   memcpy( browse->keys, keys, sizeof( keys ) );

   return browse;
}

xBool TBrowseAddColumn( TBrowse *browse, TBColumn *column )
{
   return TBrowseInsColumn( browse, TBrowseGetColCount( browse ) + 1, column ) != NULL;
}

TBColumn *TBrowseDelColumn( TBrowse *browse, int position )
{
   TBColumn *column = TBrowseGetColumn( browse, position );

   if( !column )
      return NULL;

   memmove( &browse->columns[ position - 1 ], &browse->columns[ position ],
            ( size_t )( browse->colCount - position ) * sizeof( TBColumn * ) );
   --browse->colCount;
   tbrowseChanged( browse );

   return column;
}

int TBrowseGetColCount( const TBrowse *browse )
{
   return IIF( browse, browse->colCount, 0 );
}

TBColumn *TBrowseGetColumn( const TBrowse *browse, int position )
{
   if( !browse || position < 1 || position > browse->colCount )
      return NULL;

   return browse->columns[ position - 1 ];
}

TBColumn *TBrowseInsColumn( TBrowse *browse, int position, TBColumn *column )
{
   if( !browse || !column || position < 1 || position > browse->colCount + 1 )
      return NULL;

   if( browse->colCount >= browse->capacity )
   {
      browse->capacity += 8;
      browse->columns = xrealloc( browse->columns, ( size_t )browse->capacity * sizeof( TBColumn * ) );
   }

   memmove( &browse->columns[ position ], &browse->columns[ position - 1 ],
            ( size_t )( browse->colCount - position + 1 ) * sizeof( TBColumn * ) );
   browse->columns[ position - 1 ] = column;
   ++browse->colCount;
   tbrowseChanged( browse );

   return column;
}

TBColumn *TBrowseSetColumn( TBrowse *browse, int position, TBColumn *column )
{
   TBColumn *old = TBrowseGetColumn( browse, position );

   if( !old || !column )
      return NULL;

   browse->columns[ position - 1 ] = column;
   tbrowseChanged( browse );

   return old;
}

xBool TBrowseGetAutoLite( const TBrowse *browse )
{
   return IIF( browse, browse->autoLite, F );
}

const char *TBrowseGetBorder( const TBrowse *browse )
{
   return IIF( browse, browse->border, NULL );
}

void *TBrowseGetCargo( const TBrowse *browse )
{
   return IIF( browse, browse->cargo, NULL );
}

const char *TBrowseGetColorSpec( const TBrowse *browse )
{
   return IIF( browse, browse->colorSpec, NULL );
}

int TBrowseGetColPos( const TBrowse *browse )
{
   return IIF( browse, browse->colPos, 0 );
}

const char *TBrowseGetColSep( const TBrowse *browse )
{
   return IIF( browse, browse->colSep, NULL );
}

const char *TBrowseGetFootSep( const TBrowse *browse )
{
   return IIF( browse, browse->footSep, NULL );
}

int TBrowseGetFreeze( const TBrowse *browse )
{
   return IIF( browse, browse->freeze, 0 );
}

TBrowseGoBlock TBrowseGetGoBottomBlock( const TBrowse *browse )
{
   return IIF( browse, browse->goBottomBlock, NULL );
}

TBrowseGoBlock TBrowseGetGoTopBlock( const TBrowse *browse )
{
   return IIF( browse, browse->goTopBlock, NULL );
}

const char *TBrowseGetHeadSep( const TBrowse *browse )
{
   return IIF( browse, browse->headSep, NULL );
}

xBool TBrowseGetHitBottom( const TBrowse *browse )
{
   return IIF( browse, browse->hitBottom, F );
}

xBool TBrowseGetHitTop( const TBrowse *browse )
{
   return IIF( browse, browse->hitTop, F );
}

int TBrowseGetLeftVisible( const TBrowse *browse )
{
   return IIF( browse, browse->leftVisible, 0 );
}

int TBrowseGetMColPos( const TBrowse *browse )
{
   int row = MRow();
   int col = MCol();

   if( !browse || !browse->configured || row < browse->areaTop || row > browse->areaBottom )
      return 0;

   for( int i = 1; i <= browse->layout; ++i )
   {
      if( browse->colX[ i - 1 ] >= 0 && col >= browse->colX[ i - 1 ] && col < browse->colX[ i - 1 ] + browse->colWidth[ i - 1 ] &&
          col <= browse->areaRight )
         return i;
   }

   return 0;
}

const char *TBrowseGetMessage( const TBrowse *browse )
{
   return IIF( browse, browse->message, NULL );
}

int TBrowseGetMRowPos( const TBrowse *browse )
{
   int row = MRow();
   int col = MCol();

   if( !browse || !browse->configured || col < browse->areaLeft || col > browse->areaRight || row < browse->dataTop ||
       row >= browse->dataTop + browse->rowCount )
      return 0;

   return row - browse->dataTop + 1;
}

int TBrowseGetNBottom( const TBrowse *browse )
{
   return IIF( browse, browse->nBottom, 0 );
}

int TBrowseGetNLeft( const TBrowse *browse )
{
   return IIF( browse, browse->nLeft, 0 );
}

int TBrowseGetNRight( const TBrowse *browse )
{
   return IIF( browse, browse->nRight, 0 );
}

int TBrowseGetNTop( const TBrowse *browse )
{
   return IIF( browse, browse->nTop, 0 );
}

int TBrowseGetRightVisible( const TBrowse *browse )
{
   return IIF( browse, browse->rightVisible, 0 );
}

int TBrowseGetRowCount( const TBrowse *browse )
{
   int headRows;
   int headSepRows;
   int footSepRows;
   int footRows;

   if( !browse )
      return 0;

   return IIF( browse->configured, browse->rowCount, tbrowseRowLayout( browse, &headRows, &headSepRows, &footSepRows, &footRows ) );
}

int TBrowseGetRowPos( const TBrowse *browse )
{
   return IIF( browse, browse->rowPos, 0 );
}

TBrowseSkipBlock TBrowseGetSkipBlock( const TBrowse *browse )
{
   return IIF( browse, browse->skipBlock, NULL );
}

xBool TBrowseGetStable( const TBrowse *browse )
{
   return IIF( browse, browse->stable, F );
}

xBool TBrowseSetAutoLite( TBrowse *browse, xBool autoLite )
{
   if( !browse )
      return F;

   browse->autoLite = autoLite;
   browse->stable   = F;

   return T;
}

xBool TBrowseSetBorder( TBrowse *browse, const char *border )
{
   if( !browse || ( border && !tbrowseBorderValid( border ) ) )
      return F;

   tbrowseSetText( &browse->border, border, "" );
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetCargo( TBrowse *browse, void *cargo )
{
   if( !browse )
      return F;

   browse->cargo = cargo;

   return T;
}

xBool TBrowseSetColorSpec( TBrowse *browse, const char *colorSpec )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->colorSpec, colorSpec, SetColor( NULL ) );
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetColPos( TBrowse *browse, int colPos )
{
   if( !browse )
      return F;

   browse->colPos = colPos;
   browse->stable = F;

   return T;
}

xBool TBrowseSetColSep( TBrowse *browse, const char *colSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->colSep, colSep, " " );
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetFootSep( TBrowse *browse, const char *footSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->footSep, footSep, "" );
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetFreeze( TBrowse *browse, int freeze )
{
   if( !browse )
      return F;

   browse->freeze = freeze;
   browse->stable = F;

   return T;
}

xBool TBrowseSetGoBottomBlock( TBrowse *browse, TBrowseGoBlock block )
{
   if( !browse )
      return F;

   browse->goBottomBlock = block;

   return T;
}

xBool TBrowseSetGoTopBlock( TBrowse *browse, TBrowseGoBlock block )
{
   if( !browse )
      return F;

   browse->goTopBlock = block;

   return T;
}

xBool TBrowseSetHeadSep( TBrowse *browse, const char *headSep )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->headSep, headSep, "" );
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetHitBottom( TBrowse *browse, xBool hitBottom )
{
   if( !browse )
      return F;

   browse->hitBottom = hitBottom;

   return T;
}

xBool TBrowseSetHitTop( TBrowse *browse, xBool hitTop )
{
   if( !browse )
      return F;

   browse->hitTop = hitTop;

   return T;
}

xBool TBrowseSetMessage( TBrowse *browse, const char *message )
{
   if( !browse )
      return F;

   tbrowseSetText( &browse->message, message, "" );

   return T;
}

xBool TBrowseSetNBottom( TBrowse *browse, int nBottom )
{
   if( !browse )
      return F;

   browse->nBottom = nBottom;
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetNLeft( TBrowse *browse, int nLeft )
{
   if( !browse )
      return F;

   browse->nLeft = nLeft;
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetNRight( TBrowse *browse, int nRight )
{
   if( !browse )
      return F;

   browse->nRight = nRight;
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetNTop( TBrowse *browse, int nTop )
{
   if( !browse )
      return F;

   browse->nTop = nTop;
   tbrowseChanged( browse );

   return T;
}

xBool TBrowseSetRowPos( TBrowse *browse, int rowPos )
{
   int rowCount;

   if( !browse )
      return F;

   rowCount       = TBrowseGetRowCount( browse );
   rowPos         = IIF( rowPos > rowCount, rowCount, rowPos );
   browse->rowPos = IIF( rowPos < 1, 1, rowPos );
   browse->stable = F;

   return T;
}

xBool TBrowseSetSkipBlock( TBrowse *browse, TBrowseSkipBlock block )
{
   if( !browse )
      return F;

   browse->skipBlock = block;

   return T;
}

xBool TBrowseSetStable( TBrowse *browse, xBool stable )
{
   if( !browse )
      return F;

   browse->stable = stable;

   return T;
}

xBool TBrowseColorRect( TBrowse *browse, const int rect[ 4 ], const int colors[ 2 ] )
{
   if( !browse || !rect || !colors )
      return F;

   if( !browse->configured )
      tbrowseConfigure( browse );

   for( int row = IIF( rect[ 0 ] > 1, rect[ 0 ], 1 ); row <= rect[ 2 ] && row <= browse->rows; ++row )
   {
      for( int column = IIF( rect[ 1 ] > 1, rect[ 1 ], 1 ); column <= rect[ 3 ] && column <= browse->layout; ++column )
      {
         TBrowseCell *cell = tbrowseCell( browse, row, column );

         cell->standard = colors[ 0 ];
         cell->selected = colors[ 1 ];
         cell->rect     = T;
      }

      browse->rowShown[ row - 1 ] = F;
   }

   browse->stable = F;

   return T;
}

int TBrowseColWidth( TBrowse *browse, int column )
{
   if( !browse )
      return 0;

   if( !browse->configured )
      tbrowseConfigure( browse );

   return IIF( column >= 1 && column <= browse->layout, browse->colWidth[ column - 1 ], 0 );
}

xBool TBrowseConfigure( TBrowse *browse )
{
   if( !browse )
      return F;

   tbrowseConfigure( browse );

   return T;
}

xBool TBrowseDeHilite( TBrowse *browse )
{
   if( !browse || !tbrowseOnCell( browse ) )
      return F;

   tbrowseDrawCell( browse, browse->rowPos, browse->colPos, F );
   browse->litRow = 0;

   return T;
}

xBool TBrowseForceStable( TBrowse *browse )
{
   if( !browse )
      return F;

   while( !TBrowseStabilize( browse ) )
      ;

   return T;
}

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

xBool TBrowseInvalidate( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->framesShown = F;
   browse->stable      = F;

   return T;
}

xBool TBrowseRefreshAll( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->reread = T;
   browse->stable = F;

   return T;
}

xBool TBrowseRefreshCurrent( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->configured && browse->rowPos >= 1 && browse->rowPos <= browse->rows )
      browse->rowRead[ browse->rowPos - 1 ] = F;

   browse->stable = F;

   return T;
}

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
      browse->litRow                         = 0;
   }

   if( browse->jumpTo != 0 )
   {
      browse->hitTop    = F;
      browse->hitBottom = F;
      browse->rowPos    = IIF( browse->jumpTo < 0, 1, browse->rowCount );
      browse->bufPos    = browse->rowPos;
      browse->jumpTo    = 0;
      browse->rowMove   = 0;
      browse->rowPaging = F;
      browse->reread    = T;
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
   else if( !browse->autoLite && tbrowseOnCell( browse ) )
      SetPos( browse->dataTop + browse->rowPos - 1, browse->colX[ browse->colPos - 1 ] + browse->cellPos[ browse->colPos - 1 ] );

   browse->stable = T;
   DispEnd();

   return T;
}

xBool TBrowseDown( TBrowse *browse )
{
   if( !browse )
      return F;

   ++browse->rowMove;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowseEnd( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->colCount > 0 && browse->freeze >= browse->colCount )
      browse->colPos = browse->colCount;
   else
      browse->colPos = browse->rightVisible;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowseGoBottom( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->goBottomBlock )
      browse->goBottomBlock( browse );

   browse->jumpTo = 1;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowseGoTop( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->goTopBlock )
      browse->goTopBlock( browse );

   browse->jumpTo = -1;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowseHome( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos = browse->leftVisible;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowseLeft( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->colPos > 1 )
      --browse->colPos;

   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePageDown( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->rowMove += browse->rowCount;
   browse->rowPaging = T;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePageUp( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->rowMove -= browse->rowCount;
   browse->rowPaging = T;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePanEnd( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos      = browse->colCount;
   browse->leftVisible = browse->colCount;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePanHome( TBrowse *browse )
{
   if( !browse )
      return F;

   browse->colPos      = 1;
   browse->leftVisible = 1;
   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePanLeft( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->leftVisible > browse->freeze + 1 )
   {
      --browse->leftVisible;
      browse->panning = -1;
   }

   tbrowseMoved( browse );

   return T;
}

xBool TBrowsePanRight( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->rightVisible < browse->colCount )
   {
      ++browse->leftVisible;
      browse->panning = 1;
   }

   tbrowseMoved( browse );

   return T;
}

xBool TBrowseRight( TBrowse *browse )
{
   if( !browse )
      return F;

   if( browse->colPos < browse->colCount )
      ++browse->colPos;

   tbrowseMoved( browse );

   return T;
}

xBool TBrowseUp( TBrowse *browse )
{
   if( !browse )
      return F;

   --browse->rowMove;
   tbrowseMoved( browse );

   return T;
}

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

TBrowseKeyBlock TBrowseGetKey( const TBrowse *browse, int key )
{
   int index;

   if( !browse )
      return NULL;

   index = tbrowseKeyIndex( browse, key );

   return IIF( index >= 0, browse->keys[ index ].block, NULL );
}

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
         return HTCELL;

      if( browse->sepX[ i - 1 ] >= 0 && col >= browse->sepX[ i - 1 ] && col < browse->sepX[ i - 1 ] + tbrowseSepWidth( browse, i ) )
         return HTCOLSEP;
   }

   return HTNOWHERE;
}

TBrowseKeyBlock TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block )
{
   TBrowseKeyBlock old;
   int             index;

   if( !browse )
      return NULL;

   index = tbrowseKeyIndex( browse, key );
   old   = IIF( index >= 0, browse->keys[ index ].block, NULL );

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
      browse->keys                             = xrealloc( browse->keys, ( size_t )( browse->keyCount + 1 ) * sizeof( TBrowseKey ) );
      browse->keys[ browse->keyCount ].key     = key;
      browse->keys[ browse->keyCount++ ].block = block;
      old                                      = block;
   }

   return old;
}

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

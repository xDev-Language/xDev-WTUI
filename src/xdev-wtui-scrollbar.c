/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-scrollbar.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The defaults of xBase: the colors from the parts of SetColor() (unselected, enhanced), and the
   styles: previous arrow, client area, thumb, next arrow */
#define SCROLLBAR_STYLE_VERTICAL   "↑░▓↓"
#define SCROLLBAR_STYLE_HORIZONTAL "←░▓→"

static const int scrollbarParts[ 2 ] = { 5, 2 };

/* ---------------------------------------------------------------------------------------------
   ScrollBar: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a ScrollBar object and its texts
void ScrollBarFree( ScrollBar *scrollBar )
{
   if( !scrollBar )
      return;

   xfree( scrollBar->colorSpec );
   xfree( scrollBar->style );
   xfree( scrollBar );
}

// Create a new ScrollBar object from start to end (rows of a vertical scroll bar, columns of a
// horizontal one) at offset (its column or row); sBlock may be NULL, orient NIL is
// SCROLL_VERTICAL; instance NULL, or its NULL texts and zero numbers, keep the defaults (current
// below 1 gives 1, total below 1 gives 100, a style not of 4 characters gives the default of the
// orientation); NULL when start, end or offset is NIL or orient is not valid
ScrollBar *ScrollBarNew( int start, int end, int offset, ScrollBarBlock sBlock, int orient, const ScrollBarInstance *instance )
{
   static const ScrollBarInstance standard;
   ScrollBar                     *scrollBar;
   const char                    *style;

   orient = IIF( orient == NIL, SCROLL_VERTICAL, orient );
   if( start == NIL || end == NIL || offset == NIL || ( orient != SCROLL_VERTICAL && orient != SCROLL_HORIZONTAL ) )
      return NULL;

   if( !instance )
      instance = &standard;

   style = IIF( orient == SCROLL_VERTICAL, SCROLLBAR_STYLE_VERTICAL, SCROLLBAR_STYLE_HORIZONTAL );
   if( instance->style && classesLength( instance->style ) == 4 )
      style = instance->style;

   scrollBar = xgrabz( sizeof( ScrollBar ) );
   scrollBar->start = start;
   scrollBar->end = end;
   scrollBar->offset = offset;
   scrollBar->orient = orient;
   scrollBar->sBlock = sBlock;
   scrollBar->barLength = end - start - 1;
   scrollBar->current = IIF( instance->current < 1, 1, instance->current );
   scrollBar->total = IIF( instance->total < 1, 100, instance->total );
   scrollBar->thumbPos = 1;
   scrollBar->style = xstrdup( style );
   scrollBar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( NULL, scrollbarParts, 2 ) );
   scrollBar->cargo = instance->cargo;

   return scrollBar;
}

/* ---------------------------------------------------------------------------------------------
   ScrollBar: instance variables
   --------------------------------------------------------------------------------------------- */

// The positions of the client area, between the arrows: end - start - 1
int ScrollBarGetBarLength( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->barLength : 0;
}

// The cargo of the scroll bar, a slot of the program
void *ScrollBarGetCargo( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->cargo : NULL;
}

// The colors of the scroll bar: client area, arrows and thumb
const char *ScrollBarGetColorSpec( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->colorSpec : NULL;
}

// The current item, from 1, that the scroll bar shows
int ScrollBarGetCurrent( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->current : 0;
}

// The row (vertical) or column (horizontal) of the next arrow; 0 with no scroll bar
int ScrollBarGetEnd( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->end : 0;
}

// The column (vertical) or row (horizontal) of the scroll bar; 0 with no scroll bar
int ScrollBarGetOffset( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->offset : 0;
}

// SCROLL_VERTICAL or SCROLL_HORIZONTAL; 0 with no scroll bar
int ScrollBarGetOrient( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->orient : 0;
}

// The block called by ScrollBarUpdate() before the thumb moves
ScrollBarBlock ScrollBarGetSBlock( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->sBlock : NULL;
}

// The row (vertical) or column (horizontal) of the previous arrow; 0 with no scroll bar
int ScrollBarGetStart( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->start : 0;
}

// The four characters of the scroll bar: previous arrow, client area, thumb, next arrow
const char *ScrollBarGetStyle( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->style : NULL;
}

// The place of the thumb in the client area, from 1 to barLength
int ScrollBarGetThumbPos( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->thumbPos : 0;
}

// The number of items that the scroll bar shows
int ScrollBarGetTotal( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->total : 0;
}

// Set the cargo of the scroll bar
xBool ScrollBarSetCargo( ScrollBar *scrollBar, void *cargo )
{
   if( !scrollBar )
      return F;

   scrollBar->cargo = cargo;

   return T;
}

// Set the colors of the scroll bar; NULL: the default from SetColor()
xBool ScrollBarSetColorSpec( ScrollBar *scrollBar, const char *colorSpec )
{
   if( !scrollBar )
      return F;

   if( colorSpec )
      classesText( &scrollBar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( scrollBar->colorSpec );
      scrollBar->colorSpec = classesDefaultColor( NULL, scrollbarParts, 2 );
   }

   return T;
}

// Set the current item, from 1; ScrollBarUpdate() moves the thumb to it
xBool ScrollBarSetCurrent( ScrollBar *scrollBar, int current )
{
   if( !scrollBar )
      return F;

   scrollBar->current = current;

   return T;
}

// Set the row (vertical) or column (horizontal) of the next arrow; barLength follows
xBool ScrollBarSetEnd( ScrollBar *scrollBar, int end )
{
   if( !scrollBar )
      return F;

   scrollBar->end = end;
   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;

   return T;
}

// Set the column (vertical) or row (horizontal) of the scroll bar
xBool ScrollBarSetOffset( ScrollBar *scrollBar, int offset )
{
   if( !scrollBar )
      return F;

   scrollBar->offset = offset;

   return T;
}

// Set SCROLL_VERTICAL or SCROLL_HORIZONTAL; the style stays; F with another value
xBool ScrollBarSetOrient( ScrollBar *scrollBar, int orient )
{
   if( !scrollBar || ( orient != SCROLL_VERTICAL && orient != SCROLL_HORIZONTAL ) )
      return F;

   scrollBar->orient = orient;

   return T;
}

// Set the block called by ScrollBarUpdate() before the thumb moves; NULL: none
xBool ScrollBarSetSBlock( ScrollBar *scrollBar, ScrollBarBlock sBlock )
{
   if( !scrollBar )
      return F;

   scrollBar->sBlock = sBlock;

   return T;
}

// Set the row (vertical) or column (horizontal) of the previous arrow; barLength follows
xBool ScrollBarSetStart( ScrollBar *scrollBar, int start )
{
   if( !scrollBar )
      return F;

   scrollBar->start = start;
   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;

   return T;
}

// Set the four characters of the scroll bar; NULL: the default of the orientation, "↑░▓↓" or
// "←░▓→"; F when the style does not have four characters
xBool ScrollBarSetStyle( ScrollBar *scrollBar, const char *style )
{
   if( !scrollBar || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &scrollBar->style, style, IIF( scrollBar->orient == SCROLL_VERTICAL, SCROLLBAR_STYLE_VERTICAL, SCROLLBAR_STYLE_HORIZONTAL ) );

   return T;
}

// Set the number of items; ScrollBarUpdate() moves the thumb by it
xBool ScrollBarSetTotal( ScrollBar *scrollBar, int total )
{
   if( !scrollBar )
      return F;

   scrollBar->total = total;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   ScrollBar: methods
   --------------------------------------------------------------------------------------------- */

// Compute barLength and thumbPos from current and total, as xBase does; F when the client area
// has less than 2 positions or total is less than 2, then nothing is drawn
static xBool scrollbarThumb( ScrollBar *scrollBar )
{
   double position;

   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;
   if( scrollBar->barLength < 2 || scrollBar->total < 2 )
      return F;

   position = round( scrollBar->current * ( ( scrollBar->barLength - 1 ) / ( double )scrollBar->total ) + 1 );
   position = IIF( position < 1, 1, position );
   scrollBar->thumbPos = ( int )IIF( position > scrollBar->barLength, scrollBar->barLength, position );

   return T;
}

// Draw the character index (from 0) of the style at the place position along the scroll bar
static void scrollbarChar( const ScrollBar *scrollBar, int position, int index, const char *color )
{
   char text[ 5 ];

   classesCharAt( scrollBar->style, index, text );
   if( scrollBar->orient == SCROLL_VERTICAL )
      classesWrite( position, scrollBar->offset, text, color );
   else
      classesWrite( scrollBar->offset, position, text, color );
}

// Draw the scroll bar: the client area in color 1, the arrows and the thumb in color 2; nothing
// when the client area has less than 2 positions or total is less than 2
xBool ScrollBarDisplay( ScrollBar *scrollBar )
{
   char area[ CLRSTR_LEN ];
   char arrows[ CLRSTR_LEN ];

   if( !scrollBar )
      return F;

   if( !scrollbarThumb( scrollBar ) )
      return T;

   classesColor( scrollBar->colorSpec, 1, area, sizeof( area ) );
   classesColor( scrollBar->colorSpec, 2, arrows, sizeof( arrows ) );
   DispBegin();
   for( int position = scrollBar->start + 1; position < scrollBar->end; ++position )
      scrollbarChar( scrollBar, position, 1, area );

   scrollbarChar( scrollBar, scrollBar->start, 0, arrows );
   scrollbarChar( scrollBar, scrollBar->start + scrollBar->thumbPos, 2, arrows );
   scrollbarChar( scrollBar, scrollBar->end, 3, arrows );
   DispEnd();

   return T;
}

// Where the screen position row, col is on the scroll bar: HTSCROLLUNITDEC on the previous
// arrow, HTSCROLLUNITINC on the next one, HTSCROLLTHUMBDRAG on the thumb, HTSCROLLBLOCKDEC and
// HTSCROLLBLOCKINC before and after the thumb, otherwise HTNOWHERE
int ScrollBarHitTest( const ScrollBar *scrollBar, int row, int col )
{
   int along;
   int across;
   int thumb;

   if( !scrollBar )
      return HTNOWHERE;

   along = IIF( scrollBar->orient == SCROLL_VERTICAL, row, col );
   across = IIF( scrollBar->orient == SCROLL_VERTICAL, col, row );
   thumb = scrollBar->start + scrollBar->thumbPos;
   if( across != scrollBar->offset || along < scrollBar->start || along > scrollBar->end )
      return HTNOWHERE;

   if( along == scrollBar->start )
      return HTSCROLLUNITDEC;

   if( along == scrollBar->end )
      return HTSCROLLUNITINC;

   if( along < thumb )
      return HTSCROLLBLOCKDEC;

   if( along > thumb )
      return HTSCROLLBLOCKINC;

   return HTSCROLLTHUMBDRAG;
}

// Move the thumb to current: sBlock is called first, then thumbPos is computed again and, when
// it changed, the old place gets the client area character and the thumb is drawn at the new one
xBool ScrollBarUpdate( ScrollBar *scrollBar )
{
   char area[ CLRSTR_LEN ];
   char arrows[ CLRSTR_LEN ];
   int  old;

   if( !scrollBar )
      return F;

   old = scrollBar->thumbPos;
   if( scrollBar->sBlock )
      scrollBar->sBlock( scrollBar );

   if( !scrollbarThumb( scrollBar ) || old == scrollBar->thumbPos )
      return T;

   classesColor( scrollBar->colorSpec, 1, area, sizeof( area ) );
   classesColor( scrollBar->colorSpec, 2, arrows, sizeof( arrows ) );
   DispBegin();
   scrollbarChar( scrollBar, scrollBar->start + old, 1, area );
   scrollbarChar( scrollBar, scrollBar->start + scrollBar->thumbPos, 2, arrows );
   DispEnd();

   return T;
}

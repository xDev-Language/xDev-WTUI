#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-scrollbar.h"

#define SCROLLBAR_STYLE_VERTICAL   "↑░▓↓"
#define SCROLLBAR_STYLE_HORIZONTAL "←░▓→"

static const int scrollbarParts[ 2 ] = { 5, 2 };

void ScrollBarFree( ScrollBar *scrollBar )
{
   if( !scrollBar )
      return;

   xfree( scrollBar->colorSpec );
   xfree( scrollBar->style );
   xfree( scrollBar );
}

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

   scrollBar            = xgrabz( sizeof( ScrollBar ) );
   scrollBar->start     = start;
   scrollBar->end       = end;
   scrollBar->offset    = offset;
   scrollBar->orient    = orient;
   scrollBar->sBlock    = sBlock;
   scrollBar->barLength = end - start - 1;
   scrollBar->current   = IIF( instance->current < 1, 1, instance->current );
   scrollBar->total     = IIF( instance->total < 1, 100, instance->total );
   scrollBar->thumbPos  = 1;
   scrollBar->style     = xstrdup( style );
   scrollBar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( NULL, scrollbarParts, 2 ) );
   scrollBar->cargo     = instance->cargo;

   return scrollBar;
}

int ScrollBarGetBarLength( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->barLength : 0;
}

void *ScrollBarGetCargo( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->cargo : NULL;
}

const char *ScrollBarGetColorSpec( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->colorSpec : NULL;
}

int ScrollBarGetCurrent( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->current : 0;
}

int ScrollBarGetEnd( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->end : 0;
}

int ScrollBarGetOffset( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->offset : 0;
}

int ScrollBarGetOrient( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->orient : 0;
}

ScrollBarBlock ScrollBarGetSBlock( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->sBlock : NULL;
}

int ScrollBarGetStart( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->start : 0;
}

const char *ScrollBarGetStyle( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->style : NULL;
}

int ScrollBarGetThumbPos( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->thumbPos : 0;
}

int ScrollBarGetTotal( const ScrollBar *scrollBar )
{
   return scrollBar ? scrollBar->total : 0;
}

xBool ScrollBarSetCargo( ScrollBar *scrollBar, void *cargo )
{
   if( !scrollBar )
      return F;

   scrollBar->cargo = cargo;

   return T;
}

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

xBool ScrollBarSetCurrent( ScrollBar *scrollBar, int current )
{
   if( !scrollBar )
      return F;

   scrollBar->current = current;

   return T;
}

xBool ScrollBarSetEnd( ScrollBar *scrollBar, int end )
{
   if( !scrollBar )
      return F;

   scrollBar->end       = end;
   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;

   return T;
}

xBool ScrollBarSetOffset( ScrollBar *scrollBar, int offset )
{
   if( !scrollBar )
      return F;

   scrollBar->offset = offset;

   return T;
}

xBool ScrollBarSetOrient( ScrollBar *scrollBar, int orient )
{
   if( !scrollBar || ( orient != SCROLL_VERTICAL && orient != SCROLL_HORIZONTAL ) )
      return F;

   scrollBar->orient = orient;

   return T;
}

xBool ScrollBarSetSBlock( ScrollBar *scrollBar, ScrollBarBlock sBlock )
{
   if( !scrollBar )
      return F;

   scrollBar->sBlock = sBlock;

   return T;
}

xBool ScrollBarSetStart( ScrollBar *scrollBar, int start )
{
   if( !scrollBar )
      return F;

   scrollBar->start     = start;
   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;

   return T;
}

xBool ScrollBarSetStyle( ScrollBar *scrollBar, const char *style )
{
   if( !scrollBar || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &scrollBar->style, style,
                IIF( scrollBar->orient == SCROLL_VERTICAL, SCROLLBAR_STYLE_VERTICAL, SCROLLBAR_STYLE_HORIZONTAL ) );

   return T;
}

xBool ScrollBarSetTotal( ScrollBar *scrollBar, int total )
{
   if( !scrollBar )
      return F;

   scrollBar->total = total;

   return T;
}

static xBool scrollbarThumb( ScrollBar *scrollBar )
{
   double position;

   scrollBar->barLength = scrollBar->end - scrollBar->start - 1;
   if( scrollBar->barLength < 2 || scrollBar->total < 2 )
      return F;

   position            = round( scrollBar->current * ( ( scrollBar->barLength - 1 ) / ( double )scrollBar->total ) + 1 );
   position            = IIF( position < 1, 1, position );
   scrollBar->thumbPos = ( int )IIF( position > scrollBar->barLength, scrollBar->barLength, position );

   return T;
}

static void scrollbarChar( const ScrollBar *scrollBar, int position, int index, const char *color )
{
   char text[ 5 ];

   classesCharAt( scrollBar->style, index, text );
   if( scrollBar->orient == SCROLL_VERTICAL )
      classesWrite( position, scrollBar->offset, text, color );
   else
      classesWrite( scrollBar->offset, position, text, color );
}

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

int ScrollBarHitTest( const ScrollBar *scrollBar, int row, int col )
{
   int along;
   int across;
   int thumb;

   if( !scrollBar )
      return HTNOWHERE;

   along  = IIF( scrollBar->orient == SCROLL_VERTICAL, row, col );
   across = IIF( scrollBar->orient == SCROLL_VERTICAL, col, row );
   thumb  = scrollBar->start + scrollBar->thumbPos;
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

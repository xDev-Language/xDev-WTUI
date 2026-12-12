#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-topbarmenu.h"

#define TOPBAR_COLOR "N/W,W/N,W+/W,W+/N,N+/W,W/N"

static const int topbarParts[ 6 ] = { 5, 2, 4, 2, 1, 3 };

void TopBarFree( TopBarMenu *topBar )
{
   if( !topBar )
      return;

   for( int i = 0; i < topBar->itemCount; ++i )
      MenuItemFree( topBar->items[ i ] );

   xfree( topBar->items );
   xfree( topBar->colorSpec );
   xfree( topBar );
}

TopBarMenu *TopBarNew( int row, int left, int right, const TopBarInstance *instance )
{
   static const TopBarInstance standard;
   TopBarMenu                 *topBar;

   if( row == NIL || left == NIL || right == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   topBar            = xgrabz( sizeof( TopBarMenu ) );
   topBar->row       = row;
   topBar->left      = left;
   topBar->right     = right;
   topBar->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( TOPBAR_COLOR, topbarParts, 6 ) );
   topBar->cargo     = instance->cargo;

   return topBar;
}

static int topbarSelectable( const TopBarMenu *topBar, int from, int step )
{
   for( int position = from; position >= 1 && position <= topBar->itemCount; position += step )
   {
      const MenuItem *item = topBar->items[ position - 1 ];

      if( item->enabled && strcmp( item->caption, MENU_SEPARATOR ) != 0 )
         return position;
   }

   return 0;
}

void *TopBarGetCargo( const TopBarMenu *topBar )
{
   return topBar ? topBar->cargo : NULL;
}

const char *TopBarGetColorSpec( const TopBarMenu *topBar )
{
   return topBar ? topBar->colorSpec : NULL;
}

int TopBarGetCurrent( const TopBarMenu *topBar )
{
   return topBar ? topBar->current : 0;
}

int TopBarGetItemCount( const TopBarMenu *topBar )
{
   return topBar ? topBar->itemCount : 0;
}

int TopBarGetLeft( const TopBarMenu *topBar )
{
   return topBar ? topBar->left : 0;
}

int TopBarGetRight( const TopBarMenu *topBar )
{
   return topBar ? topBar->right : 0;
}

int TopBarGetRow( const TopBarMenu *topBar )
{
   return topBar ? topBar->row : 0;
}

xBool TopBarSetCargo( TopBarMenu *topBar, void *cargo )
{
   if( !topBar )
      return F;

   topBar->cargo = cargo;

   return T;
}

xBool TopBarSetColorSpec( TopBarMenu *topBar, const char *colorSpec )
{
   if( !topBar )
      return F;

   if( colorSpec )
      classesText( &topBar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( topBar->colorSpec );
      topBar->colorSpec = classesDefaultColor( TOPBAR_COLOR, topbarParts, 6 );
   }

   return T;
}

xBool TopBarSetCurrent( TopBarMenu *topBar, int current )
{
   if( !topBar || ( current != 0 && topbarSelectable( topBar, current, 1 ) != current ) )
      return F;

   topBar->current = current;

   return T;
}

xBool TopBarSetLeft( TopBarMenu *topBar, int left )
{
   if( !topBar )
      return F;

   topBar->left = left;

   return T;
}

xBool TopBarSetRight( TopBarMenu *topBar, int right )
{
   if( !topBar )
      return F;

   topBar->right = right;

   return T;
}

xBool TopBarSetRow( TopBarMenu *topBar, int row )
{
   if( !topBar )
      return F;

   topBar->row = row;

   return T;
}

static void topbarInsert( TopBarMenu *topBar, int index, MenuItem *item )
{
   if( topBar->itemCount >= topBar->capacity )
   {
      topBar->capacity += 8;
      topBar->items = xrealloc( topBar->items, ( size_t )topBar->capacity * sizeof( MenuItem * ) );
   }

   memmove( &topBar->items[ index + 1 ], &topBar->items[ index ], ( size_t )( topBar->itemCount - index ) * sizeof( MenuItem * ) );
   topBar->items[ index ] = item;
   ++topBar->itemCount;
}

xBool TopBarAddItem( TopBarMenu *topBar, MenuItem *item )
{
   if( !topBar || !item )
      return F;

   topbarInsert( topBar, topBar->itemCount, item );

   return T;
}

xBool TopBarDelItem( TopBarMenu *topBar, int position )
{
   MenuItem *item = TopBarRemoveItem( topBar, position );

   if( !item )
      return F;

   MenuItemFree( item );

   return T;
}

MenuItem *TopBarRemoveItem( TopBarMenu *topBar, int position )
{
   MenuItem *item;

   if( !topBar || position < 1 || position > topBar->itemCount )
      return NULL;

   item = topBar->items[ position - 1 ];
   if( item->popUp && PopUpIsOpen( item->popUp ) )
      PopUpClose( item->popUp, T );

   memmove( &topBar->items[ position - 1 ], &topBar->items[ position ], ( size_t )( topBar->itemCount - position ) * sizeof( MenuItem * ) );
   --topBar->itemCount;
   if( position < topBar->current )
      --topBar->current;
   else if( position == topBar->current )
   {
      topBar->current = topbarSelectable( topBar, position, 1 );
      if( topBar->current == 0 )
         topBar->current = topbarSelectable( topBar, position - 1, -1 );
   }

   return item;
}

MenuItem *TopBarReplaceItem( TopBarMenu *topBar, int position, MenuItem *item )
{
   MenuItem *old;

   if( !topBar || !item || position < 1 || position > topBar->itemCount )
      return NULL;

   old = topBar->items[ position - 1 ];
   if( old->popUp && PopUpIsOpen( old->popUp ) )
      PopUpClose( old->popUp, T );

   topBar->items[ position - 1 ] = item;

   return old;
}

MenuItem *TopBarGetItem( const TopBarMenu *topBar, int position )
{
   if( !topBar || position < 1 || position > topBar->itemCount )
      return NULL;

   return topBar->items[ position - 1 ];
}

xBool TopBarInsItem( TopBarMenu *topBar, int position, MenuItem *item )
{
   if( !topBar || !item || position < 1 || position > topBar->itemCount )
      return F;

   topbarInsert( topBar, position - 1, item );
   if( position <= topBar->current )
      ++topBar->current;

   return T;
}

xBool TopBarSetItem( TopBarMenu *topBar, int position, MenuItem *item )
{
   MenuItem *old = TopBarReplaceItem( topBar, position, item );

   if( !old )
      return F;

   if( old != item )
   {
      if( old->popUp == item->popUp )
         old->popUp = NULL;

      MenuItemFree( old );
   }

   return T;
}

static int topbarWidth( const TopBarMenu *topBar, int position )
{
   return classesCaptionLength( topBar->items[ position - 1 ]->caption ) + 2;
}

static int topbarColumn( const TopBarMenu *topBar, int position )
{
   int col = topBar->left;

   for( int i = 1; i <= position; ++i )
   {
      int width = topbarWidth( topBar, i );

      if( col > topBar->right - width + 1 )
         col = topBar->right - width + 1;

      if( i < position )
         col += width;
   }

   return col;
}

xBool TopBarDisplay( TopBarMenu *topBar )
{
   char  color[ CLRSTR_LEN ];
   char  accelColor[ CLRSTR_LEN ];
   int   width;
   char *blank;

   if( !topBar )
      return F;

   width = topBar->right - topBar->left + 1;
   width = IIF( width > 0, width, 0 );
   blank = xgrab( ( size_t )width + 1 );
   memset( blank, ' ', ( size_t )width );
   blank[ width ] = 0;
   DispBegin();
   classesWrite( topBar->row, topBar->left, blank, classesColor( topBar->colorSpec, 1, color, sizeof( color ) ) );
   xfree( blank );
   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      const MenuItem *item = topBar->items[ position - 1 ];
      int             col  = topbarColumn( topBar, position );

      if( position == topBar->current )
      {
         classesColor( topBar->colorSpec, 2, color, sizeof( color ) );
         classesColor( topBar->colorSpec, 4, accelColor, sizeof( accelColor ) );
      }
      else if( !item->enabled )
      {
         classesColor( topBar->colorSpec, 5, color, sizeof( color ) );
         snprintf( accelColor, sizeof( accelColor ), "%s", color );
      }
      else
      {
         classesColor( topBar->colorSpec, 1, color, sizeof( color ) );
         classesColor( topBar->colorSpec, 3, accelColor, sizeof( accelColor ) );
      }

      classesWrite( topBar->row, col, " ", color );
      classesDrawCaption( topBar->row, col + 1, item->caption, color, accelColor );
      classesWrite( topBar->row, col + topbarWidth( topBar, position ) - 1, " ", color );
      if( item->popUp )
      {
         item->popUp->top    = topBar->row + 1;
         item->popUp->left   = col;
         item->popUp->bottom = NIL;
         item->popUp->right  = NIL;
      }
   }

   DispEnd();

   return T;
}

int TopBarHitTest( const TopBarMenu *topBar, int row, int col )
{
   if( !topBar || row != topBar->row )
      return HTNOWHERE;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      int itemCol = topbarColumn( topBar, position );

      if( col >= itemCol && col < itemCol + topbarWidth( topBar, position ) )
         return position;
   }

   return HTNOWHERE;
}

int TopBarGetAccel( const TopBarMenu *topBar, int key )
{
   char letter = classesAltLetter( key );

   if( !topBar || !letter )
      return 0;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      if( classesIsAccel( topBar->items[ position - 1 ]->caption, ( unsigned char )letter ) )
         return position;
   }

   return 0;
}

int TopBarGetFirst( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, 1, 1 ) : 0;
}

int TopBarGetLast( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->itemCount, -1 ) : 0;
}

int TopBarGetNext( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->current + 1, 1 ) : 0;
}

int TopBarGetPrev( const TopBarMenu *topBar )
{
   return topBar ? topbarSelectable( topBar, topBar->current - 1, -1 ) : 0;
}

xBool TopBarSelect( TopBarMenu *topBar, int position )
{
   return TopBarSetCurrent( topBar, position );
}

int TopBarGetShortct( const TopBarMenu *topBar, int key )
{
   if( !topBar || key == 0 )
      return 0;

   for( int position = 1; position <= topBar->itemCount; ++position )
   {
      if( topBar->items[ position - 1 ]->shortcut == key )
         return position;
   }

   return 0;
}

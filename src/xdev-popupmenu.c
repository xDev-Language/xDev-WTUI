#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-popupmenu.h"

#define POPUP_COLOR  "N/W,W/N,W+/W,W+/N,N+/W,W/N"
#define POPUP_BORDER B_SINGLE SEPARATOR_SINGLE

static const int popupParts[ 6 ] = { 5, 2, 4, 2, 1, 3 };

void PopUpFree( PopUpMenu *popUp )
{
   if( !popUp )
      return;

   PopUpClose( popUp, T );
   for( int i = 0; i < popUp->itemCount; ++i )
      MenuItemFree( popUp->items[ i ] );

   xfree( popUp->items );
   xfree( popUp->border );
   xfree( popUp->colorSpec );
   xfree( popUp->screen );
   xfree( popUp );
}

static xBool popupBorderValid( const char *border )
{
   int length = classesLength( border );

   return IIF( length == 0 || length == 11, T, F );
}

PopUpMenu *PopUpNew( int top, int left, int bottom, int right, const PopUpInstance *instance )
{
   static const PopUpInstance standard;
   PopUpMenu                 *popUp = xgrabz( sizeof( PopUpMenu ) );

   if( !instance )
      instance = &standard;

   popUp->top       = top;
   popUp->left      = left;
   popUp->bottom    = bottom;
   popUp->right     = right;
   popUp->border    = xstrdup( IIF( instance->border && popupBorderValid( instance->border ), instance->border, POPUP_BORDER ) );
   popUp->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( POPUP_COLOR, popupParts, 6 ) );
   popUp->cargo     = instance->cargo;

   return popUp;
}

const char *PopUpGetBorder( const PopUpMenu *popUp )
{
   return popUp ? popUp->border : NULL;
}

int PopUpGetBottom( const PopUpMenu *popUp )
{
   return popUp ? popUp->bottom : 0;
}

void *PopUpGetCargo( const PopUpMenu *popUp )
{
   return popUp ? popUp->cargo : NULL;
}

const char *PopUpGetColorSpec( const PopUpMenu *popUp )
{
   return popUp ? popUp->colorSpec : NULL;
}

int PopUpGetCurrent( const PopUpMenu *popUp )
{
   return popUp ? popUp->current : 0;
}

int PopUpGetItemCount( const PopUpMenu *popUp )
{
   return popUp ? popUp->itemCount : 0;
}

int PopUpGetLeft( const PopUpMenu *popUp )
{
   return popUp ? popUp->left : 0;
}

int PopUpGetRight( const PopUpMenu *popUp )
{
   return popUp ? popUp->right : 0;
}

int PopUpGetTop( const PopUpMenu *popUp )
{
   return popUp ? popUp->top : 0;
}

int PopUpGetWidth( const PopUpMenu *popUp )
{
   int width = 0;

   if( !popUp )
      return 0;

   for( int i = 0; i < popUp->itemCount; ++i )
   {
      const MenuItem *item      = popUp->items[ i ];
      int             itemWidth = classesCaptionLength( item->caption ) + IIF( item->popUp, 3, 2 );

      width = IIF( itemWidth > width, itemWidth, width );
   }

   return width;
}

xBool PopUpSetBorder( PopUpMenu *popUp, const char *border )
{
   if( !popUp || ( border && !popupBorderValid( border ) ) )
      return F;

   classesText( &popUp->border, border, POPUP_BORDER );

   return T;
}

xBool PopUpSetBottom( PopUpMenu *popUp, int bottom )
{
   if( !popUp )
      return F;

   popUp->bottom = bottom;

   return T;
}

xBool PopUpSetCargo( PopUpMenu *popUp, void *cargo )
{
   if( !popUp )
      return F;

   popUp->cargo = cargo;

   return T;
}

xBool PopUpSetColorSpec( PopUpMenu *popUp, const char *colorSpec )
{
   if( !popUp )
      return F;

   if( colorSpec )
      classesText( &popUp->colorSpec, colorSpec, NULL );
   else
   {
      xfree( popUp->colorSpec );
      popUp->colorSpec = classesDefaultColor( POPUP_COLOR, popupParts, 6 );
   }

   return T;
}

xBool PopUpSetLeft( PopUpMenu *popUp, int left )
{
   if( !popUp )
      return F;

   popUp->left = left;

   return T;
}

xBool PopUpSetRight( PopUpMenu *popUp, int right )
{
   if( !popUp )
      return F;

   popUp->right = right;

   return T;
}

xBool PopUpSetTop( PopUpMenu *popUp, int top )
{
   if( !popUp )
      return F;

   popUp->top = top;

   return T;
}

static xBool popupIsSeparator( const MenuItem *item )
{
   return strcmp( item->caption, MENU_SEPARATOR ) == 0;
}

static int popupSelectable( const PopUpMenu *popUp, int from, int step )
{
   for( int position = from; position >= 1 && position <= popUp->itemCount; position += step )
   {
      const MenuItem *item = popUp->items[ position - 1 ];

      if( item->enabled && !popupIsSeparator( item ) )
         return position;
   }

   return 0;
}

static void popupInsert( PopUpMenu *popUp, int index, MenuItem *item )
{
   if( popUp->itemCount >= popUp->capacity )
   {
      popUp->capacity += 8;
      popUp->items = xrealloc( popUp->items, ( size_t )popUp->capacity * sizeof( MenuItem * ) );
   }

   memmove( &popUp->items[ index + 1 ], &popUp->items[ index ], ( size_t )( popUp->itemCount - index ) * sizeof( MenuItem * ) );
   popUp->items[ index ] = item;
   ++popUp->itemCount;
}

xBool PopUpAddItem( PopUpMenu *popUp, MenuItem *item )
{
   if( !popUp || !item )
      return F;

   popupInsert( popUp, popUp->itemCount, item );

   return T;
}

xBool PopUpDelItem( PopUpMenu *popUp, int position )
{
   MenuItem *item = PopUpRemoveItem( popUp, position );

   if( !item )
      return F;

   MenuItemFree( item );

   return T;
}

MenuItem *PopUpRemoveItem( PopUpMenu *popUp, int position )
{
   MenuItem *item;

   if( !popUp || position < 1 || position > popUp->itemCount )
      return NULL;

   item = popUp->items[ position - 1 ];
   if( item->popUp && item->popUp->isOpen )
      PopUpClose( item->popUp, T );

   memmove( &popUp->items[ position - 1 ], &popUp->items[ position ], ( size_t )( popUp->itemCount - position ) * sizeof( MenuItem * ) );
   --popUp->itemCount;
   if( position < popUp->current )
      --popUp->current;
   else if( position == popUp->current )
   {
      popUp->current = popupSelectable( popUp, position, 1 );
      if( popUp->current == 0 )
         popUp->current = popupSelectable( popUp, position - 1, -1 );
   }

   return item;
}

MenuItem *PopUpReplaceItem( PopUpMenu *popUp, int position, MenuItem *item )
{
   MenuItem *old;

   if( !popUp || !item || position < 1 || position > popUp->itemCount )
      return NULL;

   old = popUp->items[ position - 1 ];
   if( old->popUp && old->popUp->isOpen )
      PopUpClose( old->popUp, T );

   popUp->items[ position - 1 ] = item;

   return old;
}

MenuItem *PopUpGetItem( const PopUpMenu *popUp, int position )
{
   if( !popUp || position < 1 || position > popUp->itemCount )
      return NULL;

   return popUp->items[ position - 1 ];
}

xBool PopUpInsItem( PopUpMenu *popUp, int position, MenuItem *item )
{
   if( !popUp || !item || position < 1 || position > popUp->itemCount )
      return F;

   popupInsert( popUp, position - 1, item );
   if( position <= popUp->current )
      ++popUp->current;

   return T;
}

xBool PopUpSetItem( PopUpMenu *popUp, int position, MenuItem *item )
{
   MenuItem *old = PopUpReplaceItem( popUp, position, item );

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

static void popupBorder( const PopUpMenu *popUp, int from, int count, const char *fill, char *out )
{
   char   letter[ 5 ];
   size_t used = 0;

   *out = 0;
   for( int i = 0; i < count; ++i )
   {
      size_t length;

      if( *popUp->border )
         classesCharAt( popUp->border, from + i, letter );
      else
         snprintf( letter, sizeof( letter ), "%s", IIF( fill, fill, " " ) );

      length = strlen( letter );
      memcpy( out + used, letter, length + 1 );
      used += length;
   }
}

static void popupPlace( PopUpMenu *popUp )
{
   int width  = PopUpGetWidth( popUp );
   int height = popUp->itemCount;

   if( popUp->top == NIL )
      popUp->top = IIF( popUp->bottom == NIL, ( MaxRow() + 1 - ( height + 2 ) ) / 2, popUp->bottom - height - 1 );

   if( popUp->left == NIL )
      popUp->left = IIF( popUp->right == NIL, ( MaxCol() + 1 - ( width + 2 ) ) / 2, popUp->right - width - 1 );

   if( popUp->top + height + 1 > MaxRow() )
      popUp->top = MaxRow() - height - 1;

   if( popUp->left + width + 1 > MaxCol() )
      popUp->left = MaxCol() - width - 1;

   popUp->top    = IIF( popUp->top < 0, 0, popUp->top );
   popUp->left   = IIF( popUp->left < 0, 0, popUp->left );
   popUp->bottom = popUp->top + height + 1;
   popUp->right  = popUp->left + width + 1;
}

static void popupSeparator( const PopUpMenu *popUp, int row, int width, const char *color )
{
   char   end[ 5 ];
   char   middle[ 5 ];
   char  *line = xgrab( ( size_t )width * 4 + 1 );
   size_t length;

   popupBorder( popUp, 8, 1, NULL, end );
   classesWrite( row, popUp->left, end, color );
   popupBorder( popUp, 9, 1, MENU_SEPARATOR, middle );
   length = strlen( middle );
   *line  = 0;
   for( int i = 0; i < width; ++i )
      memcpy( line + ( size_t )i * length, middle, length + 1 );

   classesWrite( row, popUp->left + 1, line, color );
   popupBorder( popUp, 10, 1, NULL, end );
   classesWrite( row, popUp->right, end, color );
   xfree( line );
}

static void popupItem( const PopUpMenu *popUp, int position, int width )
{
   const MenuItem *item = popUp->items[ position - 1 ];
   int             row  = popUp->top + position;
   char            color[ CLRSTR_LEN ];
   char            accelColor[ CLRSTR_LEN ];
   char            mark[ 5 ];
   char           *blank = xgrab( ( size_t )width + 1 );

   if( position == popUp->current )
   {
      classesColor( popUp->colorSpec, 2, color, sizeof( color ) );
      classesColor( popUp->colorSpec, 4, accelColor, sizeof( accelColor ) );
   }
   else if( !item->enabled )
   {
      classesColor( popUp->colorSpec, 5, color, sizeof( color ) );
      snprintf( accelColor, sizeof( accelColor ), "%s", color );
   }
   else
   {
      classesColor( popUp->colorSpec, 1, color, sizeof( color ) );
      classesColor( popUp->colorSpec, 3, accelColor, sizeof( accelColor ) );
   }

   memset( blank, ' ', ( size_t )width );
   blank[ width ] = 0;
   classesWrite( row, popUp->left + 1, blank, color );
   xfree( blank );
   if( item->checked )
   {
      classesCharAt( item->style, 0, mark );
      classesWrite( row, popUp->left + 1, mark, color );
   }

   classesDrawCaption( row, popUp->left + 2, item->caption, color, accelColor );
   if( item->popUp )
   {
      classesCharAt( item->style, 1, mark );
      classesWrite( row, popUp->right - 1, mark, color );
      item->popUp->top    = row;
      item->popUp->left   = popUp->right + 1;
      item->popUp->bottom = NIL;
      item->popUp->right  = NIL;
   }
}

static void popupSave( PopUpMenu *popUp )
{
   if( popUp->screen )
      RestScreen( popUp->screenTop, popUp->screenLeft, popUp->screenBottom, popUp->screenRight, popUp->screen );

   xfree( popUp->screen );
   popUp->screenTop    = popUp->top;
   popUp->screenLeft   = popUp->left;
   popUp->screenBottom = popUp->bottom;
   popUp->screenRight  = popUp->right;
   popUp->screen       = SaveScreen( popUp->screenTop, popUp->screenLeft, popUp->screenBottom, popUp->screenRight );
}

xBool PopUpClose( PopUpMenu *popUp, int closeChild )
{
   PopUpMenu *child;

   if( !popUp )
      return F;

   if( !popUp->isOpen )
      return T;

   if( closeChild != F && popUp->current >= 1 && popUp->current <= popUp->itemCount )
   {
      child = popUp->items[ popUp->current - 1 ]->popUp;
      if( child && child->isOpen )
         PopUpClose( child, closeChild );
   }

   if( popUp->screen )
      RestScreen( popUp->screenTop, popUp->screenLeft, popUp->screenBottom, popUp->screenRight, popUp->screen );

   xfree( popUp->screen );
   popUp->screen  = NULL;
   popUp->isOpen  = F;
   popUp->current = 0;

   return T;
}

xBool PopUpDisplay( PopUpMenu *popUp )
{
   char frame[ 8 * 4 + 1 ];
   char color[ CLRSTR_LEN ];
   int  width;

   if( !popUp )
      return F;

   if( !popUp->isOpen )
      return T;

   popupPlace( popUp );
   width = popUp->right - popUp->left - 1;
   classesColor( popUp->colorSpec, 6, color, sizeof( color ) );
   popupBorder( popUp, 0, 8, NULL, frame );
   DispBegin();
   if( popUp->top != popUp->screenTop || popUp->left != popUp->screenLeft || popUp->bottom != popUp->screenBottom ||
       popUp->right != popUp->screenRight )
      popupSave( popUp );

   DispBox( popUp->top, popUp->left, popUp->bottom, popUp->right, frame, color );
   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( popupIsSeparator( popUp->items[ position - 1 ] ) )
         popupSeparator( popUp, popUp->top + position, width, color );
      else
         popupItem( popUp, position, width );
   }

   DispEnd();

   return T;
}

int PopUpHitTest( const PopUpMenu *popUp, int row, int col )
{
   int hit;

   if( !popUp || !popUp->isOpen )
      return HTNOWHERE;

   hit = classesFrameHit( popUp->top, popUp->left, popUp->bottom, popUp->right, row, col );
   if( hit != HTNOWHERE )
      return hit;

   if( row <= popUp->top || row >= popUp->bottom || col <= popUp->left || col >= popUp->right || row - popUp->top > popUp->itemCount )
      return HTNOWHERE;

   return IIF( popupIsSeparator( popUp->items[ row - popUp->top - 1 ] ), HTSEPARATOR, row - popUp->top );
}

xBool PopUpIsOpen( const PopUpMenu *popUp )
{
   return popUp ? popUp->isOpen : F;
}

xBool PopUpOpen( PopUpMenu *popUp )
{
   if( !popUp )
      return F;

   if( popUp->isOpen )
      return T;

   popupPlace( popUp );
   popupSave( popUp );
   popUp->isOpen = T;
   PopUpDisplay( popUp );

   return T;
}

int PopUpGetAccel( const PopUpMenu *popUp, int key )
{
   if( !popUp )
      return 0;

   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( classesIsAccel( popUp->items[ position - 1 ]->caption, key ) )
         return position;
   }

   return 0;
}

int PopUpGetFirst( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, 1, 1 ) : 0;
}

int PopUpGetLast( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->itemCount, -1 ) : 0;
}

int PopUpGetNext( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->current + 1, 1 ) : 0;
}

int PopUpGetPrev( const PopUpMenu *popUp )
{
   return popUp ? popupSelectable( popUp, popUp->current - 1, -1 ) : 0;
}

int PopUpGetShortct( const PopUpMenu *popUp, int key )
{
   if( !popUp || key == 0 )
      return 0;

   for( int position = 1; position <= popUp->itemCount; ++position )
   {
      if( popUp->items[ position - 1 ]->shortcut == key )
         return position;
   }

   return 0;
}

xBool PopUpSelect( PopUpMenu *popUp, int position )
{
   if( !popUp )
      return F;

   if( position != 0 && popupSelectable( popUp, position, 1 ) != position )
      return F;

   popUp->current = position;

   return T;
}

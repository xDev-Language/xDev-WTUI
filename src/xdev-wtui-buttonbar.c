#include "xdev-wtui-classes-internal.h"
#include "xdev-inkey.h"

#define BUTTONBAR_COLOR "N/BG,N/W,W/N,W+/N,N+/BG"

static const int buttonbarParts[ 5 ] = { 5, 2, 1, 2, 4 };

void ButtonBarFree( ButtonBar *buttonBar )
{
   if( !buttonBar )
      return;

   for( int i = 0; i < buttonBar->itemCount; ++i )
      MenuItemFree( buttonBar->items[ i ] );

   xfree( buttonBar->items );
   xfree( buttonBar->colorSpec );
   xfree( buttonBar );
}

ButtonBar *ButtonBarNew( const ButtonBarInstance *instance )
{
   static const ButtonBarInstance standard;
   ButtonBar                     *buttonBar = xgrabz( sizeof( ButtonBar ) );

   if( !instance )
      instance = &standard;

   buttonBar->colorSpec =
      IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( BUTTONBAR_COLOR, buttonbarParts, 5 ) );
   buttonBar->cargo = instance->cargo;

   return buttonBar;
}

static xBool buttonbarSelectable( const ButtonBar *buttonBar, int position )
{
   const MenuItem *item;

   if( position < 1 || position > buttonBar->itemCount )
      return F;

   item = buttonBar->items[ position - 1 ];

   return item->enabled && strcmp( item->caption, MENU_SEPARATOR ) != 0;
}

void *ButtonBarGetCargo( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->cargo : NULL;
}

const char *ButtonBarGetColorSpec( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->colorSpec : NULL;
}

int ButtonBarGetCurrent( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->current : 0;
}

int ButtonBarGetItemCount( const ButtonBar *buttonBar )
{
   return buttonBar ? buttonBar->itemCount : 0;
}

xBool ButtonBarSetCargo( ButtonBar *buttonBar, void *cargo )
{
   if( !buttonBar )
      return F;

   buttonBar->cargo = cargo;

   return T;
}

xBool ButtonBarSetColorSpec( ButtonBar *buttonBar, const char *colorSpec )
{
   if( !buttonBar )
      return F;

   if( colorSpec )
      classesText( &buttonBar->colorSpec, colorSpec, NULL );
   else
   {
      xfree( buttonBar->colorSpec );
      buttonBar->colorSpec = classesDefaultColor( BUTTONBAR_COLOR, buttonbarParts, 5 );
   }

   return T;
}

xBool ButtonBarAddItem( ButtonBar *buttonBar, MenuItem *item )
{
   if( !buttonBar || !item || item->popUp )
      return F;

   if( buttonBar->itemCount >= buttonBar->capacity )
   {
      buttonBar->capacity += 8;
      buttonBar->items = xrealloc( buttonBar->items, ( size_t )buttonBar->capacity * sizeof( MenuItem * ) );
   }

   buttonBar->items[ buttonBar->itemCount++ ] = item;

   return T;
}

MenuItem *ButtonBarGetItem( const ButtonBar *buttonBar, int position )
{
   if( !buttonBar || position < 1 || position > buttonBar->itemCount )
      return NULL;

   return buttonBar->items[ position - 1 ];
}

static int buttonbarWidth( int count, int total, int position )
{
   return total / count + IIF( position <= total % count, 1, 0 );
}

static int buttonbarColumn( int count, int total, int position )
{
   int extra = total % count;

   return ( position - 1 ) * ( total / count ) + IIF( position - 1 < extra, position - 1, extra );
}

static void buttonbarLabel( int key, char *label, size_t size )
{
   if( key == K_F1 )
      snprintf( label, size, "F1" );
   else if( key <= K_F2 && key >= K_F10 )
      snprintf( label, size, "F%d", 1 - key );
   else if( key == K_F11 || key == K_F12 )
      snprintf( label, size, "F%d", IIF( key == K_F11, 11, 12 ) );
   else if( key >= K_CTRL_A && key <= K_CTRL_Z )
      snprintf( label, size, "^%c", 'A' + key - K_CTRL_A );
   else
      *label = 0;
}

static void buttonbarButton( const ButtonBar *buttonBar, int position, int row, int col, int width )
{
   const MenuItem *item = buttonBar->items[ position - 1 ];
   char            color[ CLRSTR_LEN ];
   char            labelColor[ CLRSTR_LEN ];
   char            label[ 8 ];
   int             length;
   char           *text;

   if( strcmp( item->caption, MENU_SEPARATOR ) == 0 )
   {
      text = classesFit( "", F, width );
      classesWrite( row, col, text, classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) ) );
      xfree( text );
      return;
   }

   if( !item->enabled )
   {
      classesColor( buttonBar->colorSpec, 5, color, sizeof( color ) );
      snprintf( labelColor, sizeof( labelColor ), "%s", color );
   }
   else if( position == buttonBar->current )
   {
      classesColor( buttonBar->colorSpec, 2, color, sizeof( color ) );
      classesColor( buttonBar->colorSpec, 4, labelColor, sizeof( labelColor ) );
   }
   else
   {
      classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) );
      classesColor( buttonBar->colorSpec, 3, labelColor, sizeof( labelColor ) );
   }

   buttonbarLabel( item->shortcut, label, sizeof( label ) );
   length          = IIF( ( int )strlen( label ) < width, ( int )strlen( label ), width );
   label[ length ] = 0;
   if( length > 0 )
      classesWrite( row, col, label, labelColor );

   if( width > length )
   {
      text = classesFit( item->caption, T, width - length );
      classesWrite( row, col + length, text, color );
      xfree( text );
   }
}

xBool ButtonBarDisplay( ButtonBar *buttonBar )
{
   int row   = MaxRow();
   int total = MaxCol() + 1;

   if( !buttonBar )
      return F;

   DispBegin();
   if( buttonBar->itemCount == 0 )
   {
      char  color[ CLRSTR_LEN ];
      char *text = classesFit( "", F, total );

      classesWrite( row, 0, text, classesColor( buttonBar->colorSpec, 1, color, sizeof( color ) ) );
      xfree( text );
   }

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      int width = buttonbarWidth( buttonBar->itemCount, total, position );

      if( width > 0 )
         buttonbarButton( buttonBar, position, row, buttonbarColumn( buttonBar->itemCount, total, position ), width );
   }

   DispEnd();

   return T;
}

int ButtonBarHitTest( const ButtonBar *buttonBar, int row, int col )
{
   int total = MaxCol() + 1;

   if( !buttonBar || buttonBar->itemCount == 0 || row != MaxRow() || col < 0 || col >= total )
      return HTNOWHERE;

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      int start = buttonbarColumn( buttonBar->itemCount, total, position );

      if( col >= start && col < start + buttonbarWidth( buttonBar->itemCount, total, position ) )
         return position;
   }

   return HTNOWHERE;
}

static void buttonbarRun( const ButtonBar *buttonBar, int position, int *id )
{
   MenuItem *item   = buttonBar->items[ position - 1 ];
   int       itemId = item->id;

   if( item->block )
      item->block( item );

   if( id )
      *id = itemId;
}

static int buttonbarHover( ButtonBar *buttonBar, xBool draw )
{
   int hit     = ButtonBarHitTest( buttonBar, MRow(), MCol() );
   int current = IIF( hit != HTNOWHERE && buttonbarSelectable( buttonBar, hit ), hit, 0 );

   if( current != buttonBar->current || draw )
   {
      buttonBar->current = current;
      ButtonBarDisplay( buttonBar );
   }

   return hit;
}

int ButtonBarGetShortct( const ButtonBar *buttonBar, int key )
{
   if( !buttonBar || key == 0 )
      return 0;

   for( int position = 1; position <= buttonBar->itemCount; ++position )
   {
      if( buttonBar->items[ position - 1 ]->shortcut == key && buttonbarSelectable( buttonBar, position ) )
         return position;
   }

   return 0;
}

xBool ButtonBarApplyKey( ButtonBar *buttonBar, int key, int *id )
{
   int position;
   int hit;

   if( id )
      *id = 0;

   if( !buttonBar )
      return F;

   switch( key )
   {
   case K_RESIZE:
      buttonBar->pressed = 0;
      buttonbarHover( buttonBar, T );
      return F;

   case K_MOUSEMOVE:
      return buttonbarHover( buttonBar, F ) != HTNOWHERE;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      hit                = buttonbarHover( buttonBar, F );
      buttonBar->pressed = buttonBar->current;
      return hit != HTNOWHERE;

   case K_LBUTTONUP:
      position           = buttonBar->pressed;
      buttonBar->pressed = 0;
      hit                = buttonbarHover( buttonBar, F );
      if( position != 0 && position == buttonBar->current )
         buttonbarRun( buttonBar, position, id );

      return hit != HTNOWHERE;

   default:
      if( ( position = ButtonBarGetShortct( buttonBar, key ) ) == 0 )
         return F;

      buttonbarRun( buttonBar, position, id );
      return T;
   }
}

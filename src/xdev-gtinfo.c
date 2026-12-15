#include "xdev-core.h"

#include <string.h>

void wtuiInfo( int type, ITEM *newValue, ITEM *newValue2 )
{
   ITEM result = ITEM_NIL_INIT;

   wtuiStart();
   gtInfo( type, newValue, newValue2, &result );
   ItemClear( &result );
}

void wtuiInfoL( int type, xBool on )
{
   ITEM value = ITEM_NIL_INIT;

   ItemPutL( &value, on );
   wtuiInfo( type, &value, NULL );
}

void wtuiInfoNI( int type, int number )
{
   ITEM value = ITEM_NIL_INIT;

   ItemPutNI( &value, number );
   wtuiInfo( type, &value, NULL );
}

void wtuiInfoC( int type, const char *text )
{
   ITEM value = ITEM_NIL_INIT;

   ItemPutC( &value, text );
   wtuiInfo( type, &value, NULL );
   ItemClear( &value );
}

void wtuiInfoND( int type, double number )
{
   ITEM value = ITEM_NIL_INIT;

   ItemPutND( &value, number );
   wtuiInfo( type, &value, NULL );
}

void wtuiInfoPair( int type, int first, int second )
{
   ITEM value = ITEM_NIL_INIT;

   ArrayNew( &value, 2 );
   ArraySetNI( &value, 1, first );
   ArraySetNI( &value, 2, second );
   wtuiInfo( type, &value, NULL );
   ItemClear( &value );
}

xBool wtuiInfoGetL( int type )
{
   ITEM  result = ITEM_NIL_INIT;
   xBool value;

   wtuiStart();
   gtInfo( type, NULL, NULL, &result );
   value = IIF( ItemGetL( &result ), T, F );
   ItemClear( &result );

   return value;
}

int wtuiInfoGetNI( int type )
{
   ITEM result = ITEM_NIL_INIT;
   int  value;

   wtuiStart();
   gtInfo( type, NULL, NULL, &result );
   value = ItemGetNI( &result );
   ItemClear( &result );

   return value;
}

double wtuiInfoGetND( int type )
{
   ITEM   result = ITEM_NIL_INIT;
   double value;

   wtuiStart();
   gtInfo( type, NULL, NULL, &result );
   value = ItemGetND( &result );
   ItemClear( &result );

   return value;
}

const char *wtuiInfoGetC( int type, ITEM *newValue, char **text )
{
   ITEM result = ITEM_NIL_INIT;

   wtuiStart();
   gtInfo( type, newValue, NULL, &result );
   xfree( *text );
   *text = ( char * )xgrab( ItemGetCLen( &result ) + 1 );
   memcpy( *text, ItemGetCPtr( &result ), ItemGetCLen( &result ) );
   ( *text )[ ItemGetCLen( &result ) ] = '\0';
   ItemClear( &result );

   return *text;
}

void wtuiInfoGetPair( int type, int *first, int *second )
{
   ITEM result = ITEM_NIL_INIT;

   wtuiStart();
   gtInfo( type, NULL, NULL, &result );
   *first  = ArrayGetNI( &result, 1 );
   *second = ArrayGetNI( &result, 2 );
   ItemClear( &result );
}

xBool wtuiInfoGetBit( int type, int bit )
{
   return IIF( wtuiInfoGetNI( type ) & bit, T, F );
}

void wtuiInfoBit( int type, int bit, xBool on )
{
   int bits = wtuiInfoGetNI( type );

   wtuiInfoNI( type, IIF( on, bits | bit, bits & ~bit ) );
}

xBool GtDispImage( const char *file, int left, int top, int right, int bottom )
{
   ITEM  image  = ITEM_NIL_INIT;
   ITEM  area   = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool shown;

   ItemPutC( &image, IIF( file, file, "" ) );
   if( left != NIL && top != NIL )
   {
      ArrayNew( &area, IIF( right != NIL && bottom != NIL, 4, 2 ) );
      ArraySetNI( &area, 1, left );
      ArraySetNI( &area, 2, top );
      ArraySetNI( &area, 3, right );
      ArraySetNI( &area, 4, bottom );
   }

   wtuiStart();
   gtInfo( GT_DISPIMAGE, &image, &area, &result );
   shown = IIF( ItemGetL( &result ), T, F );

   ItemClear( &result );
   ItemClear( &area );
   ItemClear( &image );

   return shown;
}

xBool GtFileDialog( ITEM *options, ITEM *result )
{
   wtuiStart();
   gtInfo( GT_FILEDIALOG, options, NULL, result );

   return IIF( ItemGetL( ArrayGetItemPtr( result, 1 ) ), T, F );
}

const char *GtGetClipboard( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_CLIPBOARDDATA, NULL, &text );
}

int GtGetCloseMode( void )
{
   return wtuiInfoGetNI( GT_CLOSEMODE );
}

double GtGetContentScale( void )
{
   return wtuiInfoGetND( GT_CONTENTSCALE );
}

int GtGetCursorBlinkRate( void )
{
   return wtuiInfoGetNI( GT_CURSORBLINKRATE );
}

int GtGetDesktopCols( void )
{
   return wtuiInfoGetNI( GT_DESKTOPCOLS );
}

int GtGetDesktopDepth( void )
{
   return wtuiInfoGetNI( GT_DESKTOPDEPTH );
}

int GtGetDesktopHeight( void )
{
   return wtuiInfoGetNI( GT_DESKTOPHEIGHT );
}

int GtGetDesktopRows( void )
{
   return wtuiInfoGetNI( GT_DESKTOPROWS );
}

int GtGetDesktopWidth( void )
{
   return wtuiInfoGetNI( GT_DESKTOPWIDTH );
}

double GtGetDisplayScale( void )
{
   return wtuiInfoGetND( GT_DISPLAYSCALE );
}

const char *GtGetFontName( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_FONTNAME, NULL, &text );
}

int GtGetFontSize( void )
{
   return wtuiInfoGetNI( GT_FONTSIZE );
}

int GtGetFontWidth( void )
{
   return wtuiInfoGetNI( GT_FONTWIDTH );
}

int GtGetLogicalHeight( void )
{
   return wtuiInfoGetNI( GT_LOGICALHEIGHT );
}

int GtGetLogicalWidth( void )
{
   return wtuiInfoGetNI( GT_LOGICALWIDTH );
}

void GtGetMouseXY( int *x, int *y )
{
   wtuiInfoGetPair( GT_MOUSEPOS_XY, x, y );
}

int GtGetOutputHeight( void )
{
   return wtuiInfoGetNI( GT_OUTPUTHEIGHT );
}

int GtGetOutputWidth( void )
{
   return wtuiInfoGetNI( GT_OUTPUTWIDTH );
}

int GtGetPalette( int index )
{
   ITEM color  = ITEM_NIL_INIT;
   ITEM result = ITEM_NIL_INIT;
   int  rgb;

   ItemPutNI( &color, index );
   wtuiStart();
   gtInfo( GT_PALETTE, &color, NULL, &result );
   rgb = ItemGetNI( &result );
   ItemClear( &result );

   return rgb;
}

double GtGetPixelDensity( void )
{
   return wtuiInfoGetND( GT_PIXELDENSITY );
}

const char *GtGetRendererName( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_RENDERERNAME, NULL, &text );
}

int GtGetScreenDepth( void )
{
   return wtuiInfoGetNI( GT_SCREENDEPTH );
}

int GtGetScreenHeight( void )
{
   return wtuiInfoGetNI( GT_SCREENHEIGHT );
}

int GtGetScreenWidth( void )
{
   return wtuiInfoGetNI( GT_SCREENWIDTH );
}

const char *GtGetSystemTheme( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_SYSTEMTHEME, NULL, &text );
}

const char *GtGetTitle( void )
{
   static char *text = NULL;

   return wtuiInfoGetC( GT_WINTITLE, NULL, &text );
}

const char *GtGetVersion( xBool full )
{
   static char *text = NULL;
   ITEM         type = ITEM_NIL_INIT;

   ItemPutNI( &type, full != 0 );

   return wtuiInfoGetC( GT_VERSION, &type, &text );
}

int GtGetViewMaxHeight( void )
{
   return wtuiInfoGetNI( GT_VIEWMAXHEIGHT );
}

int GtGetViewMaxWidth( void )
{
   return wtuiInfoGetNI( GT_VIEWMAXWIDTH );
}

int GtGetViewportHeight( void )
{
   return wtuiInfoGetNI( GT_VIEWPORTHEIGHT );
}

int GtGetViewportWidth( void )
{
   return wtuiInfoGetNI( GT_VIEWPORTWIDTH );
}

void *GtGetWindowHandle( void )
{
   ITEM  result = ITEM_NIL_INIT;
   void *handle;

   wtuiStart();
   gtInfo( GT_WINHANDLE, NULL, NULL, &result );
   handle = IIF( IS_NUMERIC( &result ), ( void * )( intptr_t )ItemGetNInt( &result ), ItemGetPtr( &result ) );
   ItemClear( &result );

   return handle;
}

int GtGetWindowHeight( void )
{
   return wtuiInfoGetNI( GT_WINDOWHEIGHT );
}

double GtGetWindowOpacity( void )
{
   return wtuiInfoGetND( GT_WINDOWOPACITY );
}

void GtGetWindowPos( int *x, int *y )
{
   wtuiInfoGetPair( GT_SETPOS_XY, x, y );
}

int GtGetWindowWidth( void )
{
   return wtuiInfoGetNI( GT_WINDOWWIDTH );
}

xBool GtIsAlertMsgBox( void )
{
   return wtuiInfoGetL( GT_MSGBOX );
}

xBool GtIsAlt( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_ALT );
}

xBool GtIsAltEnter( void )
{
   return wtuiInfoGetL( GT_ALTENTER );
}

xBool GtIsAltScreen( void )
{
   return wtuiInfoGetL( GT_ALTSCREEN );
}

xBool GtIsAlwaysOnTop( void )
{
   return wtuiInfoGetL( GT_WINDOWALWAYSONTOP );
}

xBool GtIsBordered( void )
{
   return wtuiInfoGetL( GT_WINDOWBORDERED );
}

xBool GtIsCapsLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_CAPSLOCK );
}

xBool GtIsCtrl( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_CTRL );
}

xBool GtIsFontBold( void )
{
   return IIF( wtuiInfoGetNI( GT_FONTWEIGHT ) == GT_FONTW_BOLD, T, F );
}

xBool GtIsFontClearBackground( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_CLRBKG );
}

xBool GtIsFontDrawBox( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_DRAWBOX );
}

xBool GtIsFontFixMetric( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_FIXMETRIC );
}

xBool GtIsFontNoStretch( void )
{
   return wtuiInfoGetBit( GT_FONTATTRIBUTE, GT_FONTA_NOSTRETCH );
}

xBool GtIsFontSmooth( void )
{
   return IIF( wtuiInfoGetNI( GT_FONTQUALITY ) == GT_FONTQ_HIGH, T, F );
}

xBool GtIsFullScreen( void )
{
   return wtuiInfoGetL( GT_ISFULLSCREEN );
}

xBool GtIsGraphic( void )
{
   return wtuiInfoGetL( GT_ISGRAPHIC );
}

xBool GtIsInsert( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_INSERT );
}

xBool GtIsMaximized( void )
{
   return wtuiInfoGetL( GT_MAXIMIZED );
}

xBool GtIsMinimized( void )
{
   return wtuiInfoGetL( GT_MINIMIZED );
}

xBool GtIsMouse( void )
{
   return wtuiInfoGetL( GT_MOUSESTATUS );
}

xBool GtIsNumLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_NUMLOCK );
}

xBool GtIsResizable( void )
{
   return wtuiInfoGetL( GT_RESIZABLE );
}

xBool GtIsResizeFont( void )
{
   return wtuiInfoGetL( GT_RESIZEFONT );
}

xBool GtIsResizeStep( void )
{
   return wtuiInfoGetL( GT_RESIZESTEP );
}

xBool GtIsScrollLock( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_SCROLOCK );
}

xBool GtIsSelectCopy( void )
{
   return wtuiInfoGetL( GT_SELECTCOPY );
}

xBool GtIsShift( void )
{
   return wtuiInfoGetBit( GT_KBDSHIFTS, GT_KBD_SHIFT );
}

xBool GtIsStdErrConsole( void )
{
   return wtuiInfoGetL( GT_STDERRCON );
}

xBool GtIsStdOutConsole( void )
{
   return wtuiInfoGetL( GT_STDOUTCON );
}

int GtMsgBox( const char *title, const char *text, const char *buttons[] )
{
   ITEM message = ITEM_NIL_INIT;
   ITEM list    = ITEM_NIL_INIT;
   ITEM value   = ITEM_NIL_INIT;
   ITEM result  = ITEM_NIL_INIT;
   int  choice;

   ArrayNew( &message, 2 );
   ItemPutC( ArrayGetItemPtr( &message, 1 ), IIF( title, title, "" ) );
   ItemPutC( ArrayGetItemPtr( &message, 2 ), IIF( text, text, "" ) );

   for( int i = 0; buttons && buttons[ i ]; ++i )
   {
      if( i == 0 )
         ArrayNew( &list, 0 );

      ItemPutC( &value, buttons[ i ] );
      ArrayAdd( &list, &value );
   }

   wtuiStart();
   gtInfo( GT_MSGBOX, &message, IIF( IS_ARRAY( &list ), &list, NULL ), &result );
   choice = ItemGetNI( &result );

   ItemClear( &result );
   ItemClear( &value );
   ItemClear( &list );
   ItemClear( &message );

   return choice;
}

xBool GtOpenUrl( const char *url )
{
   ITEM  value  = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool opened;

   ItemPutC( &value, IIF( url, url, "" ) );
   wtuiStart();
   gtInfo( GT_OPENURL, &value, NULL, &result );
   opened = IIF( ItemGetL( &result ), T, F );
   ItemClear( &result );
   ItemClear( &value );

   return opened;
}

xBool GtPasteClipboard( void )
{
   return wtuiInfoGetL( GT_CLIPBOARDPASTE );
}

xBool GtPlaySound( const char *file )
{
   ITEM  value  = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool started;

   ItemPutC( &value, IIF( file, file, "" ) );
   wtuiStart();
   gtInfo( GT_SOUND, &value, NULL, &result );
   started = IIF( ItemGetL( &result ), T, F );
   ItemClear( &result );
   ItemClear( &value );

   return started;
}

void GtSetAlertMsgBox( xBool on )
{
   wtuiInfoL( GT_MSGBOX, on );
}

void GtSetAltEnter( xBool on )
{
   wtuiInfoL( GT_ALTENTER, on );
}

void GtSetAltScreen( xBool on )
{
   wtuiInfoL( GT_ALTSCREEN, on );
}

void GtSetAlwaysOnTop( xBool on )
{
   wtuiInfoL( GT_WINDOWALWAYSONTOP, on );
}

void GtSetBordered( xBool on )
{
   wtuiInfoL( GT_WINDOWBORDERED, on );
}

void GtSetCapsLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_CAPSLOCK, on );
}

void GtSetClipboard( const char *text )
{
   wtuiInfoC( GT_CLIPBOARDDATA, IIF( text, text, "" ) );
}

void GtSetCloseMode( int mode )
{
   wtuiInfoNI( GT_CLOSEMODE, mode );
}

void GtSetCursorBlinkRate( int rate )
{
   wtuiInfoNI( GT_CURSORBLINKRATE, rate );
}

void GtSetFont( const char *name, int height, int width )
{
   if( name && *name )
      wtuiInfoC( GT_FONTNAME, name );

   if( width > 0 )
      wtuiInfoNI( GT_FONTWIDTH, width );

   if( height > 0 )
      wtuiInfoNI( GT_FONTSIZE, height );
   else if( ( name && *name ) || width > 0 )
      wtuiInfoNI( GT_FONTSIZE, wtuiInfoGetNI( GT_FONTSIZE ) );
}

void GtSetFontBold( xBool on )
{
   wtuiInfoNI( GT_FONTWEIGHT, IIF( on, GT_FONTW_BOLD, GT_FONTW_NORMAL ) );
   wtuiInfoNI( GT_FONTSIZE, wtuiInfoGetNI( GT_FONTSIZE ) );
}

void GtSetFontClearBackground( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_CLRBKG, on );
}

void GtSetFontDrawBox( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_DRAWBOX, on );
}

void GtSetFontFixMetric( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_FIXMETRIC, on );
}

void GtSetFontNoStretch( xBool on )
{
   wtuiInfoBit( GT_FONTATTRIBUTE, GT_FONTA_NOSTRETCH, on );
}

void GtSetFontSmooth( xBool on )
{
   wtuiInfoNI( GT_FONTQUALITY, IIF( on, GT_FONTQ_HIGH, GT_FONTQ_DRAFT ) );
   wtuiInfoNI( GT_FONTSIZE, wtuiInfoGetNI( GT_FONTSIZE ) );
}

void GtSetFullScreen( xBool on )
{
   wtuiInfoL( GT_ISFULLSCREEN, on );
}

xBool GtSetGlyph( int code, int width, int height, const char *picture )
{
   wtuiStart();

   return IIF( gtGlyphSet( code, width, height, picture ), T, F );
}

void GtSetIcon( const char *file )
{
   if( file )
      wtuiInfoC( GT_ICONFILE, file );
}

void GtSetIconResource( const char *name )
{
   if( name )
      wtuiInfoC( GT_ICONRES, name );
}

void GtSetInsert( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_INSERT, on );
}

void GtSetMaximized( xBool on )
{
   wtuiInfoL( GT_MAXIMIZED, on );
}

void GtSetMinimized( xBool on )
{
   wtuiInfoL( GT_MINIMIZED, on );
}

void GtSetMouse( xBool on )
{
   wtuiInfoL( GT_MOUSESTATUS, on );
}

void GtSetNumLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_NUMLOCK, on );
}

void GtSetPalette( int index, int rgb )
{
   ITEM color = ITEM_NIL_INIT;
   ITEM value = ITEM_NIL_INIT;

   ItemPutNI( &color, index );
   ItemPutNI( &value, rgb );
   wtuiInfo( GT_PALETTE, &color, &value );
}

void GtSetResizable( xBool on )
{
   wtuiInfoL( GT_RESIZABLE, on );
}

void GtSetResizeFont( xBool on )
{
   wtuiInfoL( GT_RESIZEFONT, on );
}

void GtSetResizeStep( xBool on )
{
   wtuiInfoL( GT_RESIZESTEP, on );
}

void GtSetScreenSize( int width, int height )
{
   wtuiInfoPair( GT_SCREENSIZE, width, height );
}

void GtSetScrollLock( xBool on )
{
   wtuiInfoBit( GT_KBDSHIFTS, GT_KBD_SCROLOCK, on );
}

void GtSetSelectCopy( xBool on )
{
   wtuiInfoL( GT_SELECTCOPY, on );
}

void GtSetStdErrConsole( xBool on )
{
   wtuiInfoL( GT_STDERRCON, on );
}

void GtSetStdOutConsole( xBool on )
{
   wtuiInfoL( GT_STDOUTCON, on );
}

void GtSetTitle( const char *title )
{
   wtuiInfoC( GT_WINTITLE, IIF( title, title, "" ) );
}

void GtSetWindowOpacity( double opacity )
{
   wtuiInfoND( GT_WINDOWOPACITY, opacity );
}

void GtSetWindowPos( int x, int y )
{
   wtuiInfoPair( GT_SETPOS_XY, x, y );
}

xBool GtSysMenuAdd( int key, const char *caption )
{
   ITEM  value  = ITEM_NIL_INIT;
   ITEM  text   = ITEM_NIL_INIT;
   ITEM  result = ITEM_NIL_INIT;
   xBool done;

   ItemPutNI( &value, key );
   if( caption )
      ItemPutC( &text, caption );

   wtuiStart();
   gtInfo( GT_SYSMENUADD, &value, &text, &result );
   done = IIF( ItemGetL( &result ), T, F );

   ItemClear( &result );
   ItemClear( &text );

   return done;
}

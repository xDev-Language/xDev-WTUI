#include "xdev-core.h"
#include "xdev-screen.h"

int wtuiColorEnter( const char *color, unsigned char *colors, uint32_t *rgb )
{
   int extended = gtGetColorRGB( &rgb[ 0 ], &rgb[ 1 ] ) == 0;

   gtGetColorStr( colors );
   gtSetColorStr( ( unsigned char * )color );

   return extended;
}

void wtuiColorLeave( unsigned char *colors, const uint32_t *rgb, int extended )
{
   gtRestoreColorStr( colors );

   if( extended )
      gtSetColorRGB( rgb[ 0 ], rgb[ 1 ] );
}

int Col( void )
{
   unsigned short row = 0, col = 0;

   wtuiStart();
   gtGetPos( &row, &col );

   return col;
}

void ColorSelect( int index )
{
   wtuiStart();

   if( index >= 0 )
      gtColorSelect( ( unsigned short )index );
}

void DevPos( int row, int col )
{
   SetPos( row, col );
}

void DispBegin( void )
{
   wtuiStart();
   gtDispBegin();
}

void DispBox( int top, int left, int bottom, int right, const char *frame, const char *color )
{
   unsigned char colors[ CLRSTR_LEN ];
   uint32_t      rgb[ 2 ];
   int           extended = 0;

   wtuiStart();
   if( color )
      extended = wtuiColorEnter( color, colors, rgb );

   if( frame )
      gtBox( top, left, bottom, right, ( unsigned char * )frame );
   else
      gtBoxS( top, left, bottom, right );

   if( color )
      wtuiColorLeave( colors, rgb, extended );
}

int DispCount( void )
{
   wtuiStart();

   return gtDispCount();
}

void DispEnd( void )
{
   wtuiStart();
   gtDispEnd();
}

void DispOut( const char *text, const char *color )
{
   unsigned char colors[ CLRSTR_LEN ];
   uint32_t      rgb[ 2 ];
   int           extended = 0;
   size_t        length   = IIF( text, strlen( text ), 0 );

   wtuiStart();
   if( color )
      extended = wtuiColorEnter( color, colors, rgb );

   gtWrite( ( unsigned char * )IIF( text, text, "" ), ( unsigned short )IIF( length > USHRT_MAX, USHRT_MAX, length ) );

   if( color )
      wtuiColorLeave( colors, rgb, extended );
}

xBool IsColor( void )
{
   wtuiStart();

   return IIF( gtIsColor(), T, F );
}

xBool IsColour( void )
{
   return IsColor();
}

int MaxCol( void )
{
   wtuiStart();

   return gtMaxCol();
}

int MaxRow( void )
{
   wtuiStart();

   return gtMaxRow();
}

void NoSnow( xBool toggle )
{
   wtuiStart();
   gtSetSnowFlag( toggle );
}

void RestScreen( int top, int left, int bottom, int right, const char *screen )
{
   unsigned short rect[ 4 ];

   wtuiStart();
   if( !screen )
      return;

   wtuiRange( top, left, bottom, right, rect, 1 );
   gtRest( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], ( void * )screen );
}

int Row( void )
{
   unsigned short row = 0, col = 0;

   wtuiStart();
   gtGetPos( &row, &col );

   return row;
}

char *SaveScreen( int top, int left, int bottom, int right )
{
   unsigned short rect[ 4 ];
   size_t         size = 0;
   char          *buffer;

   wtuiStart();
   wtuiRange( top, left, bottom, right, rect, 1 );
   gtRectSize( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], &size );
   buffer = ( char * )xgrab( size + 1 );
   gtSave( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ], buffer );
   buffer[ size ] = '\0';

   return buffer;
}

xBool SetBlink( int toggle )
{
   int old = 0;

   wtuiStart();
   gtGetBlink( &old );
   if( toggle != NIL )
      gtSetBlink( toggle != 0 );

   return IIF( old, T, F );
}

const char *SetColor( const char *color )
{
   static char old[ CLRSTR_LEN ];
   static char now[ CLRSTR_LEN ];
   char       *next;

   wtuiStart();
   if( !color )
   {
      gtGetColorStr( ( unsigned char * )now );
      return now;
   }

   next = xstrdup( color );
   gtGetColorStr( ( unsigned char * )old );
   gtSetColorStr( ( unsigned char * )next );
   xfree( next );

   return old;
}

int SetCursor( int shape )
{
   unsigned short old = SC_NONE;

   wtuiStart();
   gtGetCursor( &old );
   if( shape >= SC_NONE && shape <= SC_SPECIAL2 )
      gtSetCursor( ( unsigned short )shape );

   return old;
}

xBool SetMode( int rows, int cols )
{
   unsigned short height = 0, width = 0;

   wtuiStart();
   gtScrDim( &height, &width );
   if( rows != NIL )
   {
      if( rows < 1 || rows > USHRT_MAX )
         return F;

      height = ( unsigned short )rows;
   }

   if( cols != NIL )
   {
      if( cols < 1 || cols > USHRT_MAX )
         return F;

      width = ( unsigned short )cols;
   }

   return IIF( gtSetMode( height, width ) == 0, T, F );
}

void SetPos( int row, int col )
{
   wtuiStart();
   row = IIF( row < 0, 0, MIN( row, USHRT_MAX ) );
   col = IIF( col < 0, 0, MIN( col, USHRT_MAX ) );
   gtSetPos( ( unsigned short )row, ( unsigned short )col );
}

int wtuiPointer = 1;

const char *FkLabel( int key )
{
   static char label[ 4 ];

   if( key <= 0 || key > 40 )
      return "";

   snprintf( label, sizeof( label ), "F%d", key );

   return label;
}

int FkMax( void )
{
   return 40;
}

int GtKeyVal( int key )
{
   if( !INKEY_ISEXT( key ) || INKEY_ISMOUSEPOS( key ) )
      return inkeyKeyStd( key );

   return INKEY_VALUE( key );
}

int MCol( void )
{
   wtuiStart();

   return mouseCol();
}

int MDblClk( int speed )
{
   wtuiStart();
   if( speed != NIL && speed > 0 )
      return mouseSetDoubleClickSpeed( speed );

   return mouseGetDoubleClickSpeed();
}

void MHide( void )
{
   wtuiStart();
   wtuiPointer = 0;
   mouseSetCursor( 0 );
}

xBool MLeftDown( void )
{
   wtuiStart();

   return IIF( mouseButtonState( 0 ), T, F );
}

xBool MPresent( void )
{
   wtuiStart();

   return IIF( mouseIsPresent(), T, F );
}

void MRestState( const MouseSaveState *state )
{
   wtuiStart();
   mouseSetBounds( state->region.top, state->region.left, state->region.bottom, state->region.right );
   wtuiPointer = IIF( state->visible, 1, 0 );
   mouseSetCursor( wtuiPointer );
   mouseSetPos( state->row, state->col );
}

xBool MRightDown( void )
{
   wtuiStart();

   return IIF( mouseButtonState( 1 ), T, F );
}

int MRow( void )
{
   wtuiStart();

   return mouseRow();
}

void MSaveState( MouseSaveState *state )
{
   wtuiStart();
   mouseGetPos( &state->row, &state->col );
   state->visible = IIF( wtuiPointer, T, F );
   mouseKeptBounds( &state->region.top, &state->region.left, &state->region.bottom, &state->region.right );
}

void MSetBounds( int top, int left, int bottom, int right )
{
   wtuiStart();
   mouseSetBounds( top, left, bottom, right );
}

static int mouseClipType = LLM_COOR_TEXT;

static void mouseCell( int *width, int *height )
{
   *width  = GtGetFontWidth();
   *height = GtGetFontSize();
   if( *width <= 0 )
      *width = 8;

   if( *height <= 0 )
      *height = 16;
}

MouseClip MSetClip( int top, int left, int bottom, int right, int mode )
{
   MouseClip old;
   int       width;
   int       height;

   wtuiStart();
   mouseCell( &width, &height );
   mouseGetBounds( &old.top, &old.left, &old.bottom, &old.right );
   old.x1       = old.left * width;
   old.y1       = old.top * height;
   old.x2       = ( old.right + 1 ) * width - 1;
   old.y2       = ( old.bottom + 1 ) * height - 1;
   old.coorType = mouseClipType;

   if( mode == LLM_COOR_GRAPH )
   {
      int x1 = top;
      int y1 = left;
      int x2 = bottom;
      int y2 = right;

      top    = IIF( y1 == NIL, NIL, y1 / height );
      left   = IIF( x1 == NIL, NIL, x1 / width );
      bottom = IIF( y2 == NIL, NIL, y2 / height );
      right  = IIF( x2 == NIL, NIL, x2 / width );
   }

   mouseSetBounds( top, left, bottom, right );
   mouseClipType = IIF( mode == LLM_COOR_GRAPH, LLM_COOR_GRAPH, LLM_COOR_TEXT );

   return old;
}

xBool MSetCursor( int visible )
{
   int old = wtuiPointer;

   wtuiStart();
   if( visible != NIL )
   {
      wtuiPointer = visible != 0;
      mouseSetCursor( wtuiPointer );
   }

   return IIF( old, T, F );
}

void MSetPos( int row, int col )
{
   wtuiStart();
   mouseSetPos( row, col );
}

void MShow( void )
{
   wtuiStart();
   wtuiPointer = 1;
   mouseSetCursor( 1 );
}

xBool MState( MouseState *state )
{
   int width;
   int height;

   wtuiStart();
   memset( state, 0, sizeof( *state ) );
   if( !mouseIsPresent() )
      return F;

   inkeyPoll();
   mouseCell( &width, &height );
   mouseGetPos( &state->row, &state->col );
   state->x       = state->col * width;
   state->y       = state->row * height;
   state->left    = IIF( mouseButtonState( 0 ), LLM_BUTTON_DOWN, LLM_BUTTON_UP );
   state->right   = IIF( mouseButtonState( 1 ), LLM_BUTTON_DOWN, LLM_BUTTON_UP );
   state->visible = IIF( wtuiPointer, T, F );
   state->driver  = 0;
   state->shape   = LLM_CURSOR_ARROW;
   mouseTakeClicks( &state->clicksLeft, &state->clicksRight );

   return T;
}

xBool SetCancel( int toggle )
{
   int old = setCancel;

   if( toggle != NIL )
      setCancel = toggle != 0;

   return IIF( old, T, F );
}

static int wtuiGfx( int type, int top, int left, int bottom, int right, int color )
{
   wtuiStart();

   return gtGfxPrimitive( type, top, left, bottom, right, color );
}

void GDispBegin( void )
{
   wtuiGfx( GFX_ACQUIRESCREEN, 0, 0, 0, 0, 0 );
}

void GDispEnd( void )
{
   wtuiGfx( GFX_RELEASESCREEN, 0, 0, 0, 0, 0 );
}

int GDrawMode( int mode )
{
   return wtuiGfx( GFX_DRAWINGMODE, mode, 0, 0, 0, 0 );
}

void GEllipse( int y, int x, int radiusY, int radiusX, int color, xBool filled )
{
   wtuiGfx( IIF( filled, GFX_FILLEDELLIPSE, GFX_ELLIPSE ), y, x, radiusY, radiusX, color );
}

void GFloodFill( int y, int x, int color )
{
   wtuiGfx( GFX_FLOODFILL, y, x, color, 0, 0 );
}

void GGetClip( int *top, int *left, int *bottom, int *right )
{
   if( top )
      *top = wtuiGfx( GFX_CLIPTOP, 0, 0, 0, 0, 0 );
   if( left )
      *left = wtuiGfx( GFX_CLIPLEFT, 0, 0, 0, 0, 0 );
   if( bottom )
      *bottom = wtuiGfx( GFX_CLIPBOTTOM, 0, 0, 0, 0, 0 );
   if( right )
      *right = wtuiGfx( GFX_CLIPRIGHT, 0, 0, 0, 0, 0 );
}

int GGetPixel( int y, int x )
{
   return wtuiGfx( GFX_GETPIXEL, y, x, 0, 0, 0 );
}

void GLine( int top, int left, int bottom, int right, int color )
{
   wtuiGfx( GFX_LINE, top, left, bottom, right, color );
}

int GMakeColor( int red, int green, int blue )
{
   return wtuiGfx( GFX_MAKECOLOR, red, green, blue, 0, 0 );
}

void GPutPixel( int y, int x, int color )
{
   wtuiGfx( GFX_PUTPIXEL, y, x, color, 0, 0 );
}

void GRect( int top, int left, int bottom, int right, int color, xBool filled )
{
   wtuiGfx( IIF( filled, GFX_FILLEDRECT, GFX_RECT ), top, left, bottom, right, color );
}

void GSetClip( int top, int left, int bottom, int right )
{
   wtuiGfx( GFX_SETCLIP, top, left, bottom, right, 0 );
}

void GWriteAt( int top, int left, const char *text, int color, int size, int width )
{
   wtuiStart();
   gtGfxText( top, left, IIF( text, text, "" ), color, size, width );
}

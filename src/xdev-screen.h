#ifndef XDEV_SCREEN_H
#define XDEV_SCREEN_H

#ifndef XDEV_MOUSE_TYPES
   #define XDEV_MOUSE_TYPES

typedef struct
{
   int top;
   int left;
   int bottom;
   int right;
} MouseRegion;

typedef struct
{
   int         row;
   int         col;
   xBool       visible;
   MouseRegion region;
} MouseSaveState;

typedef struct
{
   int x1;
   int y1;
   int x2;
   int y2;
   int top;
   int left;
   int bottom;
   int right;
   int coorType;
} MouseClip;

typedef struct
{
   int   x;
   int   y;
   int   row;
   int   col;
   int   left;
   int   right;
   xBool visible;
   int   driver;
   int   shape;
   int   clicksLeft;
   int   clicksRight;
} MouseState;

#endif

int         Col( void );
void        ColorSelect( int index );
void        DevPos( int row, int col );
void        DispBegin( void );
void        DispBox( int top, int left, int bottom, int right, const char *frame, const char *color );
int         DispCount( void );
void        DispEnd( void );
void        DispOut( const char *text, const char *color );
xBool       IsColor( void );
xBool       IsColour( void );
int         MaxCol( void );
int         MaxRow( void );
void        NoSnow( xBool toggle );
void        RestScreen( int top, int left, int bottom, int right, const char *screen );
int         Row( void );
char       *SaveScreen( int top, int left, int bottom, int right );
xBool       SetBlink( int toggle );
const char *SetColor( const char *color );
int         SetCursor( int shape );
xBool       SetMode( int rows, int cols );
void        SetPos( int row, int col );

int  wtuiColorEnter( const char *color, unsigned char *colors, uint32_t *rgb );
void wtuiColorLeave( unsigned char *colors, const uint32_t *rgb, int extended );

const char *FkLabel( int key );
int         FkMax( void );
int         GtKeyVal( int key );
int         MCol( void );
int         MDblClk( int speed );
void        MHide( void );
xBool       MLeftDown( void );
xBool       MPresent( void );
void        MRestState( const MouseSaveState *state );
xBool       MRightDown( void );
int         MRow( void );
void        MSaveState( MouseSaveState *state );
void        MSetBounds( int top, int left, int bottom, int right );
MouseClip   MSetClip( int top, int left, int bottom, int right, int mode );
xBool       MSetCursor( int visible );
void        MSetPos( int row, int col );
void        MShow( void );
xBool       MState( MouseState *state );
xBool       SetCancel( int toggle );

void GDispBegin( void );
void GDispEnd( void );
int  GDrawMode( int mode );
void GEllipse( int y, int x, int radiusY, int radiusX, int color, xBool filled );
void GFloodFill( int y, int x, int color );
void GGetClip( int *top, int *left, int *bottom, int *right );
int  GGetPixel( int y, int x );
void GLine( int top, int left, int bottom, int right, int color );
int  GMakeColor( int red, int green, int blue );
void GPutPixel( int y, int x, int color );
void GRect( int top, int left, int bottom, int right, int color, xBool filled );
void GSetClip( int top, int left, int bottom, int right );
void GWriteAt( int top, int left, const char *text, int color, int size, int width );

#endif

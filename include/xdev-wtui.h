/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui.h
 *
 */

#ifndef XDEV_WTUI_H
#define XDEV_WTUI_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef XBOOL_DEFINED
   #define XBOOL_DEFINED
   typedef enum xBool
   {
      F = 0,
      T = ( ! 0 )
   } xBool;
#endif

/* ---------------------------------------------------------------------------------------------
   Macros
   --------------------------------------------------------------------------------------------- */

/* The version of the library: Version() */
#define XDEV_WTUI_VERSION_MAJOR    0
#define XDEV_WTUI_VERSION_MINOR    0
#define XDEV_WTUI_VERSION_RELEASE  0
#define XDEV_WTUI_VERSION_TEXT_( n ) #n
#define XDEV_WTUI_VERSION_TEXT( n )  XDEV_WTUI_VERSION_TEXT_( n )

#define NIL ( -2147483647 - 1 )
#define IIF( condition, trueValue, falseValue ) ( ( condition ) ? ( trueValue ) : ( falseValue ) )
#define UNUSED( n ) ( ( void )( n ) )
#define MAX( left, right ) IIF( ( left ) > ( right ), left, right )
#define MIN( left, right ) IIF( ( left ) < ( right ), left, right )

/* The compiler checks the arguments of the ...F and ...V functions against the format, as for printf() */
#if defined( __GNUC__ ) || defined( __clang__ )
   #define XDEV_PRINTF( formatIndex, firstArg ) __attribute__( ( format( printf, formatIndex, firstArg ) ) )
#else
   #define XDEV_PRINTF( formatIndex, firstArg )
#endif

/* The function does not return to its caller */
#if defined( __GNUC__ ) || defined( __clang__ )
   #define XDEV_NORETURN __attribute__( ( noreturn ) )
#else
   #define XDEV_NORETURN
#endif

/* ---------------------------------------------------------------------------------------------
   Values
   --------------------------------------------------------------------------------------------- */

typedef struct ITEM ITEM;
typedef int   ( *ItemBlock )( int value );
typedef int   ( *AChoiceBlock )( int mode, int current, int rowPos, void *cargo );
typedef void  ( *AEvalBlock )( ITEM *element, int index, void *cargo );
typedef xBool ( *AScanBlock )( const ITEM *element, void *cargo );
typedef xBool ( *ASortBlock )( const ITEM *first, const ITEM *second, void *cargo );
typedef int   ( *MemoEditBlock )( int mode, int line, int col, void *cargo );

/* The block of SetKey(): readVar is ReadVar() of the wait state; T when it took the key, F lets
   the wait state use the key */
typedef xBool ( *SetKeyBlock )( const char *readVar, void *cargo );

/* A region of the screen for the mouse: MSaveState() */
typedef struct
{
   int top;
   int left;
   int bottom;
   int right;
} MouseRegion;

/* A saved state of the mouse: MSaveState() and MRestState() */
typedef struct
{
   int         row;     /* the position */
   int         col;
   xBool       visible; /* T: the pointer is shown */
   MouseRegion region;  /* the region of MSetBounds(); a NIL bottom or right is the edge of the
                           screen, so a region of the whole screen still follows its size */
} MouseSaveState;

/* ---------------------------------------------------------------------------------------------
   Application Programming Interface
   --------------------------------------------------------------------------------------------- */

const ITEM *AAdd( ITEM *array, const ITEM *value );
int         AChoice( int top, int left, int bottom, int right, const char *items[], int count, const xBool selectable[], AChoiceBlock userFunction, int initial, int windowRow, void *cargo );
ITEM       *AClone( const ITEM *source );
ITEM       *ACopy( const ITEM *source, ITEM *target, int start, int count, int targetPos );
ITEM       *ADel( ITEM *array, int position );
ITEM       *AEval( ITEM *array, AEvalBlock block, int start, int count, void *cargo );
ITEM       *AFill( ITEM *array, const ITEM *value, int start, int count );
ITEM       *AIns( ITEM *array, int position );
int         Alert( const char *message, const char *options[] );
const char *AllTrim( const char *text );
ITEM       *Array( int elements, ... );
#define     Array( ... ) Array( __VA_ARGS__, NIL ) /* Array( 3, 2 ): NIL ends the list by itself */
int         Asc( const char *text );
int         AScan( const ITEM *array, const ITEM *search, int start, int count, AScanBlock block, void *cargo );
ITEM       *ASize( ITEM *array, int length );
ITEM       *ASort( ITEM *array, int start, int count, ASortBlock order, void *cargo );
int         At( const char *search, const char *text, int start );
ITEM       *ATail( const ITEM *array );
ITEM       *ATokens( const char *text, const char *delimiter );
void        AtPrompt( int row, int col, const char *prompt, const char *message );
const char *CDoW( int date );
const char *Chr( int code );
const char *CMonth( int date );
int         Col( void );
void        ColorSelect( int index );
int         ColorToN( const char *color );
int         CToD( const char *text );
const char *CurDir( const char *drive );
int         Date( void );
int         Day( int date );
int         DirChange( const char *directory );
ITEM       *Directory( const char *dirSpec, const char *attributes );
int         DirMake( const char *directory );
int         DirRemove( const char *directory );
void        DevOut( const char *text, const char *color );
void        DevOutPictC( const char *value, const char *picture, const char *color );
void        DevOutPictD( int value, const char *picture, const char *color );
void        DevOutPictL( xBool value, const char *picture, const char *color );
void        DevOutPictN( double value, const char *picture, const char *color );
void        DevPos( int row, int col );
void        DispBegin( void );
void        DispBox( int top, int left, int bottom, int right, const char *frame, const char *color );
int         DispCount( void );
void        DispEnd( void );
void        DispOut( const char *text, const char *color );
void        DispOutAt( int row, int col, const char *text, const char *color );
void        DispOutF( const char *color, const char *format, ... ) XDEV_PRINTF( 2, 3 );
void        DispOutV( const char *color, const char *format, va_list args ) XDEV_PRINTF( 2, 0 );
int         DoW( int date );
const char *DToC( int date );
const char *DToS( int date );
xBool       Empty( const ITEM *value );
const char *Eol( const char *text );
int         ErrorLevel( int newLevel );
xBool       FClose( int handle );
int         FCreate( const char *fileName, int attributes );
int         FErase( const char *fileName );
int         FError( void );
xBool       File( const char *fileSpec );
const char *FkLabel( int key );
int         FkMax( void );
int         FOpen( const char *fileName, int mode );
int         FRead( int handle, char *buffer, int bytes );
int         FRename( const char *oldFile, const char *newFile );
int64_t     FSeek( int handle, int64_t offset, int origin );
int         FWrite( int handle, const char *buffer, int bytes );
const char *GetEnv( const char *name );
const char *HardCR( const char *text );
int         Inkey( double seconds, int mask );
xBool       IsAlpha( const char *text );
xBool       IsColor( void );
xBool       IsColour( void );
xBool       IsDigit( const char *text );
xBool       IsLower( const char *text );
xBool       IsUpper( const char *text );
int         LastKey( void );
const char *Left( const char *text, int count );
int         Len( const char *text );
const char *Lower( const char *text );
const char *LTrim( const char *text );
int64_t     Max( int64_t left, int64_t right );
int         MaxCol( void );
int         MaxRow( void );
int         MCol( void );
int         MDblClk( int speed );
void        MHide( void );
const char *MemoEdit( const char *text, int top, int left, int bottom, int right, int editMode, MemoEditBlock userFunction, int lineLength, int tabSize, int textBufferRow, int textBufferColumn, int windowRow, int windowColumn, void *cargo );
const char *MemoLine( const char *text, int lineLength, int lineNumber, int tabSize, int wrap );
const char *MemoRead( const char *fileName );
const char *MemoTran( const char *text, const char *hardCR, const char *softCR );
xBool       MemoWrit( const char *fileName, const char *text );
int         MenuTo( int choice );
int64_t     Min( int64_t left, int64_t right );
int         MLCount( const char *text, int lineLength, int tabSize, int wrap );
int         MLCToPos( const char *text, int lineLength, int line, int col, int tabSize, int wrap );
xBool       MLeftDown( void );
int         MLPos( const char *text, int lineLength, int line, int tabSize, int wrap );
int         Month( int date );
void        MPosToLC( const char *text, int lineLength, int position, int tabSize, int wrap, int *line, int *col );
xBool       MPresent( void );
void        MRestState( const MouseSaveState *state );
xBool       MRightDown( void );
int         MRow( void );
void        MSaveState( MouseSaveState *state );
void        MSetBounds( int top, int left, int bottom, int right );
xBool       MSetCursor( int visible );
void        MSetPos( int row, int col );
void        MShow( void );
int         NextKey( void );
void        NoSnow( xBool toggle );
const char *NToColor( int color, xBool chars );
const char *Os( void );
const char *OsTime( void );
const char *OsTrim( const char *text );
void        OutErr( const char *text );
void        OutErrF( const char *format, ... ) XDEV_PRINTF( 1, 2 );
void        OutErrV( const char *format, va_list args ) XDEV_PRINTF( 1, 0 );
void        OutStd( const char *text );
void        OutStdF( const char *format, ... ) XDEV_PRINTF( 1, 2 );
void        OutStdV( const char *format, va_list args ) XDEV_PRINTF( 1, 0 );
const char *PadC( const char *text, int length, const char *fill );
const char *PadL( const char *text, int length, const char *fill );
const char *PadR( const char *text, int length, const char *fill );
void        QOut( const char *text );
void        QOutF( const char *format, ... ) XDEV_PRINTF( 1, 2 );
void        QOutV( const char *format, va_list args ) XDEV_PRINTF( 1, 0 );
void        QQOut( const char *text );
void        QQOutF( const char *format, ... ) XDEV_PRINTF( 1, 2 );
void        QQOutV( const char *format, va_list args ) XDEV_PRINTF( 1, 0 );
int         RAt( const char *search, const char *text );
const char *Replicate( const char *text, int count );
void        RestScreen( int top, int left, int bottom, int right, const char *screen );
const char *Right( const char *text, int count );
int         Row( void );
const char *RTrim( const char *text );
char       *SaveScreen( int top, int left, int bottom, int right );
void        Scroll( int top, int left, int bottom, int right, int rows, int cols );
double      Seconds( void );
int         Set( int specifier, int value );
xBool       SetBlink( int toggle );
const char *SetC( int specifier, const char *value );
xBool       SetCancel( int toggle );
const char *SetColor( const char *color );
int         SetCursor( int shape );
SetKeyBlock SetKey( int key, SetKeyBlock block, void *cargo );
SetKeyBlock SetKeyGet( int key, void **cargo );
xBool       SetMode( int rows, int cols );
void        SetPos( int row, int col );
const char *Space( int count );
const char *Str( double number, int length, int decimals );
const char *StrTran( const char *text, const char *search, const char *replace, int start, int count );
const char *Stuff( const char *text, int start, int count, const char *insert );
const char *SubStr( const char *text, int start, int count );
void        Tone( int frequency, int duration );
const char *TransformC( const char *value, const char *picture );
const char *TransformD( int value, const char *picture );
const char *TransformL( xBool value, const char *picture );
const char *TransformN( double value, const char *picture );
const char *Upper( const char *text );
double      Val( const char *text );
const char *Version( void );
int         Year( int date );

/* ---------------------------------------------------------------------------------------------
   Application Programming Interface
   Item
   --------------------------------------------------------------------------------------------- */

/* The types of ItemType() */
#define IT_NIL      0x00000u
#define IT_POINTER  0x00001u
#define IT_INTEGER  0x00002u
#define IT_DOUBLE   0x00008u
#define IT_DATE     0x00020u
#define IT_LOGICAL  0x00080u
#define IT_STRING   0x00400u
#define IT_BLOCK    0x01000u
#define IT_ARRAY    0x08000u
#define IT_UINT64   0x20000u
#define IT_INTEGRAL ( IT_INTEGER | IT_UINT64 )
#define IT_NUMERIC  ( IT_INTEGRAL | IT_DOUBLE )
#define IT_ANY      0xFFFFFFFFu

ITEM        *ItemNew( const ITEM *source );
void         ItemRelease( ITEM *item );
void         ItemClear( ITEM *item );
void         ItemCopy( ITEM *destination, const ITEM *source );
unsigned int ItemType( const ITEM *item );
ITEM        *ItemPutL( ITEM *item, int value );
ITEM        *ItemPutNI( ITEM *item, int value );
ITEM        *ItemPutNInt( ITEM *item, int64_t value );
ITEM        *ItemPutND( ITEM *item, double value );
ITEM        *ItemPutD( ITEM *item, int date );
ITEM        *ItemPutC( ITEM *item, const char *value );
ITEM        *ItemPutCL( ITEM *item, const char *value, size_t length );
ITEM        *ItemPutCLPtr( ITEM *item, char *value, size_t length );
ITEM        *ItemPutStrUTF8( ITEM *item, const char *value );
ITEM        *ItemPutPtr( ITEM *item, void *value );
ITEM        *ItemPutBlock( ITEM *item, ItemBlock block );
int          ItemGetL( const ITEM *item );
int          ItemGetNI( const ITEM *item );
int64_t      ItemGetNInt( const ITEM *item );
double       ItemGetND( const ITEM *item );
int          ItemGetD( const ITEM *item );
const char  *ItemGetCPtr( const ITEM *item );
size_t       ItemGetCLen( const ITEM *item );
void        *ItemGetPtr( const ITEM *item );
ItemBlock    ItemGetBlock( const ITEM *item );
ITEM        *ItemArrayNew( size_t length );
int          ArrayNew( ITEM *destination, int64_t length );
int64_t      ArrayLen( const ITEM *array );
int          ArrayAdd( ITEM *array, const ITEM *value );
int          ArraySize( ITEM *array, size_t length );
int          ArrayDel( ITEM *array, size_t index );
int          ArrayIns( ITEM *array, size_t index );
ITEM        *ArrayGetItemPtr( const ITEM *array, size_t index );
int          ArrayGetL( const ITEM *array, size_t index );
int          ArrayGetNI( const ITEM *array, size_t index );
int64_t      ArrayGetNInt( const ITEM *array, size_t index );
double       ArrayGetND( const ITEM *array, size_t index );
int          ArrayGetD( const ITEM *array, size_t index );
const char  *ArrayGetCPtr( const ITEM *array, size_t index );
size_t       ArrayGetCLen( const ITEM *array, size_t index );
int          ArraySet( ITEM *array, size_t index, const ITEM *value );
int          ArraySetL( ITEM *array, size_t index, int value );
int          ArraySetNI( ITEM *array, size_t index, int value );
int          ArraySetNInt( ITEM *array, size_t index, int64_t value );
int          ArraySetND( ITEM *array, size_t index, double value );
int          ArraySetD( ITEM *array, size_t index, int date );
int          ArraySetC( ITEM *array, size_t index, const char *value );

/* ---------------------------------------------------------------------------------------------
   Application Programming Interface
   General Terminal
   --------------------------------------------------------------------------------------------- */

#define CLOSE_QUIT     0
#define CLOSE_KEY      1
#define CLOSE_DISABLED 2

int         GtDateAdd( int date, int days );
int         GtDateDiff( int date1, int date2 );
xBool       GtDispImage( const char *file, int left, int top, int right, int bottom );
xBool       GtFileDialog( ITEM *options, ITEM *result );
const char *GtGetClipboard( void );
int         GtGetCloseMode( void );
double      GtGetContentScale( void );
int         GtGetCursorBlinkRate( void );
int         GtGetDesktopCols( void );
int         GtGetDesktopDepth( void );
int         GtGetDesktopHeight( void );
int         GtGetDesktopRows( void );
int         GtGetDesktopWidth( void );
double      GtGetDisplayScale( void );
const char *GtGetFontName( void );
int         GtGetFontSize( void );
int         GtGetFontWidth( void );
int         GtGetLogicalHeight( void );
int         GtGetLogicalWidth( void );
void        GtGetMouseXY( int *x, int *y );
int         GtGetOutputHeight( void );
int         GtGetOutputWidth( void );
int         GtGetPalette( int index );
double      GtGetPixelDensity( void );
const char *GtGetRendererName( void );
int         GtGetScreenDepth( void );
int         GtGetScreenHeight( void );
int         GtGetScreenWidth( void );
const char *GtGetSystemTheme( void );
const char *GtGetTitle( void );
const char *GtGetVersion( xBool full );
int         GtGetViewMaxHeight( void );
int         GtGetViewMaxWidth( void );
int         GtGetViewportHeight( void );
int         GtGetViewportWidth( void );
void       *GtGetWindowHandle( void );
int         GtGetWindowHeight( void );
double      GtGetWindowOpacity( void );
void        GtGetWindowPos( int *x, int *y );
int         GtGetWindowWidth( void );
xBool       GtIsAlt( void );
xBool       GtIsAltEnter( void );
xBool       GtIsAltScreen( void );
xBool       GtIsAlwaysOnTop( void );
xBool       GtIsBordered( void );
xBool       GtIsCapsLock( void );
xBool       GtIsCtrl( void );
xBool       GtIsFontBold( void );
xBool       GtIsFontClearBackground( void );
xBool       GtIsFontDrawBox( void );
xBool       GtIsFontFixMetric( void );
xBool       GtIsFontNoStretch( void );
xBool       GtIsFontSmooth( void );
xBool       GtIsFullScreen( void );
xBool       GtIsGraphic( void );
xBool       GtIsInsert( void );
xBool       GtIsMaximized( void );
xBool       GtIsMinimized( void );
xBool       GtIsMouse( void );
xBool       GtIsNumLock( void );
xBool       GtIsResizable( void );
xBool       GtIsResizeFont( void );
xBool       GtIsResizeStep( void );
xBool       GtIsScrollLock( void );
xBool       GtIsSelectCopy( void );
xBool       GtIsShift( void );
xBool       GtIsStdErrConsole( void );
xBool       GtIsStdOutConsole( void );
const char *GtKeyChar( int key );
int         GtMsgBox( const char *title, const char *text, const char *buttons[] );
xBool       GtOpenUrl( const char *url );
xBool       GtPasteClipboard( void );
xBool       GtPlaySound( const char *file );
void        GtSetAltEnter( xBool on );
void        GtSetAltScreen( xBool on );
void        GtSetAlwaysOnTop( xBool on );
void        GtSetBordered( xBool on );
void        GtSetCapsLock( xBool on );
void        GtSetClipboard( const char *text );
void        GtSetCloseMode( int mode );
void        GtSetCursorBlinkRate( int rate );
void        GtSetFont( const char *name, int height, int width );
void        GtSetFontBold( xBool on );
void        GtSetFontClearBackground( xBool on );
void        GtSetFontDrawBox( xBool on );
void        GtSetFontFixMetric( xBool on );
void        GtSetFontNoStretch( xBool on );
void        GtSetFontSmooth( xBool on );
void        GtSetFullScreen( xBool on );
void        GtSetIcon( const char *file );
void        GtSetIconResource( const char *name );
void        GtSetInsert( xBool on );
void        GtSetKeyFilter( ItemBlock block );
void        GtSetKeyRead( ItemBlock block );
void        GtSetMaximized( xBool on );
void        GtSetMinimized( xBool on );
void        GtSetMouse( xBool on );
void        GtSetNumLock( xBool on );
void        GtSetPalette( int index, int rgb );
void        GtSetResizable( xBool on );
void        GtSetResizeCallback( ItemBlock block );
void        GtSetResizeFont( xBool on );
void        GtSetResizeStep( xBool on );
void        GtSetScreenSize( int width, int height );
void        GtSetScrollLock( xBool on );
void        GtSetSelectCopy( xBool on );
void        GtSetStdErrConsole( xBool on );
void        GtSetStdOutConsole( xBool on );
void        GtSetTitle( const char *title );
void        GtSetWindowOpacity( double opacity );
void        GtSetWindowPos( int x, int y );
xBool       GtSysMenuAdd( int key, const char *caption );

/* ---------------------------------------------------------------------------------------------
   Application Programming Interface
   Lightweight Graphics
   --------------------------------------------------------------------------------------------- */

/* The modes of GDrawMode() */
#define GFX_MODE_SOLID 1
#define GFX_MODE_XOR   2

void        GDispBegin( void );
void        GDispEnd( void );
int         GDrawMode( int mode );
void        GEllipse( int y, int x, int radiusY, int radiusX, int color, xBool filled );
void        GFloodFill( int y, int x, int color );
void        GGetClip( int *top, int *left, int *bottom, int *right );
int         GGetPixel( int y, int x );
void        GLine( int top, int left, int bottom, int right, int color );
int         GMakeColor( int red, int green, int blue );
void        GPutPixel( int y, int x, int color );
void        GRect( int top, int left, int bottom, int right, int color, xBool filled );
void        GSetClip( int top, int left, int bottom, int right );
void        GWriteAt( int top, int left, const char *text, int color, int size, int width );

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_H */

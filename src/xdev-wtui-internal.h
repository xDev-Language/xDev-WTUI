/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-internal.h
 *
 */

#ifndef XDEV_WTUI_INTERNAL_H
#define XDEV_WTUI_INTERNAL_H

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"
#include "xdev-wtui-setcursor.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* ---------------------------------------------------------------------------------------------
   Systems
   --------------------------------------------------------------------------------------------- */

#if defined( _WIN32 ) || defined( _WIN64 )
   #define OS_WINDOWS 1
#else
   #define OS_WINDOWS 0
#endif

#if defined( __linux__ )
   #define OS_LINUX 1
#else
   #define OS_LINUX 0
#endif

#if defined( __APPLE__ ) && defined( __MACH__ )
   #define OS_DARWIN 1
   #define OS_MACOS  1
#else
   #define OS_DARWIN 0
   #define OS_MACOS  0
#endif

#if defined( __FreeBSD__ ) || defined( __OpenBSD__ ) || defined( __NetBSD__ ) || defined( __DragonFly__ )
   #define OS_BSD 1
#else
   #define OS_BSD 0
#endif

#define OS_POSIX ( !OS_WINDOWS )

/* ---------------------------------------------------------------------------------------------
   Keys
   --------------------------------------------------------------------------------------------- */

#define INKEY_EXT       2048
#define INKEY_ALLEVENTS ( INKEY_ALL + INKEY_GTEVENT )

#define K_MINMOUSE    1001
#define K_MAXMOUSE    1016
#define K_NCMOUSEMOVE 1016
#define K_MWLEFT      1017
#define K_MWRIGHT     1018
#define K_CONNECT     1105
#define K_DISCONNECT  1106
#define K_TERMINATE   1107
#define K_CTRL_SH_TAB 423
#define K_INTRO       13

#define KF_SHIFT  0x01
#define KF_CTRL   0x02
#define KF_ALT    0x04
#define KF_KEYPAD 0x08

#define KX_F1      1
#define KX_F2      2
#define KX_F3      3
#define KX_F4      4
#define KX_F5      5
#define KX_F6      6
#define KX_F7      7
#define KX_F8      8
#define KX_F9      9
#define KX_F10     10
#define KX_F11     11
#define KX_F12     12
#define KX_UP      13
#define KX_DOWN    14
#define KX_LEFT    15
#define KX_RIGHT   16
#define KX_HOME    17
#define KX_END     18
#define KX_PGUP    19
#define KX_PGDN    20
#define KX_INS     21
#define KX_DEL     22
#define KX_BS      23
#define KX_TAB     24
#define KX_ESC     25
#define KX_ENTER   26
#define KX_CENTER  27
#define KX_PRTSCR  28
#define KX_PAUSE   29

/* An extended key code: the type in the high byte, then 8 flag bits and 16 value bits */
#define INKEY_EXT_BIT         0x40000000
#define INKEY_EXT_MASK        0xC0000000
#define INKEY_EXT_TYPEMASK    0xFF000000
#define INKEY_EXT_VALBITS     16
#define INKEY_EXT_VALMASK     ( ( 1 << INKEY_EXT_VALBITS ) - 1 )
#define INKEY_EXT_FLAGMASK    ( 0xFF << INKEY_EXT_VALBITS )
#define INKEY_EXT_KEY         0x01000000
#define INKEY_EXT_CHAR        0x02000000
#define INKEY_EXT_UNICODE     0x03000000
#define INKEY_EXT_MOUSEKEY    0x04000000
#define INKEY_EXT_MOUSEPOS    0x05000000
#define INKEY_EXT_EVENT       0x06000000
#define INKEY_EXT_UNICODEFULL 0x07000000
#define INKEY_EXT_POSBITS     12
#define INKEY_EXT_POSMASK     ( ( 1 << INKEY_EXT_POSBITS ) - 1 )

#define INKEY_TYPE( key ) ( ( ( key ) ^ INKEY_EXT_BIT ) & INKEY_EXT_TYPEMASK )

#define INKEY_EXT_FLAGS( flags ) ( ( ( flags ) << INKEY_EXT_VALBITS ) & INKEY_EXT_FLAGMASK )
#define INKEY_NEW_VALF( value, flags ) ( ( ( value ) & INKEY_EXT_VALMASK ) | INKEY_EXT_FLAGS( flags ) )
#define INKEY_NEW_KEY( key, flags ) ( INKEY_NEW_VALF( key, flags ) | INKEY_EXT_BIT | INKEY_EXT_KEY )
#define INKEY_NEW_MKEY( key, flags ) ( INKEY_NEW_VALF( key, flags ) | INKEY_EXT_BIT | INKEY_EXT_MOUSEKEY )

/* A Unicode key: up to U+FFFF with 8 flag bits, above it 21 value bits with 3 flag bits */
#define INKEY_NEW_UNICODE16( value, flags ) ( INKEY_NEW_VALF( value, flags ) | INKEY_EXT_BIT | INKEY_EXT_UNICODE )
#define INKEY_NEW_UNICODE21( value, flags ) ( ( ( value ) & 0x1FFFFF ) | ( ( ( flags ) & 7 ) << 21 ) | INKEY_EXT_BIT | INKEY_EXT_UNICODEFULL )
#define INKEY_NEW_UNICODEF( value, flags ) IIF( ( value ) > 0xFFFF, INKEY_NEW_UNICODE21( value, flags ), INKEY_NEW_UNICODE16( value, flags ) )
#define INKEY_NEW_UNICODE( value ) INKEY_NEW_UNICODEF( value, 0 )

/* A mouse position: y in the high bits, x in the low bits */
#define INKEY_EXT_POS( x, y ) ( ( ( ( y ) & INKEY_EXT_POSMASK ) << INKEY_EXT_POSBITS ) | ( ( x ) & INKEY_EXT_POSMASK ) )
#define INKEY_NEW_MPOS( x, y ) ( INKEY_EXT_POS( x, y ) | INKEY_EXT_BIT | INKEY_EXT_MOUSEPOS )

/* The parts of a key code */
#define INKEY_ISEXT( key ) ( ( ( key ) & INKEY_EXT_MASK ) == INKEY_EXT_BIT )
#define INKEY_ISKEY( key ) ( INKEY_TYPE( key ) == INKEY_EXT_KEY )
#define INKEY_ISCHAR( key ) ( INKEY_TYPE( key ) == INKEY_EXT_CHAR )
#define INKEY_ISUNICODE( key ) ( INKEY_TYPE( key ) == INKEY_EXT_UNICODE || INKEY_TYPE( key ) == INKEY_EXT_UNICODEFULL )
#define INKEY_ISMOUSEKEY( key ) ( INKEY_TYPE( key ) == INKEY_EXT_MOUSEKEY )
#define INKEY_ISMOUSEPOS( key ) ( INKEY_TYPE( key ) == INKEY_EXT_MOUSEPOS )
#define INKEY_ISEVENT( key ) ( INKEY_TYPE( key ) == INKEY_EXT_EVENT )
#define INKEY_VALUE( key ) ( ( key ) & IIF( INKEY_TYPE( key ) == INKEY_EXT_UNICODEFULL, 0x1FFFFF, 0xFFFF ) )
#define INKEY_FLAGS16( key ) ( ( ( key ) & INKEY_EXT_FLAGMASK ) >> INKEY_EXT_VALBITS )
#define INKEY_FLAGS21( key ) ( ( ( key ) >> 21 ) & 7 )
#define INKEY_FLAGS( key ) IIF( INKEY_TYPE( key ) == INKEY_EXT_UNICODEFULL, INKEY_FLAGS21( key ), INKEY_FLAGS16( key ) )

#define MBUTTON_LEFT   0
#define MBUTTON_RIGHT  1
#define MBUTTON_MIDDLE 2

#define CLRSTR_LEN            64
#define DEFAULT_INKEY_BUFSIZE 50

/* A cell color that follows the logical palette */
#define GT_RGB_DEFAULT UINT32_MAX

/* The cursor blink: ms the cursor is shown, then hidden; the same in every GT */
#define GT_CURSOR_BLINK 500

/* ---------------------------------------------------------------------------------------------
   Values
   --------------------------------------------------------------------------------------------- */

/* The elements of an array, shared by all the items that hold it; refs counts them, the last one
   releases it. An array that holds itself, also through other arrays, is never released. */
typedef struct
{
   ITEM  *items;
   size_t length;
   size_t refs;
} ARRAYDATA;

struct ITEM
{
   unsigned int type;
   union
   {
      int64_t    integer;
      double     number;
      int        logical;
      void      *pointer;
      ItemBlock  block;
      struct
      {
         char  *text;
         size_t length;
      } string;
      ARRAYDATA *array;
   } value;
};

#define ITEM_TYPERAW( p ) ( ( p )->type )
#define ITEM_TYPE( p )    ( ( p )->type )
#define ITEM_NIL_INIT     { IT_NIL, { 0 } }

#define IS_ARRAY( p )   ( ( ITEM_TYPERAW( p ) & IT_ARRAY ) != 0 )
#define IS_BLOCK( p )   ( ( ITEM_TYPERAW( p ) & IT_BLOCK ) != 0 )
#define IS_DATE( p )    ( ( ITEM_TYPERAW( p ) & IT_DATE ) != 0 )
#define IS_DOUBLE( p )  ( ( ITEM_TYPERAW( p ) & IT_DOUBLE ) != 0 )
#define IS_INTEGER( p ) ( ( ITEM_TYPERAW( p ) & IT_INTEGRAL ) != 0 )
#define IS_LOGICAL( p ) ( ( ITEM_TYPERAW( p ) & IT_LOGICAL ) != 0 )
#define IS_NIL( p )     ( ITEM_TYPE( p ) == IT_NIL )
#define IS_NUMERIC( p ) ( ( ITEM_TYPERAW( p ) & IT_NUMERIC ) != 0 )
#define IS_NUMBER( p )  IS_NUMERIC( p )
#define IS_POINTER( p ) ( ( ITEM_TYPERAW( p ) & IT_POINTER ) != 0 )
#define IS_STRING( p )  ( ( ITEM_TYPERAW( p ) & IT_STRING ) != 0 )

/* ---------------------------------------------------------------------------------------------
   Memory and text
   --------------------------------------------------------------------------------------------- */

void       *xgrab( size_t bytes );
void       *xgrabz( size_t bytes );
void       *xgrabArray( size_t count, size_t itemSize );
void       *xgrabzArray( size_t count, size_t itemSize );
void       *xmemdup( const void *source, size_t bytes );
char       *xstrdup( const char *text );
void       *xrealloc( void *area, size_t bytes );
void        xfree( void *area );
void        quitRaise( void ) __attribute__( ( noreturn ) );
size_t      utf8Encode( char *destination, uint32_t codepoint );
int         utf8Decode( const char *source, size_t length, size_t *offset, uint32_t *codepoint );
int         utf8Validate( const char *source, size_t length );
size_t      utf8ToU16( const char *source, size_t length, uint16_t *destination, size_t capacity );
const char *itemGetStrUTF8( const ITEM *item, void **handle, size_t *length );
const char *arrayGetStrUTF8( const ITEM *array, size_t index, void **handle, size_t *length );
int         arraySetStrUTF8( ITEM *array, size_t index, const char *value );
uint16_t   *utf8ToUtf16Alloc( const char *source, size_t length, size_t *resultLength );
char       *utf16ToUtf8Alloc( const uint16_t *source, size_t length, size_t *resultLength );

extern int setCancel;

/* ---------------------------------------------------------------------------------------------
   Screen drivers (GT)
   --------------------------------------------------------------------------------------------- */

typedef struct GT_BASE GT_BASE;

/* The primitives of GfxPrimitive(); the G functions of the API draw with them */
#define GFX_ACQUIRESCREEN    1
#define GFX_RELEASESCREEN    2
#define GFX_MAKECOLOR        3
#define GFX_CLIPTOP          4
#define GFX_CLIPLEFT         5
#define GFX_CLIPBOTTOM       6
#define GFX_CLIPRIGHT        7
#define GFX_SETCLIP          8
#define GFX_DRAWINGMODE      9
#define GFX_GETPIXEL         10
#define GFX_PUTPIXEL         11
#define GFX_LINE             12
#define GFX_RECT             13
#define GFX_FILLEDRECT       14
#define GFX_CIRCLE           15
#define GFX_FILLEDCIRCLE     16
#define GFX_ELLIPSE          17
#define GFX_FILLEDELLIPSE    18
#define GFX_FLOODFILL        19

/* GFX_MODE_SOLID and GFX_MODE_XOR are in xdev-wtui.h for GDrawMode(); no driver has alpha */
#define GFX_MODE_ALPHA       3

/* One screen cell */
typedef struct
{
   uint16_t character;
   uint8_t  color;
   uint8_t  attr;
   uint32_t foreground; /* 0xRRGGBB or GT_RGB_DEFAULT for the logical palette */
   uint32_t background; /* 0xRRGGBB or GT_RGB_DEFAULT for the logical palette */
} GT_CELL;

/* The settings of gtInfo(): what the driver is asked for or changes */
#define GT_ISGRAPHIC         0
#define GT_SCREENWIDTH       1
#define GT_SCREENHEIGHT      2
#define GT_SCREENDEPTH       3
#define GT_FONTSIZE          4
#define GT_FONTWIDTH         5
#define GT_DESKTOPWIDTH      6
#define GT_DESKTOPHEIGHT     7
#define GT_DESKTOPDEPTH      8
#define GT_COMPATBUFFER      9
#define GT_KBDSHIFTS         10
#define GT_ISSCREENPOS       13
#define GT_KBDSUPPORT        14
#define GT_CLIPBOARDDATA     15
#define GT_CLIPBOARDPASTE    16
#define GT_CURSORBLINKRATE   19
#define GT_DESKTOPROWS       20
#define GT_DESKTOPCOLS       21
#define GT_FONTWEIGHT        22
#define GT_FONTQUALITY       23
#define GT_FONTNAME          24
#define GT_WINTITLE          26
#define GT_ICONFILE          27
#define GT_ICONRES           28
#define GT_MOUSESTATUS       29
#define GT_INPUTFD           30
#define GT_OUTPUTFD          31
#define GT_ERRORFD           32
#define GT_VIEWMAXHEIGHT     34
#define GT_VIEWMAXWIDTH      35
#define GT_VIEWPORTHEIGHT    36
#define GT_VIEWPORTWIDTH     37
#define GT_STDOUTCON         38
#define GT_STDERRCON         39
#define GT_ISCTWIN           40
#define GT_ISMULTIWIN        41
#define GT_GETWIN            42
#define GT_SETWIN            43
#define GT_NEWWIN            44
#define GT_ISUNICODE         47
#define GT_SELECTCOPY        48
#define GT_RESIZABLE         49
#define GT_CLOSABLE          50
#define GT_SCREENSIZE        52
#define GT_PALETTE           53
#define GT_RESIZEFONT        54
#define GT_SETPOS_XY         55
#define GT_SETPOS_ROWCOL     56
#define GT_CARGO             58
#define GT_FONTSEL           59
#define GT_INKEYFILTER       60
#define GT_INKEYREAD         61
#define GT_ALTENTER          62
#define GT_ISFULLSCREEN      63
#define GT_ONLINE            64
#define GT_VERSION           65
#define GT_MAXIMIZED         66
#define GT_FONTATTRIBUTE     67
#define GT_WINHANDLE         69
#define GT_MOUSEPOS_XY       70
#define GT_DISPIMAGE         71
#define GT_REDRAWMAX         72
#define GT_RESIZESTEP        73
#define GT_CLOSEMODE         74
#define GT_MINIMIZED         75
#define GT_SYSMENUADD        77
#define GT_MSGBOX            78
#define GT_SOUND             79
#define GT_WINDOWWIDTH       80
#define GT_WINDOWHEIGHT      81
#define GT_OUTPUTWIDTH       82
#define GT_OUTPUTHEIGHT      83
#define GT_LOGICALWIDTH      84
#define GT_LOGICALHEIGHT     85
#define GT_PIXELDENSITY      86
#define GT_DISPLAYSCALE      87
#define GT_CONTENTSCALE      88
#define GT_RENDERERNAME      89
#define GT_SYSTEMTHEME       90
#define GT_OPENURL           91
#define GT_FILEDIALOG        92
#define GT_WINDOWOPACITY     93
#define GT_WINDOWALWAYSONTOP 94
#define GT_WINDOWBORDERED    95
#define GT_RESIZEBLOCK       96
#define GT_EXPOSEAREA        97
#define GT_ALTSCREEN         98
#define GT_FONTW_THIN        1
#define GT_FONTW_NORMAL      2
#define GT_FONTW_BOLD        3
#define GT_FONTQ_DRAFT       1
#define GT_FONTQ_NORMAL      2
#define GT_FONTQ_HIGH        3
#define GT_FONTA_FIXMETRIC   0x0001
#define GT_FONTA_CLRBKG      0x0002
#define GT_FONTA_DRAWBOX     0x0004
#define GT_FONTA_CTRLCHARS   0x0008
#define GT_FONTA_NOSTRETCH   0x0010
#define GT_RESIZEMODE_FONT   0
#define GT_RESIZEMODE_ROWS   1
#define GT_KBD_SHIFT        0x000001
#define GT_KBD_CTRL         0x000002
#define GT_KBD_ALT          0x000004
#define GT_KBD_KEYPAD       0x000008
#define GT_KBD_SCROLOCK     0x000010
#define GT_KBD_NUMLOCK      0x000020
#define GT_KBD_CAPSLOCK     0x000040
#define GT_KBD_INSERT       0x000080
#define GT_KBD_LSHIFT       0x000100
#define GT_KBD_RSHIFT       0x000200
#define GT_KBD_LCTRL        0x000400
#define GT_KBD_RCTRL        0x000800
#define GT_KBD_LALT         0x001000
#define GT_KBD_RALT         0x002000
#define GT_KBD_LWIN         0x004000
#define GT_KBD_RWIN         0x008000
#define GT_KBD_MENU         0x010000

/* The values of one gtInfo() call */
typedef struct
{
   ITEM *newValue;
   ITEM *newValue2;
   ITEM *result;
} GT_INFO;

/* The functions of a driver; a driver takes over the ones it implements */
typedef struct
{
   void ( *Init )( GT_BASE *, int, int, int );
   void ( *Exit )( GT_BASE * );
   int ( *Resize )( GT_BASE *, int, int );
   int ( *SetMode )( GT_BASE *, int, int );
   void ( *GetSize )( GT_BASE *, int *, int * );
   void ( *SemiCold )( GT_BASE * );
   void ( *ExposeArea )( GT_BASE *, int, int, int, int );
   void ( *Redraw )( GT_BASE *, int, int, int );
   void ( *RedrawDiff )( GT_BASE * );
   void ( *Refresh )( GT_BASE * );
   void ( *Flush )( GT_BASE * );
   void ( *SetPos )( GT_BASE *, int, int );
   void ( *SetCursorStyle )( GT_BASE *, int );
   void ( *GetScrCursor )( GT_BASE *, int *, int *, int * );
   int ( *GetScrChar )( GT_BASE *, int, int, int *, uint8_t *, uint16_t * );
   void ( *DispBegin )( GT_BASE * );
   void ( *DispEnd )( GT_BASE * );
   int ( *DispCount )( GT_BASE * );
   int ( *PutChar )( GT_BASE *, int, int, int, uint8_t, uint16_t );
   void ( *WriteCon )( GT_BASE *, const char *, size_t );
   void ( *Scroll )( GT_BASE *, int, int, int, int, int, uint16_t, int, int );
   const char *( *Version )( GT_BASE *, int );
   int ( *Suspend )( GT_BASE * );
   int ( *Resume )( GT_BASE * );
   void ( *Bell )( GT_BASE * );
   int ( *Info )( GT_BASE *, int, GT_INFO * );
   int ( *Alert )( GT_BASE *, ITEM *, ITEM *, int, int, double );
   int ( *SetFlag )( GT_BASE *, int, int );
   int ( *ReadKey )( GT_BASE *, int );
   int ( *InkeyGet )( GT_BASE *, int, double, int );
   void ( *InkeyPut )( GT_BASE *, int );
   void ( *InkeyIns )( GT_BASE *, int );
   int ( *InkeyLast )( GT_BASE *, int );
   int ( *InkeyNext )( GT_BASE *, int );
   void ( *InkeyPoll )( GT_BASE * );
   void ( *InkeyReset )( GT_BASE * );
   void ( *InkeySetText )( GT_BASE *, const char *, size_t, int );
   void ( *InkeyAddText )( GT_BASE *, const char *, size_t, int );
   int ( *InkeySetLast )( GT_BASE *, int );
   int ( *MouseIsPresent )( GT_BASE * );
   void ( *MouseGetPos )( GT_BASE *, int *, int * );
   void ( *MouseSetPos )( GT_BASE *, int, int );
   int ( *MouseGetDoubleClickSpeed )( GT_BASE * );
   int ( *MouseCountButton )( GT_BASE * );
   int ( *MouseButtonState )( GT_BASE *, int );
   void ( *MouseSetCursor )( GT_BASE *, int );
   int ( *GfxPrimitive )( GT_BASE *, int, int, int, int, int, int );
   void ( *GfxText )( GT_BASE *, int, int, const char *, int, int, int );
   int ( *TrueColor )( GT_BASE * );
} GT_FUNCS;

/* The state of a screen: cells, cursor, colors, keyboard and mouse */
struct GT_BASE
{
   GT_FUNCS      *funcs;
   int            inputHandle;
   int            outputHandle;
   int            errorHandle;
   int            row;
   int            col;
   int            rows;
   int            cols;
   int            cursorStyle;
   int            outputError;
   GT_CELL       *screenBuffer;
   GT_CELL       *prevBuffer;
   uint8_t       *dirtyLines;
   unsigned int   dispCount;
   int            cursorDirty;
   int            screenActive;
   int            blink;
   int            colors[ 16 ];
   unsigned int   colorCount;
   unsigned int   colorIndex;
   uint32_t       foreground;
   uint32_t       background;
   unsigned int   drivers;
   unsigned int   references;
   int            inkeyBuffer[ DEFAULT_INKEY_BUFSIZE ];
   size_t         inkeyHead;
   size_t         inkeyCount;
   int            inkeyLast;
   uint32_t      *inkeyText;
   size_t         inkeyTextLength;
   size_t         inkeyTextPos;
   int            mousePresent;
   int            mouseButtonCount;
   int            mouseRow;
   int            mouseCol;
   unsigned int   mouseButtons;
   int            mouseDoubleClickSpeed;
   int            compatBuffer;
   int            redrawMax;
   void          *driverData[ 32 ];
   int            stdoutConsole;
   int            stderrConsole;
   ITEM          *inkeyFilterBlock;
   ITEM          *inkeyReadBlock;
   ITEM          *resizeBlock;
   ITEM          *cargo;
   char          *savedScreen;
   unsigned short savedRow;
   unsigned short savedCol;
   unsigned short savedMaxRow;
   unsigned short savedMaxCol;
   int            inkeyFilterActive;
   int            inkeyReadActive;
   int            resizeActive;
};

/* The registration of a driver */
typedef struct
{
   const char *id;
   int ( *init )( GT_FUNCS * );
   GT_FUNCS *superFuncs;
   int      *driverId;
} GT_INIT;

/* The driver of the library; a driver defines it with its GT_INIT */
extern const GT_INIT *const gtDriver;

/* GT_FONTA_DRAWBOX: the arms of the box drawing characters U+2500 to U+257F, two bits for each arm
   (up, right, down, left from the lowest bits): 0 none, 1 light, 2 heavy, 3 double */
extern const uint8_t gtBoxArms[0x80];

/* GT_FONTA_DRAWBOX: quadrants of U+2596 to U+259F, 1 upper left, 2 upper right, 4 lower left, 8 lower right */
extern const uint8_t gtBoxQuadrants[10];

/* The default palette of the drivers: red, green and blue of the 16 colors */
extern const uint8_t gtDefaultColors[16][3];

/* The four neighbours visited by GFX_FLOODFILL */
extern const int gtFloodDX[4];
extern const int gtFloodDY[4];

/* The screen of a new window and the limits of its size */
#define GT_DEFAULT_ROWS 25
#define GT_DEFAULT_COLS 80
#define GT_MIN_ROWS     1
#define GT_MIN_COLS     1
#define GT_MAX_ROWS     256
#define GT_MAX_COLS     256

int     gtPaletteValue( const uint8_t color[3] );
int     gtSetPaletteValue( uint8_t color[3], int64_t value );
int     gtInfoPalette( GT_INFO *info, uint8_t colors[16][3] );
void    gtCellColors( GT_BASE *gt, uint8_t colors[16][3], int row, int col, int color, uint32_t *fore, uint32_t *back );
int     gtInfoInteger( ITEM *item, int minimum, int maximum, int64_t *value );
void    gtInfoPairResult( GT_INFO *info, int first, int second );
int64_t gtEllipseOffset( int64_t position, int center, int radius, int otherRadius );

int         gtRegister( const GT_INIT *gtInit );
GT_BASE    *gtLoad( const char *gtName, GT_BASE *gt, GT_FUNCS *superTable );
int         gtInit( int inputHandle, int outputHandle, int errorHandle );
int         gtExit( void );
int         gtActive( void );
int         gtHasTrueColor( void );
int         gtIsConsole( int stream );
void       *gtCreate( const char *gtName, int inputHandle, int outputHandle, int errorHandle );
void       *gtSwap( void *handle );
void       *gtAlloc( void *handle );
void        gtAttach( void *handle );
void        gtRelease( void *handle );
int         gtReload( const char *gtName, int inputHandle, int outputHandle, int errorHandle );
int         gtReadKey( int eventMask );
int         gtSuspend( void );
int         gtResume( void );
const char *gtVersion( int type );
int         gtInfo( int type, ITEM *newValue, ITEM *newValue2, ITEM *result );
int         gtAlert( ITEM *message, ITEM *options, int colorNormal, int colorHigh, double delay );
int         gtGfxPrimitive( int type, int top, int left, int bottom, int right, int color );
void        gtGfxText( int top, int left, const char *text, int color, int size, int width );
GT_BASE    *gtCurrent( void );

/* Mouse */
int  mouseIsPresent( void );
int  mouseRow( void );
int  mouseCol( void );
int  mouseCountButton( void );
int  mouseButtonState( int button );
void mouseGetPos( int *row, int *col );
void mouseSetPos( int row, int col );
void mouseGetBounds( int *top, int *left, int *bottom, int *right );
void mouseKeptBounds( int *top, int *left, int *bottom, int *right );
void mouseSetBounds( int top, int left, int bottom, int right );
void mouseHold( int *row, int *col );
void mouseSetCursor( int visible );
int  mouseGetDoubleClickSpeed( void );
int  mouseSetDoubleClickSpeed( int speed );

/* Calls of the driver functions of a screen */
#define GTSELF_RESIZE( gt, rows, cols ) ( gt )->funcs->Resize( gt, rows, cols )
#define GTSELF_SEMICOLD( gt ) ( gt )->funcs->SemiCold( gt )
#define GTSELF_EXPOSEAREA( gt, top, left, bottom, right ) ( gt )->funcs->ExposeArea( gt, top, left, bottom, right )
#define GTSELF_GETSCRCHAR( gt, row, col, color, attr, character ) ( gt )->funcs->GetScrChar( gt, row, col, color, attr, character )
#define GTSELF_GETSCRCURSOR( gt, row, col, style ) ( gt )->funcs->GetScrCursor( gt, row, col, style )
#define GTSELF_DISPBEGIN( gt ) ( gt )->funcs->DispBegin( gt )
#define GTSELF_DISPEND( gt ) ( gt )->funcs->DispEnd( gt )
#define GTSELF_DISPCOUNT( gt ) ( gt )->funcs->DispCount( gt )
#define GTSELF_SETFLAG( gt, type, value ) ( gt )->funcs->SetFlag( gt, type, value )
#define GTSELF_MOUSEGETDOUBLECLICKSPEED( gt ) ( gt )->funcs->MouseGetDoubleClickSpeed( gt )

/* ---------------------------------------------------------------------------------------------
   Keyboard
   --------------------------------------------------------------------------------------------- */

int  inkey( int wait, double seconds, int eventMask );
int  inkeyKeyStd( int key );
void inkeyPut( int key );
void inkeyIns( int key );
int  inkeyLast( int eventMask );
int  inkeyNext( int eventMask );
void inkeyPoll( void );
void inkeyReset( void );
void inkeySetText( const char *text, size_t length, int eol );
int  inkeySetLast( int key );

/* ---------------------------------------------------------------------------------------------
   Screen output
   --------------------------------------------------------------------------------------------- */

int            gtBox( int top, int left, int bottom, int right, unsigned char *boxString );
int            gtBoxD( int top, int left, int bottom, int right );
int            gtBoxS( int top, int left, int bottom, int right );
int            gtBoxExt( int top, int left, int bottom, int right, unsigned char *boxString, uint32_t foreground, uint32_t background );
int            gtBoxDExt( int top, int left, int bottom, int right, uint32_t foreground, uint32_t background );
int            gtBoxSExt( int top, int left, int bottom, int right, uint32_t foreground, uint32_t background );
int            gtColorSelect( unsigned short colorIndex );
int            gtDispBegin( void );
unsigned short gtDispCount( void );
int            gtDispEnd( void );
int            gtGetBlink( int *blink );
int            gtGetColorStr( unsigned char *colorString );
int            gtGetCursor( unsigned short *cursorShape );
int            gtGetPos( unsigned short *row, unsigned short *col );
int            gtIsColor( void );
unsigned short gtMaxCol( void );
unsigned short gtMaxRow( void );
int            gtPostExt( void );
int            gtPreExt( void );
int            gtRectSize( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right, size_t *bufferSize );
int            gtRepChar( unsigned short row, unsigned short column, unsigned short character, unsigned short count );
int            gtGetCell( int row, int col, int *color, uint8_t *attr, uint16_t *character );
void           gtPutCell( int row, int col, int color, uint8_t attr, uint16_t character );
void           gtFlush( void );
int            gtRest( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right, void *buffer );
int            gtSave( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right, void *buffer );
int            gtSaveScreen( void );
int            gtRestScreen( void );
int            gtScrDim( unsigned short *height, unsigned short *width );
int            gtScrollEx( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right, int rows, int cols, const ITEM *color, const ITEM *fill );
int            gtScroll( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right, int rows, int cols );
int            gtSetBlink( int blink );
int            gtSetColorStr( unsigned char *colorString );
int            gtSetColorRGB( uint32_t foreground, uint32_t background );
int            gtGetColorRGB( uint32_t *foreground, uint32_t *background );
int            gtColorToN( const char *colorString );
int            gtColorName( int color, char *buffer, size_t size );
int            gtSetCursor( unsigned short cursorShape );
int            gtSetMode( unsigned short rows, unsigned short cols );
void           gtResizeNotify( GT_BASE *gt );
int            gtSetPos( unsigned short row, unsigned short column );
int            gtSetSnowFlag( int noSnow );
int            gtWrite( unsigned char *text, unsigned short length );
int            gtWriteAt( unsigned short row, unsigned short column, unsigned char *text, unsigned short length );
int            gtWriteExt( unsigned char *text, unsigned short length, uint32_t foreground, uint32_t background );
int            gtWriteAtExt( unsigned short row, unsigned short column, unsigned char *text, unsigned short length, uint32_t foreground, uint32_t background, int setPos );
int            gtWriteCon( const char *text, size_t length );

/* ---------------------------------------------------------------------------------------------
   Shared by the API (xdev-wtui.c)
   --------------------------------------------------------------------------------------------- */

extern int wtuiEventMask;
extern int wtuiEpoch;
extern int wtuiPointer;

int         wtuiDefault( int value, int omitted );
void        wtuiStart( void );
void        wtuiRange( int top, int left, int bottom, int right, unsigned short rect[ 4 ], int ordered );
int         wtuiColorEnter( const char *color, unsigned char *colors, uint32_t *rgb );
void        wtuiColorLeave( unsigned char *colors, const uint32_t *rgb, int extended );
void        wtuiInfo( int type, ITEM *newValue, ITEM *newValue2 );
void        wtuiInfoL( int type, xBool on );
void        wtuiInfoNI( int type, int number );
void        wtuiInfoC( int type, const char *text );
void        wtuiInfoND( int type, double number );
void        wtuiInfoPair( int type, int first, int second );
void        wtuiInfoBlock( int type, ItemBlock block );
void        wtuiInfoBit( int type, int bit, xBool on );
xBool       wtuiInfoGetL( int type );
int         wtuiInfoGetNI( int type );
double      wtuiInfoGetND( int type );
const char *wtuiInfoGetC( int type, ITEM *newValue, char **text );
void        wtuiInfoGetPair( int type, int *first, int *second );
xBool       wtuiInfoGetBit( int type, int bit );
int         wtuiDaysInMonth( int year, int month );
void        wtuiDateFormat( int date, const char *format, char *text );
int         wtuiDateUnformat( const char *text, const char *format, int epochYear );
int         wtuiDaysToDate( long days );
long        wtuiDays( int date );

/* Transform: the parts that Get shares (xdev-wtui-transform.c); the room for the function
   letters of a picture, "@!E..." */
#define TRANSFORM_FUNCTIONS 32

int         transformDecode( const char *text, uint32_t *out );
xBool       transformIsDigit( uint32_t character );
xBool       transformIsTemplate( uint32_t character );
uint32_t    transformLower( uint32_t character );
uint32_t    transformUpper( uint32_t character );
const char *transformParse( const char *picture, char *functions, int *width, xBool *blankZero );
uint32_t   *transformMask( const char *picture, char *functions, int *width, xBool *blankZero, int *maskLength );
uint32_t   *transformDateMask( uint32_t slot, int *length );
void        transformBritish( uint32_t *chars, int length );
int         transformText( const uint32_t *value, int count, const char *functions, const uint32_t *mask, int maskLength, uint32_t *out );
void        transformStr( double value, int width, int decimals, char *out );
void        transformNumberSize( double value, int *width, int *decimals );
uint32_t   *transformNumber( double value, const char *functions, xBool blankZero, const uint32_t *mask, int maskLength, int *length );
int         transformDate( int date, xBool british, uint32_t *out );
int         transformLogical( xBool value, xBool remain, const uint32_t *mask, int maskLength, uint32_t *out );

#ifdef __cplusplus
}
#endif

#endif /* XDEV_WTUI_INTERNAL_H */

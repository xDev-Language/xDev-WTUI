/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-core.c
 *
 */

#if defined( _WIN32 )
   #define WIN32_LEAN_AND_MEAN
   #define SetCursor WinSetCursor
   #include <windows.h>
   #undef SetCursor
#else
   #define _POSIX_C_SOURCE 200809L
#endif

#include "xdev-wtui-internal.h"

/* The bytes of one cell in a saved screen: character, color, attribute, foreground and background */
enum
{
   GT_SAVED_CELL = 12
};

/* Alert(): the text in UTF-16, the layout for the current screen size and the saved screen */
typedef struct
{
   uint16_t *text; /* message, '\n' separates lines */
   int textLength;
   uint16_t **options;
   int *optionLength;
   int *optionCol; /* screen column of each option */
   int optionCount;
   int optionWidth; /* all options with their spaces */
   const uint16_t **lines; /* wrapped message lines */
   int *lineLength;
   int lineCount;
   int top, left, bottom, right;
   unsigned char *saved; /* screen under the box */
   int colorNormal;
   int colorHigh;
   int choice; /* selected option, from 0 */
} GT_ALERT;

/* The registered drivers and the current screen */
static const GT_INIT *gtRegistry[32];
static int gtCount;
static GT_BASE *currentGt;

/* GT_FONTA_DRAWBOX: the arms of the box drawing characters U+2500 to U+257F, two bits for each
   arm from the centre of the cell (up, right, down, left): 0 none, 1 light, 2 heavy, 3 double.
   Dashed lines, arcs and diagonals take their arms from here and are drawn separately. */
#define GT_BOX_ARMS( up, right, down, left ) ( ( up ) | ( right ) << 2 | ( down ) << 4 | ( left ) << 6 )
const uint8_t gtBoxArms[0x80] = {
   GT_BOX_ARMS( 0, 1, 0, 1 ),
   GT_BOX_ARMS( 0, 2, 0, 2 ),
   GT_BOX_ARMS( 1, 0, 1, 0 ),
   GT_BOX_ARMS( 2, 0, 2, 0 ), /* ─ ━ │ ┃ */
   GT_BOX_ARMS( 0, 1, 0, 1 ),
   GT_BOX_ARMS( 0, 2, 0, 2 ),
   GT_BOX_ARMS( 1, 0, 1, 0 ),
   GT_BOX_ARMS( 2, 0, 2, 0 ), /* ┄ ┅ ┆ ┇ */
   GT_BOX_ARMS( 0, 1, 0, 1 ),
   GT_BOX_ARMS( 0, 2, 0, 2 ),
   GT_BOX_ARMS( 1, 0, 1, 0 ),
   GT_BOX_ARMS( 2, 0, 2, 0 ), /* ┈ ┉ ┊ ┋ */
   GT_BOX_ARMS( 0, 1, 1, 0 ),
   GT_BOX_ARMS( 0, 2, 1, 0 ),
   GT_BOX_ARMS( 0, 1, 2, 0 ),
   GT_BOX_ARMS( 0, 2, 2, 0 ), /* ┌ ┍ ┎ ┏ */
   GT_BOX_ARMS( 0, 0, 1, 1 ),
   GT_BOX_ARMS( 0, 0, 1, 2 ),
   GT_BOX_ARMS( 0, 0, 2, 1 ),
   GT_BOX_ARMS( 0, 0, 2, 2 ), /* ┐ ┑ ┒ ┓ */
   GT_BOX_ARMS( 1, 1, 0, 0 ),
   GT_BOX_ARMS( 1, 2, 0, 0 ),
   GT_BOX_ARMS( 2, 1, 0, 0 ),
   GT_BOX_ARMS( 2, 2, 0, 0 ), /* └ ┕ ┖ ┗ */
   GT_BOX_ARMS( 1, 0, 0, 1 ),
   GT_BOX_ARMS( 1, 0, 0, 2 ),
   GT_BOX_ARMS( 2, 0, 0, 1 ),
   GT_BOX_ARMS( 2, 0, 0, 2 ), /* ┘ ┙ ┚ ┛ */
   GT_BOX_ARMS( 1, 1, 1, 0 ),
   GT_BOX_ARMS( 1, 2, 1, 0 ),
   GT_BOX_ARMS( 2, 1, 1, 0 ),
   GT_BOX_ARMS( 1, 1, 2, 0 ), /* ├ ┝ ┞ ┟ */
   GT_BOX_ARMS( 2, 1, 2, 0 ),
   GT_BOX_ARMS( 2, 2, 1, 0 ),
   GT_BOX_ARMS( 1, 2, 2, 0 ),
   GT_BOX_ARMS( 2, 2, 2, 0 ), /* ┠ ┡ ┢ ┣ */
   GT_BOX_ARMS( 1, 0, 1, 1 ),
   GT_BOX_ARMS( 1, 0, 1, 2 ),
   GT_BOX_ARMS( 2, 0, 1, 1 ),
   GT_BOX_ARMS( 1, 0, 2, 1 ), /* ┤ ┥ ┦ ┧ */
   GT_BOX_ARMS( 2, 0, 2, 1 ),
   GT_BOX_ARMS( 2, 0, 1, 2 ),
   GT_BOX_ARMS( 1, 0, 2, 2 ),
   GT_BOX_ARMS( 2, 0, 2, 2 ), /* ┨ ┩ ┪ ┫ */
   GT_BOX_ARMS( 0, 1, 1, 1 ),
   GT_BOX_ARMS( 0, 1, 1, 2 ),
   GT_BOX_ARMS( 0, 2, 1, 1 ),
   GT_BOX_ARMS( 0, 2, 1, 2 ), /* ┬ ┭ ┮ ┯ */
   GT_BOX_ARMS( 0, 1, 2, 1 ),
   GT_BOX_ARMS( 0, 1, 2, 2 ),
   GT_BOX_ARMS( 0, 2, 2, 1 ),
   GT_BOX_ARMS( 0, 2, 2, 2 ), /* ┰ ┱ ┲ ┳ */
   GT_BOX_ARMS( 1, 1, 0, 1 ),
   GT_BOX_ARMS( 1, 1, 0, 2 ),
   GT_BOX_ARMS( 1, 2, 0, 1 ),
   GT_BOX_ARMS( 1, 2, 0, 2 ), /* ┴ ┵ ┶ ┷ */
   GT_BOX_ARMS( 2, 1, 0, 1 ),
   GT_BOX_ARMS( 2, 1, 0, 2 ),
   GT_BOX_ARMS( 2, 2, 0, 1 ),
   GT_BOX_ARMS( 2, 2, 0, 2 ), /* ┸ ┹ ┺ ┻ */
   GT_BOX_ARMS( 1, 1, 1, 1 ),
   GT_BOX_ARMS( 1, 1, 1, 2 ),
   GT_BOX_ARMS( 1, 2, 1, 1 ),
   GT_BOX_ARMS( 1, 2, 1, 2 ), /* ┼ ┽ ┾ ┿ */
   GT_BOX_ARMS( 2, 1, 1, 1 ),
   GT_BOX_ARMS( 1, 1, 2, 1 ),
   GT_BOX_ARMS( 2, 1, 2, 1 ),
   GT_BOX_ARMS( 2, 1, 1, 2 ), /* ╀ ╁ ╂ ╃ */
   GT_BOX_ARMS( 2, 2, 1, 1 ),
   GT_BOX_ARMS( 1, 1, 2, 2 ),
   GT_BOX_ARMS( 1, 2, 2, 1 ),
   GT_BOX_ARMS( 2, 2, 1, 2 ), /* ╄ ╅ ╆ ╇ */
   GT_BOX_ARMS( 1, 2, 2, 2 ),
   GT_BOX_ARMS( 2, 1, 2, 2 ),
   GT_BOX_ARMS( 2, 2, 2, 1 ),
   GT_BOX_ARMS( 2, 2, 2, 2 ), /* ╈ ╉ ╊ ╋ */
   GT_BOX_ARMS( 0, 1, 0, 1 ),
   GT_BOX_ARMS( 0, 2, 0, 2 ),
   GT_BOX_ARMS( 1, 0, 1, 0 ),
   GT_BOX_ARMS( 2, 0, 2, 0 ), /* ╌ ╍ ╎ ╏ */
   GT_BOX_ARMS( 0, 3, 0, 3 ),
   GT_BOX_ARMS( 3, 0, 3, 0 ),
   GT_BOX_ARMS( 0, 3, 1, 0 ),
   GT_BOX_ARMS( 0, 1, 3, 0 ), /* ═ ║ ╒ ╓ */
   GT_BOX_ARMS( 0, 3, 3, 0 ),
   GT_BOX_ARMS( 0, 0, 1, 3 ),
   GT_BOX_ARMS( 0, 0, 3, 1 ),
   GT_BOX_ARMS( 0, 0, 3, 3 ), /* ╔ ╕ ╖ ╗ */
   GT_BOX_ARMS( 1, 3, 0, 0 ),
   GT_BOX_ARMS( 3, 1, 0, 0 ),
   GT_BOX_ARMS( 3, 3, 0, 0 ),
   GT_BOX_ARMS( 1, 0, 0, 3 ), /* ╘ ╙ ╚ ╛ */
   GT_BOX_ARMS( 3, 0, 0, 1 ),
   GT_BOX_ARMS( 3, 0, 0, 3 ),
   GT_BOX_ARMS( 1, 3, 1, 0 ),
   GT_BOX_ARMS( 3, 1, 3, 0 ), /* ╜ ╝ ╞ ╟ */
   GT_BOX_ARMS( 3, 3, 3, 0 ),
   GT_BOX_ARMS( 1, 0, 1, 3 ),
   GT_BOX_ARMS( 3, 0, 3, 1 ),
   GT_BOX_ARMS( 3, 0, 3, 3 ), /* ╠ ╡ ╢ ╣ */
   GT_BOX_ARMS( 0, 3, 1, 3 ),
   GT_BOX_ARMS( 0, 1, 3, 1 ),
   GT_BOX_ARMS( 0, 3, 3, 3 ),
   GT_BOX_ARMS( 1, 3, 0, 3 ), /* ╤ ╥ ╦ ╧ */
   GT_BOX_ARMS( 3, 1, 0, 1 ),
   GT_BOX_ARMS( 3, 3, 0, 3 ),
   GT_BOX_ARMS( 1, 3, 1, 3 ),
   GT_BOX_ARMS( 3, 1, 3, 1 ), /* ╨ ╩ ╪ ╫ */
   GT_BOX_ARMS( 3, 3, 3, 3 ),
   GT_BOX_ARMS( 0, 1, 1, 0 ),
   GT_BOX_ARMS( 0, 0, 1, 1 ),
   GT_BOX_ARMS( 1, 0, 0, 1 ), /* ╬ ╭ ╮ ╯ */
   GT_BOX_ARMS( 1, 1, 0, 0 ),
   0,
   0,
   0, /* ╰ ╱ ╲ ╳ */
   GT_BOX_ARMS( 0, 0, 0, 1 ),
   GT_BOX_ARMS( 1, 0, 0, 0 ),
   GT_BOX_ARMS( 0, 1, 0, 0 ),
   GT_BOX_ARMS( 0, 0, 1, 0 ), /* ╴ ╵ ╶ ╷ */
   GT_BOX_ARMS( 0, 0, 0, 2 ),
   GT_BOX_ARMS( 2, 0, 0, 0 ),
   GT_BOX_ARMS( 0, 2, 0, 0 ),
   GT_BOX_ARMS( 0, 0, 2, 0 ), /* ╸ ╹ ╺ ╻ */
   GT_BOX_ARMS( 0, 2, 0, 1 ),
   GT_BOX_ARMS( 1, 0, 2, 0 ),
   GT_BOX_ARMS( 0, 1, 0, 2 ),
   GT_BOX_ARMS( 2, 0, 1, 0 ) /* ╼ ╽ ╾ ╿ */
};
#undef GT_BOX_ARMS

/* GT_FONTA_DRAWBOX: quadrants of U+2596 to U+259F, 1 upper left, 2 upper right, 4 lower left,
   8 lower right */
const uint8_t gtBoxQuadrants[10] = { 4, 8, 1, 13, 9, 7, 11, 2, 6, 14 };

/* The default palette of the drivers: red, green and blue of the 16 colors */
const uint8_t gtDefaultColors[16][3] = {
   { 0, 0, 0 },     { 0, 0, 170 },     { 0, 170, 0 },    { 0, 170, 170 },  { 170, 0, 0 },   { 170, 0, 170 },
   { 170, 85, 0 },  { 170, 170, 170 }, { 85, 85, 85 },   { 85, 85, 255 },  { 85, 255, 85 }, { 85, 255, 255 },
   { 255, 85, 85 }, { 255, 85, 255 },  { 255, 255, 85 }, { 255, 255, 255 }
};

/* The four neighbours visited by GFX_FLOODFILL */
const int gtFloodDX[4] = { -1, 1, 0, 0 };
const int gtFloodDY[4] = { 0, 0, -1, 1 };

/* The last key of a program without GT, e.g. set by Read of the GUI */
static int inkeyLastNoGt;

/* A special key and its codes with Alt, Ctrl and Shift; the position is the value of the extended key */
typedef struct
{
   int plain;
   int alt;
   int ctrl;
   int shift;
} INKEY_TRANSLATION;

static const INKEY_TRANSLATION inkeySpecial[29] = {
   { K_F1, K_ALT_F1, K_CTRL_F1, K_SH_F1 },
   { K_F2, K_ALT_F2, K_CTRL_F2, K_SH_F2 },
   { K_F3, K_ALT_F3, K_CTRL_F3, K_SH_F3 },
   { K_F4, K_ALT_F4, K_CTRL_F4, K_SH_F4 },
   { K_F5, K_ALT_F5, K_CTRL_F5, K_SH_F5 },
   { K_F6, K_ALT_F6, K_CTRL_F6, K_SH_F6 },
   { K_F7, K_ALT_F7, K_CTRL_F7, K_SH_F7 },
   { K_F8, K_ALT_F8, K_CTRL_F8, K_SH_F8 },
   { K_F9, K_ALT_F9, K_CTRL_F9, K_SH_F9 },
   { K_F10, K_ALT_F10, K_CTRL_F10, K_SH_F10 },
   { K_F11, K_ALT_F11, K_CTRL_F11, K_SH_F11 },
   { K_F12, K_ALT_F12, K_CTRL_F12, K_SH_F12 },
   { K_UP, K_ALT_UP, K_CTRL_UP, K_UP },
   { K_DOWN, K_ALT_DOWN, K_CTRL_DOWN, K_DOWN },
   { K_LEFT, K_ALT_LEFT, K_CTRL_LEFT, K_LEFT },
   { K_RIGHT, K_ALT_RIGHT, K_CTRL_RIGHT, K_RIGHT },
   { K_HOME, K_ALT_HOME, K_CTRL_HOME, K_HOME },
   { K_END, K_ALT_END, K_CTRL_END, K_END },
   { K_PGUP, K_ALT_PGUP, K_CTRL_PGUP, K_PGUP },
   { K_PGDN, K_ALT_PGDN, K_CTRL_PGDN, K_PGDN },
   { K_INS, K_ALT_INS, K_CTRL_INS, K_INS },
   { K_DEL, K_ALT_DEL, K_CTRL_DEL, K_DEL },
   { K_BS, K_ALT_BS, K_CTRL_BS, K_SH_BS },
   { K_TAB, K_ALT_TAB, K_CTRL_TAB, K_SH_TAB },
   { K_ESC, K_ALT_ESC, K_ESC, K_ESC },
   { K_ENTER, K_ALT_ENTER, K_CTRL_ENTER, K_ENTER },
   { KP_CENTER, 0, KP_CTRL_5, '5' },
   { 0, 0, K_CTRL_PRTSCR, 0 },
   { 0, 0, 0, 0 }
};

/* Alt + A to Alt + Z */
static const int inkeyAltLetter[26] = {
   K_ALT_A, K_ALT_B, K_ALT_C, K_ALT_D, K_ALT_E, K_ALT_F, K_ALT_G, K_ALT_H, K_ALT_I,
   K_ALT_J, K_ALT_K, K_ALT_L, K_ALT_M, K_ALT_N, K_ALT_O, K_ALT_P, K_ALT_Q, K_ALT_R,
   K_ALT_S, K_ALT_T, K_ALT_U, K_ALT_V, K_ALT_W, K_ALT_X, K_ALT_Y, K_ALT_Z
};

static uint16_t gtNextCharacter( const GT_BASE *gt, const unsigned char *text, size_t length, size_t *offset );

/* ---------------------------------------------------------------------------------------------
   The base driver: the screen buffer that every GT draws from
   --------------------------------------------------------------------------------------------- */

static void gtReleaseHeld( GT_BASE **gt )
{
   if( *gt )
      gtRelease( *gt );
}

/* A new screen buffer of rows x cols; the old cells are kept where they fit */
static int gt_base_Resize( GT_BASE *gt, int rows, int cols )
{
   GT_CELL *screen, *previous;
   uint8_t *dirty;
   size_t count, i;
   int row, copyRows, copyCols;

   if( rows <= 0 || cols <= 0 || ( size_t )rows > SIZE_MAX / sizeof( GT_CELL ) / ( size_t )cols )
      return 0;

   if( gt->screenBuffer && rows == gt->rows && cols == gt->cols )
      return 1;

   count = ( size_t )rows * cols;
   screen = ( GT_CELL * )xgrabArray( count, sizeof( GT_CELL ) );
   previous = ( GT_CELL * )xgrabArray( count, sizeof( GT_CELL ) );
   dirty = ( uint8_t * )xgrab( ( size_t )rows );

   for( i = 0; i < count; ++i )
   {
      screen[i].character = ' ';
      screen[i].color = ( uint8_t )gt->colors[0]; /* new cells take the standard SetColor() color */
      screen[i].attr = 0;
      screen[i].foreground = gt->foreground; /* and the SetColorExt() colors, when they are set */
      screen[i].background = gt->background;
   }

   memset( previous, 0xFF, count * sizeof( GT_CELL ) );
   memset( dirty, IIF( gt->screenActive, 1, 0 ), ( size_t )rows );

   if( gt->screenBuffer )
   {
      copyRows = IIF( rows < gt->rows, rows, gt->rows );
      copyCols = IIF( cols < gt->cols, cols, gt->cols );
      for( row = 0; row < copyRows; ++row )
      {
         GT_CELL *target = screen + ( size_t )row * cols;
         const GT_CELL *source = gt->screenBuffer + ( size_t )row * gt->cols;

         memcpy( target, source, ( size_t )copyCols * sizeof( GT_CELL ) );
      }

      xfree( gt->screenBuffer );
      xfree( gt->prevBuffer );
      xfree( gt->dirtyLines );
   }

   gt->screenBuffer = screen;
   gt->prevBuffer = previous;
   gt->dirtyLines = dirty;
   gt->rows = rows;
   gt->cols = cols;
   gt->cursorDirty = 1;

   return 1;
}

/* The start of a screen: the standard handles, the colors of SetColor() and 25 x 80 cells */
static void gt_base_Init( GT_BASE *gt, int inputHandle, int outputHandle, int errorHandle )
{
   gt->inputHandle = inputHandle;
   gt->outputHandle = outputHandle;
   gt->errorHandle = errorHandle;
   gt->cursorStyle = 1;
   gt->blink = 1;
   gt->colors[0] = 7;
   gt->colors[1] = 0x70;
   gt->colors[2] = 0;
   gt->colors[3] = 0;
   gt->colors[4] = 0x70;
   gt->colorCount = 5;
   gt->foreground = GT_RGB_DEFAULT;
   gt->background = GT_RGB_DEFAULT;
   gt->funcs->Resize( gt, 25, 80 );
}

/* Release the blocks and the cargo of gtInfo() */
static void gtReleaseItems( GT_BASE *gt )
{
   ITEM *filter = gt->inkeyFilterBlock;
   ITEM *reader = gt->inkeyReadBlock;
   ITEM *resize = gt->resizeBlock;
   ITEM *cargo = gt->cargo;

   gt->inkeyFilterBlock = NULL;
   gt->inkeyReadBlock = NULL;
   gt->resizeBlock = NULL;
   gt->cargo = NULL;

   ItemRelease( filter );
   ItemRelease( reader );
   ItemRelease( resize );
   ItemRelease( cargo );
}

/* Release a screen */
static void gt_base_Exit( GT_BASE *gt )
{
   gtReleaseItems( gt );
   if( gt->inkeyText )
      xfree( gt->inkeyText );

   if( gt->savedScreen )
      xfree( gt->savedScreen );

   if( gt->screenBuffer )
   {
      xfree( gt->screenBuffer );
      xfree( gt->prevBuffer );
      xfree( gt->dirtyLines );
   }

   xfree( gt->funcs );
   xfree( gt );
}

/* Do two cells look the same? */
static int gtCellEqual( const GT_CELL *a, const GT_CELL *b )
{
   if( a->character != b->character || a->color != b->color || a->attr != b->attr )
      return 0;

   return a->foreground == b->foreground && a->background == b->background;
}

/* Draw the changed parts of the dirty lines; gaps up to redrawMax equal cells are drawn with them */
static void gt_base_RedrawDiff( GT_BASE *gt )
{
   int row, col, first, last;
   size_t offset, size;

   for( row = 0; row < gt->rows; ++row )
   {
      if( !gt->dirtyLines[row] )
         continue;

      offset = ( size_t )row * gt->cols;
      col = 0;
      while( col < gt->cols )
      {
         if( gtCellEqual( &gt->screenBuffer[offset + col], &gt->prevBuffer[offset + col] ) )
         {
            ++col;
            continue;
         }

         first = col++;
         last = col;
         while( col < gt->cols )
         {
            if( !gtCellEqual( &gt->screenBuffer[offset + col], &gt->prevBuffer[offset + col] ) )
               last = col + 1;
            else if( col - last >= gt->redrawMax )
               break;

            ++col;
         }

         col = last;
         gt->funcs->Redraw( gt, row, first, col - first );
         if( gt->outputError )
            return;

         size = ( size_t )( col - first ) * sizeof( GT_CELL );
         memcpy( &gt->prevBuffer[offset + first], &gt->screenBuffer[offset + first], size );
      }

      gt->dirtyLines[row] = 0;
   }
}

/* Show the changes */
static void gt_base_Refresh( GT_BASE *gt )
{
   gt->funcs->RedrawDiff( gt );
}

/* The base driver has no device to draw on */
static void gt_base_Redraw( GT_BASE *gt, int row, int col, int count )
{
   UNUSED( gt );
   UNUSED( row );
   UNUSED( col );
   UNUSED( count );
}

/* Show the changes unless DispBegin() holds them */
static void gt_base_Flush( GT_BASE *gt )
{
   if( gt->dispCount == 0 )
      gt->funcs->Refresh( gt );
}

/* The base driver has no bell */
static void gt_base_Bell( GT_BASE *gt )
{
   UNUSED( gt );
}

/* Before the program gives the screen to another program */
static int gt_base_Suspend( GT_BASE *gt )
{
   gt->funcs->Refresh( gt );

   return 1;
}

/* After another program used the screen: everything is drawn again */
static int gt_base_Resume( GT_BASE *gt )
{
   memset( gt->prevBuffer, 0xFF, ( size_t )gt->rows * gt->cols * sizeof( GT_CELL ) );
   memset( gt->dirtyLines, 1, ( size_t )gt->rows );
   gt->screenActive = 1;
   gt->cursorDirty = 1;
   gt->funcs->Refresh( gt );

   return !gt->outputError;
}

/* The base driver cannot change the screen size */
static int gt_base_SetMode( GT_BASE *gt, int rows, int cols )
{
   return rows == gt->rows && cols == gt->cols;
}

/* The name of the base driver */
static const char *gt_base_Version( GT_BASE *gt, int type )
{
   UNUSED( gt );
   UNUSED( type );

   return "NUL";
}

/* The base driver has no keyboard */
static int gt_base_ReadKey( GT_BASE *gt, int eventMask )
{
   UNUSED( gt );
   UNUSED( eventMask );

   return 0;
}

/* The screen size */
static void gt_base_GetSize( GT_BASE *gt, int *rows, int *cols )
{
   *rows = gt->rows;
   *cols = gt->cols;
}

/* Move the cursor */
static void gt_base_SetPos( GT_BASE *gt, int row, int col )
{
   gt->cursorDirty = 1;
   gt->row = row;
   gt->col = col;
}

/* Set the cursor shape */
static void gt_base_SetCursorStyle( GT_BASE *gt, int style )
{
   gt->cursorDirty = 1;
   gt->cursorStyle = style;
}

/* Forget the changes that were not shown */
static void gt_base_SemiCold( GT_BASE *gt )
{
   memset( gt->dirtyLines, 0, ( size_t )gt->rows );
}

/* Draw an area again, for example after another window covered it */
static void gt_base_ExposeArea( GT_BASE *gt, int top, int left, int bottom, int right )
{
   int row, col, swap;

   if( top > bottom )
   {
      swap = top;
      top = bottom;
      bottom = swap;
   }

   if( left > right )
   {
      swap = left;
      left = right;
      right = swap;
   }

   top = IIF( top < 0, 0, top );
   left = IIF( left < 0, 0, left );
   bottom = IIF( bottom >= gt->rows, gt->rows - 1, bottom );
   right = IIF( right >= gt->cols, gt->cols - 1, right );
   for( row = top; row <= bottom; ++row )
   {
      for( col = left; col <= right; ++col )
         memset( &gt->prevBuffer[( size_t )row * gt->cols + col], 0xFF, sizeof( GT_CELL ) );

      gt->dirtyLines[row] = 1;
   }
}

/* The cursor; its shape is 0 when it is outside the screen */
static void gt_base_GetScrCursor( GT_BASE *gt, int *row, int *col, int *style )
{
   *row = gt->row;
   *col = gt->col;
   *style = IIF( *row < 0 || *col < 0 || *row >= gt->rows || *col >= gt->cols, 0, gt->cursorStyle );
}

/* The color, attribute and character of a cell; 0 outside the screen */
static int gt_base_GetScrChar( GT_BASE *gt, int row, int col, int *color, uint8_t *attr, uint16_t *character )
{
   const GT_CELL *cell;

   if( row < 0 || row >= gt->rows || col < 0 || col >= gt->cols )
      return 0;

   cell = &gt->screenBuffer[( size_t )row * gt->cols + col];
   *color = cell->color;
   *attr = cell->attr;
   *character = cell->character;

   return 1;
}

/* DispBegin(): hold the changes */
static void gt_base_DispBegin( GT_BASE *gt )
{
   if( gt->dispCount < UINT_MAX )
      ++gt->dispCount;
}

/* DispEnd(): show the changes after the last DispEnd() */
static void gt_base_DispEnd( GT_BASE *gt )
{
   if( gt->dispCount )
      --gt->dispCount;

   gt->funcs->Flush( gt );
}

/* DispCount() */
static int gt_base_DispCount( GT_BASE *gt )
{
   return ( int )gt->dispCount;
}

/* SaveScreen(): the cells of an area, GT_SAVED_CELL bytes each; cells outside the screen are spaces */
static void gtSaveBuffer( GT_BASE *gt, int top, int left, int bottom, int right, unsigned char *buffer )
{
   GT_CELL cell;
   int row, col;

   for( row = top; row <= bottom; ++row )
   {
      for( col = left; col <= right; ++col )
      {
         cell.character = ' ';
         cell.color = 7;
         cell.attr = 0;
         cell.foreground = GT_RGB_DEFAULT;
         cell.background = GT_RGB_DEFAULT;
         if( row < gt->rows && col < gt->cols )
            cell = gt->screenBuffer[( size_t )row * gt->cols + col];

         *buffer++ = ( unsigned char )cell.character;
         *buffer++ = ( unsigned char )( cell.character >> 8 );
         *buffer++ = cell.color;
         *buffer++ = cell.attr;
         *buffer++ = ( unsigned char )cell.foreground;
         *buffer++ = ( unsigned char )( cell.foreground >> 8 );
         *buffer++ = ( unsigned char )( cell.foreground >> 16 );
         *buffer++ = ( unsigned char )( cell.foreground >> 24 );
         *buffer++ = ( unsigned char )cell.background;
         *buffer++ = ( unsigned char )( cell.background >> 8 );
         *buffer++ = ( unsigned char )( cell.background >> 16 );
         *buffer++ = ( unsigned char )( cell.background >> 24 );
      }
   }
}

/* A color of a saved cell: 4 bytes, low byte first */
static uint32_t gtSavedRgb( const unsigned char *bytes )
{
   uint32_t value = ( uint32_t )bytes[0] | ( ( uint32_t )bytes[1] << 8 );

   return value | ( ( uint32_t )bytes[2] << 16 ) | ( ( uint32_t )bytes[3] << 24 );
}

/* RestScreen(): put saved cells back; cells outside the screen are skipped */
static void gtRestBuffer( GT_BASE *gt, int top, int left, int bottom, int right, const unsigned char *buffer )
{
   int row, col;
   int lastRow = IIF( bottom < gt->rows, bottom, gt->rows - 1 );
   int lastCol = IIF( right < gt->cols, right, gt->cols - 1 );
   size_t width = ( size_t )right - left + 1;

   for( row = top; row <= lastRow; ++row )
   {
      for( col = left; col <= lastCol; ++col )
      {
         const unsigned char *cell = buffer + ( ( size_t )( row - top ) * width + col - left ) * GT_SAVED_CELL;
         uint16_t character = ( uint16_t )( cell[0] | ( ( unsigned int )cell[1] << 8 ) );
         uint32_t foreground = gtSavedRgb( cell + 4 );
         uint32_t background = gtSavedRgb( cell + 8 );

         gt->funcs->PutChar( gt, row, col, cell[2], cell[3], character );
         if( foreground != GT_RGB_DEFAULT || background != GT_RGB_DEFAULT )
         {
            GT_CELL *target = &gt->screenBuffer[( size_t )row * gt->cols + col];

            target->foreground = foreground;
            target->background = background;
         }
      }
   }
}

/* GT_INKEYFILTER, GT_INKEYREAD and GT_RESIZEBLOCK: the old block; a new block or NIL replaces it */
static int gtInfoBlock( GT_INFO *info, ITEM **slot )
{
   if( !info->result )
      info->result = ItemNew( NULL );

   if( *slot )
      ItemCopy( info->result, *slot );
   else
      ItemClear( info->result );

   if( info->newValue && ( IS_BLOCK( info->newValue ) || IS_NIL( info->newValue ) ) )
   {
      ITEM *previous = *slot;

      *slot = IIF( IS_BLOCK( info->newValue ), ItemNew( info->newValue ), NULL );
      ItemRelease( previous );
   }

   return 1;
}

/* GT_CARGO: the old value; a new value replaces it */
static int gtInfoCargo( GT_BASE *gt, GT_INFO *info )
{
   if( !info->result )
      info->result = ItemNew( NULL );

   if( gt->cargo )
      ItemCopy( info->result, gt->cargo );
   else
      ItemClear( info->result );

   if( info->newValue )
   {
      if( !gt->cargo )
         gt->cargo = ItemNew( info->newValue );
      else
         ItemCopy( gt->cargo, info->newValue );
   }

   return 1;
}

/* GT_EXPOSEAREA: { nTop, nLeft, nBottom, nRight } is drawn again */
static int gtInfoArea( GT_BASE *gt, GT_INFO *info )
{
   ITEM *area = info->newValue;
   int64_t values[4];
   size_t index;

   info->result = ItemPutL( info->result, 0 );
   if( !area || !IS_ARRAY( area ) || ArrayLen( area ) != 4 )
      return 1;

   for( index = 0; index < 4; ++index )
   {
      ITEM *item = ArrayGetItemPtr( area, index + 1 );

      if( !IS_NUMERIC( item ) || ItemGetNInt( item ) < INT_MIN || ItemGetNInt( item ) > INT_MAX )
         return 1;

      values[index] = ItemGetNInt( item );
   }

   gt->funcs->ExposeArea( gt, ( int )values[0], ( int )values[1], ( int )values[2], ( int )values[3] );
   info->result = ItemPutL( info->result, 1 );

   return 1;
}

/* GT_GETWIN: { nRow, nCol, nCursor, nMaxRow, nMaxCol, cScreen, NIL } of the whole screen;
   GT_NEWWIN clears the screen first */
static int gtInfoGetWin( GT_BASE *gt, int type, GT_INFO *info )
{
   size_t length;
   char *buffer;

   if( type == GT_NEWWIN )
   {
      gt->funcs->DispBegin( gt );
      gt->funcs->Scroll( gt, 0, 0, gt->rows - 1, gt->cols - 1, gt->colors[gt->colorIndex], ' ', 0, 0 );
      gt->funcs->SetPos( gt, 0, 0 );
      gt->funcs->SetCursorStyle( gt, SC_NORMAL );
      gt->funcs->DispEnd( gt );
   }

   length = ( size_t )gt->rows * gt->cols * GT_SAVED_CELL;
   buffer = ( char * )xgrab( length + 1 );

   gtSaveBuffer( gt, 0, 0, gt->rows - 1, gt->cols - 1, ( unsigned char * )buffer );
   buffer[length] = '\0';
   if( !info->result )
      info->result = ItemNew( NULL );

   ArrayNew( info->result, 7 );
   ArraySetNI( info->result, 1, gt->row );
   ArraySetNI( info->result, 2, gt->col );
   ArraySetNI( info->result, 3, gt->cursorStyle );
   ArraySetNI( info->result, 4, gt->rows - 1 );
   ArraySetNI( info->result, 5, gt->cols - 1 );
   ItemPutCLPtr( ArrayGetItemPtr( info->result, 6 ), buffer, length );

   return 1;
}

/* GT_SETWIN: the screen of GT_GETWIN back; .F. for an array that is not one */
static int gtInfoSetWin( GT_BASE *gt, GT_INFO *info )
{
   ITEM *state = info->newValue;
   int64_t values[5];
   size_t index, rows, cols;
   ITEM *buffer;
   const unsigned char *cells;

   info->result = ItemPutL( info->result, 0 );
   if( !state || !IS_ARRAY( state ) || ArrayLen( state ) != 7 )
      return 1;

   for( index = 0; index < 5; ++index )
   {
      ITEM *item = ArrayGetItemPtr( state, index + 1 );

      if( !IS_NUMERIC( item ) )
         return 1;

      values[index] = ItemGetNInt( item );
   }

   if( values[0] < INT_MIN || values[0] > INT_MAX || values[1] < INT_MIN || values[1] > INT_MAX )
      return 1;

   if( values[2] < SC_NONE || values[2] > SC_SPECIAL2 )
      return 1;

   if( values[3] < 0 || values[3] >= INT_MAX || values[4] < 0 || values[4] >= INT_MAX )
      return 1;

   rows = ( size_t )values[3] + 1;
   cols = ( size_t )values[4] + 1;
   buffer = ArrayGetItemPtr( state, 6 );
   if( rows > SIZE_MAX / GT_SAVED_CELL / cols || !IS_STRING( buffer ) )
      return 1;

   if( ItemGetCLen( buffer ) != rows * cols * GT_SAVED_CELL )
      return 1;

   cells = ( const unsigned char * )ItemGetCPtr( buffer );
   gt->funcs->DispBegin( gt );
   gtRestBuffer( gt, 0, 0, ( int )values[3], ( int )values[4], cells );
   gt->funcs->SetPos( gt, ( int )values[0], ( int )values[1] );
   gt->funcs->SetCursorStyle( gt, ( int )values[2] );
   gt->funcs->DispEnd( gt );
   info->result = ItemPutL( info->result, gt->outputError == 0 );

   return 1;
}

/* gtInfo() questions every driver answers the same way; 0 for a question the base driver does not know */
static int gt_base_Info( GT_BASE *gt, int type, GT_INFO *info )
{
   int console;

   switch( type )
   {
   case GT_INKEYFILTER:
      return gtInfoBlock( info, &gt->inkeyFilterBlock );

   case GT_INKEYREAD:
      return gtInfoBlock( info, &gt->inkeyReadBlock );

   case GT_RESIZEBLOCK:
      return gtInfoBlock( info, &gt->resizeBlock );

   case GT_CARGO:
      return gtInfoCargo( gt, info );

   case GT_COMPATBUFFER:
      info->result = ItemPutL( info->result, gt->compatBuffer );
      if( info->newValue && IS_LOGICAL( info->newValue ) )
         gt->funcs->SetFlag( gt, type, ItemGetL( info->newValue ) );

      return 1;

   case GT_REDRAWMAX:
      info->result = ItemPutNI( info->result, gt->redrawMax );
      if( info->newValue && IS_NUMERIC( info->newValue ) )
      {
         double number = ItemGetND( info->newValue );

         if( isfinite( number ) && number >= 0 && number <= INT_MAX )
            gt->funcs->SetFlag( gt, type, ( int )number );
      }

      return 1;

   case GT_STDOUTCON:
   case GT_STDERRCON:
      console = IIF( type == GT_STDOUTCON, gt->stdoutConsole, gt->stderrConsole );
      info->result = ItemPutL( info->result, console );
      if( info->newValue && IS_LOGICAL( info->newValue ) )
         gt->funcs->SetFlag( gt, type, ItemGetL( info->newValue ) );

      return 1;

   case GT_EXPOSEAREA:
      return gtInfoArea( gt, info );

   case GT_NEWWIN:
   case GT_GETWIN:
      return gtInfoGetWin( gt, type, info );

   case GT_SETWIN:
      return gtInfoSetWin( gt, info );

   default:
      return 0;
   }
}

/* Parses one color of a color string ("W+/B") up to a comma or the end; the result is -1 for an
   invalid character, otherwise whether a color was given */
static int gtColorParse( const unsigned char **text, int *color )
{
   const unsigned char *p = *text;
   int part = 0;
   int seen = 0;
   int ch, value;

   *color = 0;
   while( *p && *p != ',' )
   {
      ch = toupper( *p++ );
      if( isspace( ch ) )
         continue;

      seen = 1;
      switch( ch )
      {
      case '/':
         part = 1;
         break;

      case '*':
         *color |= 128;
         break;

      case '+':
         *color |= 8;
         break;

      case 'N':
         *color &= IIF( part, ~0x70, ~7 );
         break;

      case 'B':
         *color |= IIF( part, 0x10, 1 );
         break;

      case 'G':
         *color |= IIF( part, 0x20, 2 );
         break;

      case 'R':
         *color |= IIF( part, 0x40, 4 );
         break;

      case 'W':
         *color |= IIF( part, 0x70, 7 );
         break;

      case 'I':
         *color = ( *color & 0x88 ) | 0x70;
         part = 1;
         break;

      case 'X':
         *color &= 0x88;
         break;

      default:
         if( ch < '0' || ch > '9' )
            return -1;

         /* A color number: the background after '/', else the foreground */
         value = ch - '0';
         while( *p >= '0' && *p <= '9' )
            value = ( value * 10 + *p++ - '0' ) & 15;

         if( part )
            *color = ( *color & 0x0F ) | ( ( value & 15 ) << 4 );
         else
            *color = ( *color & 0xF0 ) | ( value & 15 );
      }
   }

   *text = p;

   return seen;
}

/* UTF-8 text of an item as UTF-16 cells, in an xgrab() buffer */
static uint16_t *gtAlertText( const GT_BASE *gt, const ITEM *item, int *length )
{
   const unsigned char *source = ( const unsigned char * )ItemGetCPtr( item );
   size_t size = ItemGetCLen( item );
   size_t offset = 0;
   uint16_t *text = ( uint16_t * )xgrab( ( size + 1 ) * sizeof( uint16_t ) );

   *length = 0;
   while( offset < size )
      text[( *length )++] = gtNextCharacter( gt, source, size, &offset );

   return text;
}

/* Lays the box out for the current screen size and saves the screen under it. Lines are split
   at '\n' and wrapped at a space when they are wider than the screen. */
static void gtAlertLayout( GT_BASE *gt, GT_ALERT *alert )
{
   int maxWidth = IIF( gt->cols > 5, gt->cols - 4, 1 );
   int maxLines = IIF( gt->rows > 5, gt->rows - 4, 1 );
   int start = 0;
   int width = alert->optionWidth;
   int height, index, first;

   alert->lineCount = 0;
   while( start <= alert->textLength && alert->lineCount < maxLines )
   {
      int end = start;
      int length;

      while( end < alert->textLength && alert->text[end] != '\n' )
         ++end;

      length = end - start;
      if( length > maxWidth )
      {
         for( length = maxWidth; length > 0 && alert->text[start + length] != ' '; --length )
            ;

         if( length == 0 )
            length = maxWidth;

         end = start + length - IIF( alert->text[start + length] == ' ', 0, 1 );
      }

      alert->lines[alert->lineCount] = alert->text + start;
      alert->lineLength[alert->lineCount++] = length;
      width = IIF( length > width, length, width );
      start = end + 1;
   }

   width = IIF( width > maxWidth, maxWidth, width );
   height = alert->lineCount + 4;
   alert->top = IIF( gt->rows > height, ( gt->rows - height ) / 2, 0 );
   alert->left = IIF( gt->cols > width + 4, ( gt->cols - width - 4 ) / 2, 0 );
   alert->bottom = alert->top + height - 1;
   alert->right = alert->left + width + 3;

   /* The options are centred in the box, two spaces apart */
   first = alert->left + 2 + IIF( width > alert->optionWidth, ( width - alert->optionWidth ) / 2, 0 );
   for( index = 0; index < alert->optionCount; ++index )
   {
      if( index == 0 )
         alert->optionCol[index] = first;
      else
         alert->optionCol[index] = alert->optionCol[index - 1] + alert->optionLength[index - 1] + 4;
   }

   xfree( alert->saved );
   alert->saved = ( unsigned char * )xgrab( ( size_t )height * ( width + 4 ) * GT_SAVED_CELL );
   gtSaveBuffer( gt, alert->top, alert->left, alert->bottom, alert->right, alert->saved );
}

/* The frame character of a cell of a box: 0 to 7 clockwise from the top left corner, 8 inside */
static int gtFrameIndex( int row, int col, int top, int left, int bottom, int right )
{
   if( row == top )
   {
      if( col == left )
         return 0;

      return IIF( col == right, 2, 1 );
   }

   if( row == bottom )
   {
      if( col == left )
         return 6;

      return IIF( col == right, 4, 5 );
   }

   if( col == left )
      return 7;

   return IIF( col == right, 3, 8 );
}

/* Draw the box, the message lines and the options; the chosen option is highlighted */
static void gtAlertDraw( GT_BASE *gt, const GT_ALERT *alert )
{
   static const uint16_t frame[9] = { 0x250C, 0x2500, 0x2510, 0x2502, 0x2518, 0x2500, 0x2514, 0x2502, ' ' };
   int row, col, index, i;

   gt->funcs->DispBegin( gt );
   for( row = alert->top; row <= alert->bottom; ++row )
   {
      for( col = alert->left; col <= alert->right; ++col )
      {
         index = gtFrameIndex( row, col, alert->top, alert->left, alert->bottom, alert->right );
         gt->funcs->PutChar( gt, row, col, alert->colorNormal, ( uint8_t )IIF( index == 8, 0, 1 ), frame[index] );
      }
   }

   /* Centred lines, then the options below an empty line */
   for( i = 0; i < alert->lineCount; ++i )
   {
      int first = alert->left + 2 + ( alert->right - alert->left - 3 - alert->lineLength[i] ) / 2;

      for( col = 0; col < alert->lineLength[i]; ++col )
         gt->funcs->PutChar( gt, alert->top + 1 + i, first + col, alert->colorNormal, 0, alert->lines[i][col] );
   }

   for( i = 0; i < alert->optionCount; ++i )
   {
      int color = IIF( i == alert->choice, alert->colorHigh, alert->colorNormal );

      for( col = 0; col < alert->optionLength[i] + 2 && alert->optionCol[i] + col < alert->right - 1; ++col )
      {
         uint16_t character = IIF( col == 0 || col > alert->optionLength[i], ' ', alert->options[i][col - 1] );

         gt->funcs->PutChar( gt, alert->bottom - 1, alert->optionCol[i] + col, color, 0, character );
      }
   }

   gt->funcs->DispEnd( gt );
}

/* The option under the mouse (from 1); 0 when there is none */
static int gtAlertClicked( GT_BASE *gt, const GT_ALERT *alert )
{
   int row, col, index;

   gt->funcs->MouseGetPos( gt, &row, &col );
   mouseHold( &row, &col );
   if( row != alert->bottom - 1 )
      return 0;

   for( index = 0; index < alert->optionCount; ++index )
   {
      if( col >= alert->optionCol[index] && col < alert->optionCol[index] + alert->optionLength[index] + 2 )
         return index + 1;
   }

   return 0;
}

/* The option whose first letter is the key, without case and the same with every locale (from
   1); 0 when there is none. A letter beyond ASCII comes as a Unicode key, as in GtKeyChar(). */
static int gtAlertLetter( const GT_ALERT *alert, int key )
{
   uint32_t letter = 0;
   int      index;

   if( key >= 32 && key < 127 )
      letter = ( uint32_t )key;
   else if( INKEY_ISUNICODE( key ) )
      letter = ( uint32_t )INKEY_VALUE( key );

   if( !letter )
      return 0;

   letter = transformUpper( letter );
   for( index = 0; index < alert->optionCount; ++index )
   {
      if( alert->optionLength[index] == 0 )
         continue;

      if( transformUpper( alert->options[index][0] ) == letter )
         return index + 1;
   }

   return 0;
}

/* Alert(): a box in the centre of the screen. After K_RESIZE the old screen comes back and the
   box is laid out again for the new size, so it stays in the centre of a resized window. */
static int gt_base_Alert( GT_BASE *gt, ITEM *message, ITEM *options, int colorNormal, int colorHigh, double delay )
{
   static const uint16_t okText[] = { 'O', 'k' };
   GT_ALERT alert;
   int cursorRow, cursorCol, cursorStyle, key, index;
   int result = -1;

   memset( &alert, 0, sizeof( alert ) );
   alert.colorNormal = colorNormal;
   alert.colorHigh = colorHigh;
   alert.text = gtAlertText( gt, message, &alert.textLength );
   alert.lines = ( const uint16_t ** )xgrab( ( ( size_t )alert.textLength + 1 ) * sizeof( uint16_t * ) );
   alert.lineLength = ( int * )xgrab( ( ( size_t )alert.textLength + 1 ) * sizeof( int ) );

   alert.optionCount = IIF( options && IS_ARRAY( options ), ( int )ArrayLen( options ), 0 );
   index = IIF( alert.optionCount, alert.optionCount, 1 );
   alert.options = ( uint16_t ** )xgrab( ( size_t )index * sizeof( uint16_t * ) );
   alert.optionLength = ( int * )xgrab( ( size_t )index * sizeof( int ) );
   alert.optionCol = ( int * )xgrab( ( size_t )index * sizeof( int ) );
   for( index = 0; index < alert.optionCount; ++index )
   {
      const ITEM *option = ArrayGetItemPtr( options, ( size_t )index + 1 );

      alert.options[index] = gtAlertText( gt, option, &alert.optionLength[index] );
   }

   if( alert.optionCount == 0 )
   {
      alert.options[0] = ( uint16_t * )okText;
      alert.optionLength[0] = 2;
      alert.optionCount = 1;
   }

   for( index = 0; index < alert.optionCount; ++index )
      alert.optionWidth += alert.optionLength[index] + 2 + IIF( index, 2, 0 );

   gt->funcs->GetScrCursor( gt, &cursorRow, &cursorCol, &cursorStyle );
   gt->funcs->SetCursorStyle( gt, SC_NONE );
   gtAlertLayout( gt, &alert );
   gtAlertDraw( gt, &alert );

   while( result < 0 )
   {
      /* The timeout and Escape give 0 */
      key = gt->funcs->InkeyGet( gt, 1, delay, INKEY_KEYBOARD | INKEY_LDOWN | INKEY_GTEVENT );
      switch( key )
      {
      case 0:
      case K_ESC:
         result = 0;
         break;

      case K_ENTER:
      case K_SPACE:
         result = alert.choice + 1;
         break;

      case K_LEFT:
      case K_SH_TAB:
         alert.choice = IIF( alert.choice > 0, alert.choice - 1, alert.optionCount - 1 );
         gtAlertDraw( gt, &alert );
         break;

      case K_RIGHT:
      case K_TAB:
         alert.choice = IIF( alert.choice < alert.optionCount - 1, alert.choice + 1, 0 );
         gtAlertDraw( gt, &alert );
         break;

      case K_LBUTTONDOWN:
         index = gtAlertClicked( gt, &alert );
         if( index > 0 )
            result = index;
         break;

      case K_RESIZE:
         gtRestBuffer( gt, alert.top, alert.left, alert.bottom, alert.right, alert.saved );
         gtAlertLayout( gt, &alert );
         gtAlertDraw( gt, &alert );
         break;

      default:
         /* The first letter of an option chooses it */
         index = gtAlertLetter( &alert, key );
         if( index > 0 )
            result = index;
         break;
      }
   }

   gtRestBuffer( gt, alert.top, alert.left, alert.bottom, alert.right, alert.saved );
   gt->funcs->SetCursorStyle( gt, cursorStyle );
   gt->funcs->SetPos( gt, cursorRow, cursorCol );
   gt->funcs->Flush( gt );

   for( index = 0; index < alert.optionCount && alert.options[0] != okText; ++index )
      xfree( alert.options[index] );

   xfree( alert.options );
   xfree( alert.optionLength );
   xfree( alert.optionCol );
   xfree( alert.lines );
   xfree( alert.lineLength );
   xfree( alert.text );
   xfree( alert.saved );

   return result;
}

/* GT_COMPATBUFFER, GT_REDRAWMAX, GT_STDOUTCON and GT_STDERRCON; returns the previous value */
static int gt_base_SetFlag( GT_BASE *gt, int type, int value )
{
   int previous = 0;

   if( type == GT_COMPATBUFFER )
   {
      previous = gt->compatBuffer;
      gt->compatBuffer = value != 0;
   }
   else if( type == GT_REDRAWMAX )
   {
      previous = gt->redrawMax;
      gt->redrawMax = value;
   }
   else if( type == GT_STDOUTCON )
   {
      previous = gt->stdoutConsole;
      gt->stdoutConsole = value != 0;
   }
   else if( type == GT_STDERRCON )
   {
      previous = gt->stderrConsole;
      gt->stderrConsole = value != 0;
   }

   return previous;
}

/* Is there a mouse? */
static int gt_base_mouse_IsPresent( GT_BASE *gt )
{
   return gt->mousePresent;
}

/* The mouse position */
static void gt_base_mouse_GetPos( GT_BASE *gt, int *row, int *col )
{
   *row = gt->mouseRow;
   *col = gt->mouseCol;
}

/* Move the mouse */
static void gt_base_mouse_SetPos( GT_BASE *gt, int row, int col )
{
   gt->mouseRow = row;
   gt->mouseCol = col;
}

/* The double click time in milliseconds */
static int gt_base_mouse_GetDoubleClickSpeed( GT_BASE *gt )
{
   return gt->mouseDoubleClickSpeed;
}

/* The number of mouse buttons */
static int gt_base_mouse_CountButton( GT_BASE *gt )
{
   return gt->mouseButtonCount;
}

/* Is mouse button 0 (left), 1 (right) or 2 (middle) down? */
static int gt_base_mouse_ButtonState( GT_BASE *gt, int button )
{
   return button >= 0 && button < 3 && ( gt->mouseButtons & ( 1u << button ) ) != 0;
}

/* The base driver has no mouse pointer to show or hide */
static void gt_base_mouse_SetCursor( GT_BASE *gt, int visible )
{
   UNUSED( gt );
   UNUSED( visible );
}

/* The base driver draws no graphics */
static int gt_base_gfPrimitive( GT_BASE *gt, int type, int top, int left, int bottom, int right, int color )
{
   UNUSED( gt );
   UNUSED( type );
   UNUSED( top );
   UNUSED( left );
   UNUSED( bottom );
   UNUSED( right );
   UNUSED( color );

   return 0;
}

/* The base driver draws no text in graphics */
static void gt_base_gfText( GT_BASE *gt, int top, int left, const char *text, int color, int size, int width )
{
   UNUSED( gt );
   UNUSED( top );
   UNUSED( left );
   UNUSED( text );
   UNUSED( color );
   UNUSED( size );
   UNUSED( width );
}

/* The base driver has only the 16 colors of the palette */
static int gt_base_TrueColor( GT_BASE *gt )
{
   UNUSED( gt );

   return 0;
}

/* Put a character in a palette color; a 24-bit color of the cell is cleared */
static int gt_base_PutChar( GT_BASE *gt, int row, int col, int color, uint8_t attr, uint16_t character )
{
   GT_CELL *cell;
   int same;

   if( row < 0 || row >= gt->rows || col < 0 || col >= gt->cols )
      return 0;

   cell = &gt->screenBuffer[( size_t )row * gt->cols + col];
   gt->screenActive = 1;
   gt->dirtyLines[row] = 1;

   same = cell->character == character && cell->color == color && cell->attr == attr;
   if( !same || cell->foreground != GT_RGB_DEFAULT || cell->background != GT_RGB_DEFAULT )
   {
      cell->character = character;
      cell->color = ( uint8_t )color;
      cell->attr = attr;
      cell->foreground = GT_RGB_DEFAULT;
      cell->background = GT_RGB_DEFAULT;
   }

   return 1;
}

/* Put a character in 24-bit colors */
static int gtPutCharExt( GT_BASE *gt, int row, int col, uint8_t attr, uint16_t character,
                           uint32_t foreground, uint32_t background )
{
   GT_CELL *cell;

   if( row < 0 || row >= gt->rows || col < 0 || col >= gt->cols )
      return 0;

   cell = &gt->screenBuffer[( size_t )row * gt->cols + col];
   gt->screenActive = 1;
   gt->dirtyLines[row] = 1;
   cell->character = character;
   cell->color = ( uint8_t )gt->colors[gt->colorIndex];
   cell->attr = attr;
   cell->foreground = foreground;
   cell->background = background;

   return 1;
}

/* Put a character in the current color: SetColorExt() when it is set, else SetColor() */
static int gtPutCurrent( GT_BASE *gt, int row, int col, uint8_t attr, uint16_t character )
{
   if( gt->foreground != GT_RGB_DEFAULT )
      return gtPutCharExt( gt, row, col, attr, character, gt->foreground, gt->background );

   return gt->funcs->PutChar( gt, row, col, gt->colors[gt->colorIndex], attr, character );
}

/* Scroll an area by rows and cols; the cells that come in get the character and the color */
static void gt_base_Scroll( GT_BASE *gt, int top, int left, int bottom, int right, int color, uint16_t character,
                        int rows, int cols )
{
   int row, col, first, last, step, sourceRow, sourceCol;
   int inside;
   GT_CELL cell;

   top = IIF( top < 0, 0, top );
   left = IIF( left < 0, 0, left );
   bottom = IIF( bottom >= gt->rows, gt->rows - 1, bottom );
   right = IIF( right >= gt->cols, gt->cols - 1, right );
   if( top > bottom || left > right )
      return;

   first = IIF( rows < 0, bottom, top );
   last = IIF( rows < 0, top - 1, bottom + 1 );
   step = IIF( rows < 0, -1, 1 );
   for( row = first; row != last; row += step )
   {
      col = IIF( cols < 0, right, left );
      while( col >= left && col <= right )
      {
         sourceRow = row + rows;
         sourceCol = col + cols;
         cell.character = character;
         cell.color = ( uint8_t )color;
         cell.attr = 0;
         cell.foreground = gt->foreground;
         cell.background = gt->background;

         inside = sourceRow >= top && sourceRow <= bottom && sourceCol >= left && sourceCol <= right;
         if( ( rows || cols ) && inside )
            cell = gt->screenBuffer[( size_t )sourceRow * gt->cols + sourceCol];

         gt->screenBuffer[( size_t )row * gt->cols + col] = cell;
         gt->screenActive = 1;
         gt->dirtyLines[row] = 1;
         col += IIF( cols < 0, -1, 1 );
      }
   }
}

/* The next character of a UTF-8 text as a screen cell; a character above U+FFFF becomes U+FFFD */
static uint16_t gtNextCharacter( const GT_BASE *gt, const unsigned char *text, size_t length, size_t *offset )
{
   uint32_t codepoint;

   UNUSED( gt );
   utf8Decode( ( const char * )text, length, offset, &codepoint );

   return ( uint16_t )IIF( codepoint <= 0xFFFF, codepoint, 0xFFFD );
}

/* A box of frame characters 0 to 7; frame[8] fills the inside when it is not 0 */
static int gt_base_Box( GT_BASE *gt, int top, int left, int bottom, int right, const uint16_t *frame,
                    uint32_t foreground, uint32_t background )
{
   int row, col, swap, maxRow, maxCol, index;
   int cursorRow = IIF( top < 0, 0, top + 1 );
   int cursorCol = IIF( left < 0, 0, left + 1 );

   if( top > bottom )
   {
      swap = top;
      top = bottom;
      bottom = swap;
   }

   if( left > right )
   {
      swap = left;
      left = right;
      right = swap;
   }

   maxRow = IIF( bottom < gt->rows, bottom, gt->rows - 1 );
   maxCol = IIF( right < gt->cols, right, gt->cols - 1 );
   /* a box partly above or left of the screen is cut; the loops start on the screen */
   for( row = MAX( top, 0 ); row <= maxRow; ++row )
   {
      for( col = MAX( left, 0 ); col <= maxCol; ++col )
      {
         /* A box of one row or one column is a line */
         if( top == bottom )
            index = 1;
         else if( left == right )
            index = 3;
         else
            index = gtFrameIndex( row, col, top, left, bottom, right );

         if( index == 8 && !frame[8] )
            continue;

         if( foreground == GT_RGB_DEFAULT )
            gtPutCurrent( gt, row, col, 1, frame[index] );
         else
            gtPutCharExt( gt, row, col, 1, frame[index], foreground, background );
      }
   }

   gt->funcs->SetPos( gt, cursorRow, cursorCol );
   gt->funcs->Flush( gt );

   return gt->outputError;
}

/* Scroll the whole screen up by one line in the current color */
static void gtScrollUp( GT_BASE *gt )
{
   gt->funcs->Scroll( gt, 0, 0, gt->rows - 1, gt->cols - 1, gt->colors[gt->colorIndex], ' ', 1, 0 );
}

/* Console output at the cursor: CR, LF, backspace, bell and tab work; the screen scrolls at the bottom */
static void gt_base_WriteCon( GT_BASE *gt, const char *text, size_t length )
{
   size_t i;
   int row = gt->row;
   int col = gt->col;
   int repeat;
   uint16_t ch;

   if( row < 0 )
      row = 0;
   else if( row >= gt->rows )
      row = gt->rows - 1;

   if( col < 0 || col >= gt->cols )
      col = 0;

   for( i = 0; i < length; )
   {
      ch = gtNextCharacter( gt, ( const unsigned char * )text, length, &i );
      repeat = 1;
      if( ch == '\r' )
         col = 0;
      else if( ch == '\n' )
      {
         col = 0;
         ++row;
      }
      else if( ch == '\b' )
      {
         if( col > 0 )
            --col;
         else if( row > 0 )
         {
            --row;
            col = gt->cols - 1;
         }

         gtPutCurrent( gt, row, col, 0, ' ' );
      }
      else if( ch == 7 )
         gt->funcs->Bell( gt );
      else
      {
         if( ch == '\t' )
         {
            repeat = 8 - col % 8;
            ch = ' ';
         }

         while( repeat-- )
         {
            gtPutCurrent( gt, row, col, 0, ch );
            if( ++col >= gt->cols )
            {
               col = 0;
               ++row;
            }

            if( row >= gt->rows )
            {
               gtScrollUp( gt );
               row = gt->rows - 1;
            }
         }
      }

      if( row >= gt->rows )
      {
         gtScrollUp( gt );
         row = gt->rows - 1;
      }
   }

   gt->funcs->SetPos( gt, row, col );
}

/* Add a key at the end of the keyboard buffer; a full buffer drops its last key */
static void gt_base_InkeyPut( GT_BASE *gt, int key )
{
   size_t position;

   if( !key )
      return;

   position = ( gt->inkeyHead + gt->inkeyCount ) % DEFAULT_INKEY_BUFSIZE;
   if( gt->inkeyCount == DEFAULT_INKEY_BUFSIZE )
      position = ( position + DEFAULT_INKEY_BUFSIZE - 1 ) % DEFAULT_INKEY_BUFSIZE;
   else
      ++gt->inkeyCount;

   gt->inkeyBuffer[position] = key;
}

/* Put a key in front of the keyboard buffer */
static void gt_base_InkeyIns( GT_BASE *gt, int key )
{
   if( !key )
      return;

   gt->inkeyHead = ( gt->inkeyHead + DEFAULT_INKEY_BUFSIZE - 1 ) % DEFAULT_INKEY_BUFSIZE;
   gt->inkeyBuffer[gt->inkeyHead] = key;
   if( gt->inkeyCount < DEFAULT_INKEY_BUFSIZE )
      ++gt->inkeyCount;
}

/* ---------------------------------------------------------------------------------------------
   Key codes: extended keys to the key codes of inkey.ch
   --------------------------------------------------------------------------------------------- */

/* Alt + a printable character */
static int inkeyAltCharacter( int key )
{
   int upper = IIF( key >= 'a' && key <= 'z', key - ( 'a' - 'A' ), key );

   if( upper >= 'A' && upper <= 'Z' )
      return inkeyAltLetter[upper - 'A'];

   if( key >= '1' && key <= '9' )
      return K_ALT_1 + key - '1';

   if( key == '0' )
      return K_ALT_0;

   switch( key )
   {
   case '-':
   case '_':
      return K_ALT_MINUS;

   case '=':
      return K_ALT_EQUALS;

   case '[':
   case '{':
      return K_ALT_OSB;

   case ']':
   case '}':
      return K_ALT_CSB;

   case '\\':
   case '|':
      return K_ALT_BACKSLASH;

   case ';':
      return K_ALT_SC;

   case '\'':
      return K_ALT_QUOTE;

   case ',':
      return K_ALT_COMMA;

   case '.':
      return K_ALT_PERIOD;

   case '/':
      return K_ALT_SLASH;

   case '`':
   case '~':
      return K_ALT_BACKQUOTE;

   default:
      return 0;
   }
}

/* Ctrl + a printable character */
static int inkeyCtrlCharacter( int key )
{
   int upper = IIF( key >= 'a' && key <= 'z', key - ( 'a' - 'A' ), key );

   if( upper >= 'A' && upper <= 'Z' )
      return upper - 'A' + K_CTRL_A;

   switch( key )
   {
   case '\'':
      return K_CTRL_G;

   case '-':
   case '_':
      return K_CTRL_PGUP;

   case '/':
      return K_CTRL_BS;

   case '?':
      return K_CTRL_QUESTION;

   case '2':
   case '@':
      return 259;

   case '3':
   case '[':
   case '{':
      return K_ESC;

   case '4':
   case '\\':
   case '|':
      return 28;

   case '5':
   case ']':
   case '}':
      return 29;

   case '6':
   case '^':
      return 30;

   case '7':
      return 31;

   case '8':
   case 127:
      return K_CTRL_BS;

   case '`':
   case '~':
      return K_ALT_BACKQUOTE;

   default:
      return 0;
   }
}

/* Alt or Ctrl + a key of the keypad; 0 for another key */
static int inkeyKeypad( int key, int flags )
{
   static const int ctrlDigit[10] = {
      K_CTRL_INS, K_CTRL_END, K_CTRL_DOWN, K_CTRL_PGDN, K_CTRL_LEFT,
      KP_CTRL_5, K_CTRL_RIGHT, K_CTRL_HOME, K_CTRL_UP, K_CTRL_PGUP
   };

   if( !( flags & KF_KEYPAD ) || !( flags & ( KF_ALT | KF_CTRL ) ) )
      return 0;

   if( key == KX_ENTER && ( flags & KF_ALT ) )
      return KP_ALT_ENTER;

   if( key == '+' )
      return IIF( flags & KF_ALT, KP_ALT_PLUS, KP_CTRL_PLUS );

   if( key == '-' )
      return IIF( flags & KF_ALT, KP_ALT_MINUS, KP_CTRL_MINUS );

   if( key == '*' )
      return IIF( flags & KF_ALT, KP_ALT_ASTERISK, KP_CTRL_ASTERISK );

   if( key == '/' )
      return IIF( flags & KF_ALT, KP_ALT_SLASH, KP_CTRL_SLASH );

   if( ( key == '.' || key == ',' ) && ( flags & KF_CTRL ) )
      return K_CTRL_DEL;

   if( key >= '0' && key <= '9' && ( flags & KF_CTRL ) )
      return ctrlDigit[key - '0'];

   return 0;
}

/* Alt or Ctrl + a character from 32 to 127; 0 when the character has no such key */
static int inkeyModified( int value, int flags )
{
   int translated = 0;

   if( value < 32 || value > 127 )
      return 0;

   if( flags & KF_ALT )
      translated = inkeyAltCharacter( value );

   if( translated == 0 && ( flags & KF_CTRL ) )
      translated = inkeyCtrlCharacter( value );

   return translated;
}

/* The key code of an extended key */
int inkeyKeyStd( int key )
{
   int flags, value, translated;

   if( !INKEY_ISEXT( key ) )
      return key;

   if( INKEY_ISMOUSEPOS( key ) )
      return K_MOUSEMOVE;

   if( INKEY_ISMOUSEKEY( key ) || INKEY_ISEVENT( key ) )
      return INKEY_VALUE( key );

   flags = INKEY_FLAGS( key );
   value = INKEY_VALUE( key );
   if( INKEY_ISKEY( key ) )
   {
      translated = inkeyKeypad( value, flags );
      if( translated )
         return translated;

      if( value > 0 && value <= ( int )( sizeof( inkeySpecial ) / sizeof( inkeySpecial[0] ) ) )
      {
         const INKEY_TRANSLATION *entry = &inkeySpecial[value - 1];

         if( ( flags & KF_ALT ) && entry->alt )
            return entry->alt;

         if( ( flags & KF_CTRL ) && entry->ctrl )
            return entry->ctrl;

         if( ( flags & KF_SHIFT ) && entry->shift )
            return entry->shift;

         return entry->plain;
      }

      translated = inkeyModified( value, flags );

      return IIF( translated, translated, value );
   }

   if( INKEY_ISCHAR( key ) || INKEY_ISUNICODE( key ) )
   {
      translated = inkeyModified( value, flags );
      if( translated )
         return translated;

      return IIF( value < 128, value, key );
   }

   return value;
}

/* The event kind of a key */
static int gtInkeyEvent( int key )
{
   int value = IIF( INKEY_ISEXT( key ), INKEY_VALUE( key ), key );

   if( INKEY_ISMOUSEPOS( key ) )
      return INKEY_MOVE;

   if( INKEY_ISEXT( key ) && !INKEY_ISMOUSEKEY( key ) && !INKEY_ISEVENT( key ) )
      return INKEY_KEYBOARD;

   switch( value )
   {
   case K_MOUSEMOVE:
   case K_NCMOUSEMOVE:
      return INKEY_MOVE;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
      return INKEY_LDOWN;

   case K_LBUTTONUP:
      return INKEY_LUP;

   case K_RBUTTONDOWN:
   case K_RDBLCLK:
      return INKEY_RDOWN;

   case K_RBUTTONUP:
      return INKEY_RUP;

   case K_MBUTTONDOWN:
   case K_MBUTTONUP:
   case K_MDBLCLK:
      return INKEY_MMIDDLE;

   case K_MWFORWARD:
   case K_MWBACKWARD:
   case K_MWLEFT:
   case K_MWRIGHT:
      return INKEY_MWHEEL;

   case K_RESIZE:
   case K_CLOSE:
   case K_GOTFOCUS:
   case K_LOSTFOCUS:
   case K_CONNECT:
   case K_DISCONNECT:
   case K_TERMINATE:
   case K_MENU:
      return INKEY_GTEVENT;

   default:
      return INKEY_KEYBOARD;
   }
}

/* The key when the event mask lets it through, as a key without INKEY_EXT; 0 otherwise */
static int gtInkeyFilter( int key, int mask )
{
   if( !( mask & gtInkeyEvent( key ) ) )
      return 0;

   return IIF( INKEY_ISEXT( key ) && !( mask & INKEY_EXT ), inkeyKeyStd( key ), key );
}

/* ---------------------------------------------------------------------------------------------
   Keyboard buffer
   --------------------------------------------------------------------------------------------- */

/* Read a key from the driver into the buffer */
static void gt_base_InkeyPoll( GT_BASE *gt )
{
   int key = gt->funcs->ReadKey( gt, INKEY_ALLEVENTS | INKEY_EXT );

   if( key == K_RESIZE )
      gt->funcs->Flush( gt );

   /* SET CANCEL ON: Alt+C ends the program */
   if( setCancel && key && inkeyKeyStd( key ) == K_ALT_C )
      quitRaise();

   if( key )
      gt->funcs->InkeyPut( gt, key );
}

/* Drop the first key: of the text of KEYBOARD, else of the buffer */
static void gtInkeyPop( GT_BASE *gt )
{
   if( gt->inkeyText )
   {
      if( ++gt->inkeyTextPos == gt->inkeyTextLength )
      {
         xfree( gt->inkeyText );
         gt->inkeyText = NULL;
         gt->inkeyTextLength = 0;
         gt->inkeyTextPos = 0;
      }
   }
   else
   {
      gt->inkeyHead = ( gt->inkeyHead + 1 ) % DEFAULT_INKEY_BUFSIZE;
      --gt->inkeyCount;
   }
}

/* The first key that the mask lets through; a key it stops is dropped */
static int gtInkeyPeek( GT_BASE *gt, int mask )
{
   int key;

   if( gt->inkeyText )
   {
      key = gt->inkeyText[gt->inkeyTextPos];
      if( key >= 128 )
         key = INKEY_NEW_UNICODE( key );
   }
   else if( gt->inkeyCount )
      key = gt->inkeyBuffer[gt->inkeyHead];
   else
      return 0;

   key = gtInkeyFilter( key, mask );
   if( !key )
      gtInkeyPop( gt );

   return key;
}

/* NextKey() */
static int gt_base_InkeyNext( GT_BASE *gt, int mask )
{
   gt->funcs->InkeyPoll( gt );

   return gtInkeyPeek( gt, mask );
}

/* LastKey() */
static int gt_base_InkeyLast( GT_BASE *gt, int mask )
{
   gt->funcs->InkeyPoll( gt );

   return gtInkeyFilter( gt->inkeyLast, mask );
}

/* Set LastKey(); returns the previous key */
static int gt_base_InkeySetLast( GT_BASE *gt, int key )
{
   int previous = gt->inkeyLast;

   gt->inkeyLast = key;

   return previous;
}

/* CLEAR TYPEAHEAD: the buffer and the text of KEYBOARD are emptied */
static void gt_base_InkeyReset( GT_BASE *gt )
{
   gt->inkeyHead = 0;
   gt->inkeyCount = 0;
   if( gt->inkeyText )
   {
      xfree( gt->inkeyText );
      gt->inkeyText = NULL;
   }

   gt->inkeyTextLength = 0;
   gt->inkeyTextPos = 0;
}

/* The characters of a UTF-8 text after the waiting ones (from pending, count of them) in a new buffer;
   with eol a line end is Enter. *total gets the length; NULL when there is nothing. */
static uint32_t *gtInkeyText( const uint32_t *pending, size_t waiting, const char *text, size_t length, int eol,
                              size_t *total )
{
   uint32_t *buffer;
   uint32_t previous = 0;
   uint32_t character;
   size_t offset = 0;
   size_t count = waiting;

   *total = 0;
   if( !text )
      length = 0;

   if( length > SIZE_MAX / sizeof( uint32_t ) - waiting || waiting + length == 0 )
      return NULL;

   buffer = ( uint32_t * )xgrabArray( waiting + length, sizeof( uint32_t ) );
   if( waiting )
      memcpy( buffer, pending, waiting * sizeof( uint32_t ) );

   while( offset < length )
   {
      if( !utf8Decode( text, length, &offset, &character ) )
         break;

      if( eol && character == '\n' )
      {
         /* CR LF is one Enter */
         if( previous == '\r' )
         {
            previous = 0;
            continue;
         }

         character = '\r';
      }

      buffer[count++] = character;
      previous = character;
   }

   if( count == 0 )
   {
      xfree( buffer );
      return NULL;
   }

   *total = count;

   return buffer;
}

/* The text of the keyboard is now buffer, of length characters */
static void gtInkeyTextSet( GT_BASE *gt, uint32_t *buffer, size_t length )
{
   if( gt->inkeyText )
      xfree( gt->inkeyText );

   gt->inkeyText = buffer;
   gt->inkeyTextLength = length;
   gt->inkeyTextPos = 0;
}

/* KEYBOARD: the characters of a UTF-8 text come as keys in place of the text still waiting; with eol
   a line end is Enter */
static void gt_base_InkeySetText( GT_BASE *gt, const char *text, size_t length, int eol )
{
   size_t    total;
   uint32_t *buffer = gtInkeyText( NULL, 0, text, length, eol, &total );

   gtInkeyTextSet( gt, buffer, total );
}

/* Paste: the characters of a UTF-8 text come as keys after the text still waiting, so a second paste
   does not replace the first; with eol a line end is Enter */
static void gt_base_InkeyAddText( GT_BASE *gt, const char *text, size_t length, int eol )
{
   size_t    waiting = IIF( gt->inkeyText, gt->inkeyTextLength - gt->inkeyTextPos, 0 );
   size_t    total;
   uint32_t *buffer;

   if( !text || !length )
      return;

   buffer = gtInkeyText( IIF( waiting, gt->inkeyText + gt->inkeyTextPos, NULL ), waiting, text, length, eol, &total );
   if( buffer )
      gtInkeyTextSet( gt, buffer, total );
}

/* Seconds of a monotonic clock; -1 when there is none */
static double gtInkeyTime( void )
{
#if OS_WINDOWS
   return ( double )GetTickCount64() / 1000.0;
#else
   struct timespec now;

   if( clock_gettime( CLOCK_MONOTONIC, &now ) != 0 )
      return -1.0;

   return ( double )now.tv_sec + ( double )now.tv_nsec / 1000000000.0;
#endif
}

/* Wait less than a second */
static void gtInkeySleep( double seconds )
{
#if OS_WINDOWS
   DWORD milliseconds = ( DWORD )( seconds * 1000.0 );

   Sleep( IIF( milliseconds > 0, milliseconds, 1 ) );
#else
   struct timespec pause;

   pause.tv_sec = 0;
   pause.tv_nsec = ( long )( seconds * 1000000000.0 );
   nanosleep( &pause, NULL );
#endif
}

/* Call the block of GT_INKEYREAD (with 0) or GT_INKEYFILTER (with the key); its result is the key */
static int gtInkeyBlock( ITEM *code, int *active, int key, int filter )
{
   ItemBlock block = ItemGetBlock( code );
   int       result;

   if( !block )
      return 0;

   *active = 1;
   result = block( IIF( filter, key, 0 ) );
   *active = 0;

   return result;
}

/* Inkey(): the next key, waiting with wait (seconds 0 waits for ever) */
static int gt_base_InkeyGet( GT_BASE *gt, int wait, double seconds, int mask )
{
   int timed = wait && seconds >= 0.01;
   int key;
   double started = 0.0;
   double now, remaining, pause;

   if( wait && !isfinite( seconds ) )
      return 0;

   gt->funcs->Flush( gt );
   if( gt->inkeyReadBlock && !gt->inkeyReadActive )
   {
      key = gtInkeyBlock( gt->inkeyReadBlock, &gt->inkeyReadActive, 0, 0 );
      if( gt != currentGt )
         return 0;

      key = gtInkeyFilter( key, mask );
      if( key )
      {
         gt->inkeyLast = key;
         return key;
      }
   }

   if( timed )
   {
      started = gtInkeyTime();
      if( started < 0 )
         return 0;
   }

   for( ;; )
   {
      gt->funcs->InkeyPoll( gt );
      key = gtInkeyPeek( gt, mask );
      if( key )
      {
         gtInkeyPop( gt );
         gt->inkeyLast = key;
         if( gt->inkeyFilterBlock && !gt->inkeyFilterActive )
         {
            key = gtInkeyBlock( gt->inkeyFilterBlock, &gt->inkeyFilterActive, key, 1 );
            if( gt != currentGt )
               return 0;

            gt->inkeyLast = key;
         }

         if( key )
            return key;
      }

      if( !wait )
         return 0;

      pause = 0.005;
      if( timed )
      {
         now = gtInkeyTime();
         if( now < 0 )
            return 0;

         remaining = seconds - ( now - started );
         if( remaining <= 0 )
            return 0;

         pause = IIF( remaining < pause, remaining, pause );
      }

      gtInkeySleep( pause );
   }
}

/* Are two driver names equal, ignoring case? */
static int gtNameEqual( const char *left, const char *right )
{
   while( *left && toupper( ( unsigned char )*left ) == toupper( ( unsigned char )*right ) )
   {
      ++left;
      ++right;
   }

   return *left == *right;
}

/* --------------------------------------------------------------------------------------------
   General Terminal
   -------------------------------------------------------------------------------------------- */

/* Register a driver; 0 when the name is taken or the table is full */
int gtRegister( const GT_INIT *init )
{
   int i;

   for( i = 0; i < gtCount; ++i )
   {
      if( gtNameEqual( gtRegistry[i]->id, init->id ) )
         return 0;
   }

   if( gtCount == ( int )( sizeof( gtRegistry ) / sizeof( gtRegistry[0] ) ) )
      return 0;

   if( init->driverId )
      *init->driverId = gtCount;

   gtRegistry[gtCount++] = init;

   return 1;
}

/* A screen with the functions of a driver over the base driver, or a driver added to a screen */
GT_BASE *gtLoad( const char *gtName, GT_BASE *gt, GT_FUNCS *superTable )
{
   GT_FUNCS core = {
      .Init = gt_base_Init,
      .Exit = gt_base_Exit,
      .Resize = gt_base_Resize,
      .SetMode = gt_base_SetMode,
      .GetSize = gt_base_GetSize,
      .SemiCold = gt_base_SemiCold,
      .ExposeArea = gt_base_ExposeArea,
      .Redraw = gt_base_Redraw,
      .RedrawDiff = gt_base_RedrawDiff,
      .Refresh = gt_base_Refresh,
      .Flush = gt_base_Flush,
      .SetPos = gt_base_SetPos,
      .SetCursorStyle = gt_base_SetCursorStyle,
      .GetScrCursor = gt_base_GetScrCursor,
      .GetScrChar = gt_base_GetScrChar,
      .DispBegin = gt_base_DispBegin,
      .DispEnd = gt_base_DispEnd,
      .DispCount = gt_base_DispCount,
      .PutChar = gt_base_PutChar,
      .WriteCon = gt_base_WriteCon,
      .Scroll = gt_base_Scroll,
      .Version = gt_base_Version,
      .Suspend = gt_base_Suspend,
      .Resume = gt_base_Resume,
      .Bell = gt_base_Bell,
      .Info = gt_base_Info,
      .Alert = gt_base_Alert,
      .SetFlag = gt_base_SetFlag,
      .ReadKey = gt_base_ReadKey,
      .InkeyGet = gt_base_InkeyGet,
      .InkeyPut = gt_base_InkeyPut,
      .InkeyIns = gt_base_InkeyIns,
      .InkeyLast = gt_base_InkeyLast,
      .InkeyNext = gt_base_InkeyNext,
      .InkeyPoll = gt_base_InkeyPoll,
      .InkeyReset = gt_base_InkeyReset,
      .InkeySetText = gt_base_InkeySetText,
      .InkeyAddText = gt_base_InkeyAddText,
      .InkeySetLast = gt_base_InkeySetLast,
      .MouseIsPresent = gt_base_mouse_IsPresent,
      .MouseGetPos = gt_base_mouse_GetPos,
      .MouseSetPos = gt_base_mouse_SetPos,
      .MouseGetDoubleClickSpeed = gt_base_mouse_GetDoubleClickSpeed,
      .MouseCountButton = gt_base_mouse_CountButton,
      .MouseButtonState = gt_base_mouse_ButtonState,
      .MouseSetCursor = gt_base_mouse_SetCursor,
      .GfxPrimitive = gt_base_gfPrimitive,
      .GfxText = gt_base_gfText,
      .TrueColor = gt_base_TrueColor
   };
   GT_FUNCS previous;
   const GT_INIT *driver;
   int i;
   int isNew;

   if( !gtName )
      return NULL;

   for( i = 0; i < gtCount; ++i )
   {
      if( gtNameEqual( gtRegistry[i]->id, gtName ) )
         break;
   }

   if( i == gtCount )
      return NULL;

   driver = gtRegistry[i];
   isNew = gt == NULL;
   if( !isNew && ( gt->drivers & ( 1u << i ) ) )
      return NULL;

   if( isNew )
   {
      gt = ( GT_BASE * )xgrabz( sizeof( GT_BASE ) );
      gt->references = 1;
      gt->mouseDoubleClickSpeed = 500;
      gt->funcs = ( GT_FUNCS * )xgrab( sizeof( GT_FUNCS ) );
      *gt->funcs = core;
   }

   previous = *gt->funcs;
   if( !superTable )
      superTable = driver->superFuncs;

   if( superTable )
      *superTable = previous;

   if( driver->init( gt->funcs ) )
   {
      gt->drivers |= 1u << i;
      return gt;
   }

   *gt->funcs = previous;
   if( isNew )
      gt_base_Exit( gt );

   return NULL;
}

/* A new screen of a driver */
void *gtCreate( const char *gtName, int inputHandle, int outputHandle, int errorHandle )
{
   GT_BASE *gt = gtLoad( gtName, NULL, NULL );

   if( gt )
      gt->funcs->Init( gt, inputHandle, outputHandle, errorHandle );

   return gt;
}

/* Make a screen current; returns the previous one */
void *gtSwap( void *handle )
{
   GT_BASE *previous = currentGt;

   currentGt = ( GT_BASE * )handle;

   return previous;
}

/* Hold a screen, the current one for NULL */
void *gtAlloc( void *handle )
{
   GT_BASE *gt = IIF( handle, ( GT_BASE * )handle, currentGt );

   if( gt )
      ++gt->references;

   return gt;
}

/* Make a screen current and release the previous one */
void gtAttach( void *handle )
{
   if( handle != currentGt )
   {
      gtRelease( NULL );
      currentGt = ( GT_BASE * )handle;
   }
}

/* Release a screen, the current one for NULL; the last release ends it */
void gtRelease( void *handle )
{
   GT_BASE *gt = IIF( handle, ( GT_BASE * )handle, currentGt );

   if( gt && --gt->references == 0 )
   {
      if( gt == currentGt )
         currentGt = NULL;

      gt->dispCount = 0;
      gt->funcs->Flush( gt );
      gt->funcs->Exit( gt );
   }
}

/* Start the screen of the driver built into the library; 1 when it cannot start */
int gtInit( int inputHandle, int outputHandle, int errorHandle )
{
   const char *name = gtDriver->id;

   if( currentGt )
      return 0;

   gtRegister( gtDriver );

   currentGt = ( GT_BASE * )gtCreate( name, inputHandle, outputHandle, errorHandle );
   if( !currentGt )
      fprintf( stderr, "xDev-WTUI: cannot load GT %s\n", name );

   return IIF( currentGt, 0, 1 );
}

/* The current GT */
GT_BASE *gtCurrent( void )
{
   return currentGt;
}

/* End the screen */
int gtExit( void )
{
   gtRelease( NULL );
   currentGt = NULL;

   return 0;
}

/* Change the driver of the program */
int gtReload( const char *gtName, int inputHandle, int outputHandle, int errorHandle )
{
   GT_BASE *gt = gtLoad( gtName, NULL, NULL );

   if( !gt )
      return 0;

   gtRelease( NULL );
   currentGt = gt;
   gt->funcs->Init( gt, inputHandle, outputHandle, errorHandle );

   return 1;
}

/* Extract a character from the keyboard buffer or a mouse event; non-blocking, returns 0 if nothing is pending */
int gtReadKey( int eventMask )
{
   if( !currentGt )
      return 0;

   return currentGt->funcs->ReadKey( currentGt, eventMask );
}

/* Inkey() */
int inkey( int wait, double seconds, int eventMask )
{
   GT_BASE *gt __attribute__( ( cleanup( gtReleaseHeld ) ) ) = ( GT_BASE * )gtAlloc( NULL );

   return IIF( gt, gt->funcs->InkeyGet( gt, wait, seconds, eventMask ), 0 );
}

/* Add a key at the end of the keyboard buffer */
void inkeyPut( int key )
{
   if( currentGt )
      currentGt->funcs->InkeyPut( currentGt, key );
}

/* Put a key in front of the keyboard buffer */
void inkeyIns( int key )
{
   if( currentGt )
      currentGt->funcs->InkeyIns( currentGt, key );
}

/* LastKey() */
int inkeyLast( int eventMask )
{
   if( !currentGt )
      return inkeyLastNoGt;

   return currentGt->funcs->InkeyLast( currentGt, eventMask );
}

/* NextKey() */
int inkeyNext( int eventMask )
{
   if( !currentGt )
      return 0;

   return currentGt->funcs->InkeyNext( currentGt, eventMask );
}

/* Read a key from the driver into the buffer */
void inkeyPoll( void )
{
   if( currentGt )
      currentGt->funcs->InkeyPoll( currentGt );
}

/* CLEAR TYPEAHEAD */
void inkeyReset( void )
{
   if( currentGt )
      currentGt->funcs->InkeyReset( currentGt );
}

/* KEYBOARD */
void inkeySetText( const char *text, size_t length, int eol )
{
   if( currentGt )
      currentGt->funcs->InkeySetText( currentGt, text, length, eol );
}

/* Set LastKey(); returns the previous key */
int inkeySetLast( int key )
{
   if( !currentGt )
   {
      int previous = inkeyLastNoGt;

      inkeyLastNoGt = key;
      return previous;
   }

   return currentGt->funcs->InkeySetLast( currentGt, key );
}

/* The 9 frame characters of a UTF-8 box string: missing sides repeat the last character given;
   an empty string gives a frame of spaces that clears the inside */
static void gtFrameFromText( uint16_t frame[9], const unsigned char *boxString )
{
   size_t length = IIF( boxString, strlen( ( const char * )boxString ), 0 );
   size_t offset = 0;
   int count = 0;
   uint16_t pad = ' ';

   while( offset < length && count < 9 )
   {
      frame[count] = gtNextCharacter( currentGt, boxString, length, &offset );
      pad = frame[count++];
   }

   if( count == 0 )
      frame[8] = ' ';

   while( count < 8 )
      frame[count++] = pad;
}

/* Draw a box on the screen */
int gtBox( int top, int left, int bottom, int right,
             unsigned char *boxString )
{
   uint16_t frame[9] = { 0 };

   if( !currentGt )
      return 1;

   gtFrameFromText( frame, boxString );

   return gt_base_Box( currentGt, top, left, bottom, right, frame, GT_RGB_DEFAULT, GT_RGB_DEFAULT );
}

/* Draw a double-line box on the screen */
int gtBoxD( int top, int left, int bottom, int right )
{
   static const uint16_t frame[9] = { 0x2554, 0x2550, 0x2557, 0x2551, 0x255D, 0x2550, 0x255A, 0x2551, 0 };

   if( !currentGt )
      return 1;

   return gt_base_Box( currentGt, top, left, bottom, right, frame, GT_RGB_DEFAULT, GT_RGB_DEFAULT );
}

/* Draw a single-line box on the screen */
int gtBoxS( int top, int left, int bottom, int right )
{
   static const uint16_t frame[9] = { 0x250C, 0x2500, 0x2510, 0x2502, 0x2518, 0x2500, 0x2514, 0x2502, 0 };

   if( !currentGt )
      return 1;

   return gt_base_Box( currentGt, top, left, bottom, right, frame, GT_RGB_DEFAULT, GT_RGB_DEFAULT );
}

/* Draw a box in 24-bit colors */
int gtBoxExt( int top, int left, int bottom, int right,
                unsigned char *boxString, uint32_t foreground, uint32_t background )
{
   uint16_t frame[9] = { 0 };

   if( !currentGt || !currentGt->funcs->TrueColor( currentGt ) )
      return 1;

   gtFrameFromText( frame, boxString );

   return gt_base_Box( currentGt, top, left, bottom, right, frame, foreground, background );
}

/* Draw a double-line box in 24-bit colors */
int gtBoxDExt( int top, int left, int bottom, int right,
                 uint32_t foreground, uint32_t background )
{
   static const uint16_t frame[9] = { 0x2554, 0x2550, 0x2557, 0x2551, 0x255D, 0x2550, 0x255A, 0x2551, 0 };

   if( !currentGt || !currentGt->funcs->TrueColor( currentGt ) )
      return 1;

   return gt_base_Box( currentGt, top, left, bottom, right, frame, foreground, background );
}

/* Draw a single-line box in 24-bit colors */
int gtBoxSExt( int top, int left, int bottom, int right,
                 uint32_t foreground, uint32_t background )
{
   static const uint16_t frame[9] = { 0x250C, 0x2500, 0x2510, 0x2502, 0x2518, 0x2500, 0x2514, 0x2502, 0 };

   if( !currentGt || !currentGt->funcs->TrueColor( currentGt ) )
      return 1;

   return gt_base_Box( currentGt, top, left, bottom, right, frame, foreground, background );
}

/* Activate an attribute in the current color setting */
int gtColorSelect( unsigned short colorIndex )
{
   if( !currentGt || colorIndex >= currentGt->colorCount )
      return 1;

   currentGt->colorIndex = colorIndex;

   return 0;
}

/* Begin buffering screen output */
int gtDispBegin( void )
{
   if( !currentGt || currentGt->dispCount == UINT_MAX )
      return 1;

   currentGt->funcs->DispBegin( currentGt );

   return 0;
}

/* Return the number of pending gtDispEnd() requests */
unsigned short gtDispCount( void )
{
   return IIF( currentGt, ( unsigned short )currentGt->funcs->DispCount( currentGt ), 0 );
}

/* Release the display buffer */
int gtDispEnd( void )
{
   if( !currentGt )
      return 1;

   currentGt->funcs->DispEnd( currentGt );

   return currentGt->outputError;
}

/* Is '*' in a color blinking? */
int gtGetBlink( int *blink )
{
   *blink = currentGt->blink;

   return 0;
}

/* A color attribute as a color pair, e.g. 31 as "W+/B" and 159 as "W+/B*": the "+" after the
   foreground, the "*" (blinking, or a bright background without blinking) after the background;
   returns like snprintf() */
int gtColorName( int color, char *buffer, size_t size )
{
   static const char *names[8] = { "N", "B", "G", "BG", "R", "RB", "GR", "W" };

   const char *bright = IIF( color & 8, "+", "" );
   const char *blink = IIF( color & 128, "*", "" );

   return snprintf( buffer, size, "%s%s/%s%s", names[color & 7], bright, names[( color >> 4 ) & 7], blink );
}

/* Get the color attributes setting */
int gtGetColorStr( unsigned char *colorString )
{
   char *text = ( char * )colorString;
   unsigned int i;
   int written;
   size_t remaining = CLRSTR_LEN;

   if( !currentGt )
      return 1;

   for( i = 0; i < currentGt->colorCount; ++i )
   {
      written = IIF( i, snprintf( text, remaining, "," ), 0 );
      if( written >= 0 && ( size_t )written < remaining )
         written += gtColorName( currentGt->colors[i], text + written, remaining - ( size_t )written );

      if( written < 0 || ( size_t )written >= remaining )
      {
         *text = '\0';
         break;
      }

      text += written;
      remaining -= ( size_t )written;
   }

   return 0;
}

/* Get the current cursor shape */
int gtGetCursor( unsigned short *cursorShape )
{
   if( !currentGt )
      return 1;

   *cursorShape = ( unsigned short )currentGt->cursorStyle;

   return 0;
}

/* Get the cursor location */
int gtGetPos( unsigned short *row, unsigned short *col )
{
   if( !currentGt )
      return 1;

   *row = ( unsigned short )currentGt->row;
   *col = ( unsigned short )currentGt->col;

   return 0;
}

/* Determine if current screen display has color capability */
int gtIsColor( void )
{
   return currentGt != NULL;
}

/* Determine the maximum screen column */
unsigned short gtMaxCol( void )
{
   unsigned short rows, cols;

   return IIF( gtScrDim( &rows, &cols ) == 0, cols - 1, 0 );
}

/* Determine the maximum screen row */
unsigned short gtMaxRow( void )
{
   unsigned short rows, cols;

   return IIF( gtScrDim( &rows, &cols ) == 0, rows - 1, 0 );
}

/* Return control to the General Terminal system */
int gtPostExt( void )
{
   size_t count;

   if( !currentGt )
      return 1;

   count = ( size_t )currentGt->rows * currentGt->cols;
   memset( currentGt->prevBuffer, 0xFF, count * sizeof( GT_CELL ) );
   memset( currentGt->dirtyLines, 1, ( size_t )currentGt->rows );
   currentGt->cursorDirty = 1;
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Prepare the area manager for manipulation of the terminal */
int gtPreExt( void )
{
   if( !currentGt )
      return 1;

   currentGt->funcs->Refresh( currentGt );

   return currentGt->outputError;
}

/* Determine the buffer size needed to save a screen region */
int gtRectSize( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right,
                  size_t *bufferSize )
{
   size_t rows, cols;

   *bufferSize = 0;
   if( top > bottom || left > right )
      return 1;

   rows = ( size_t )bottom - top + 1;
   cols = ( size_t )right - left + 1;
   if( rows > SIZE_MAX / GT_SAVED_CELL / cols )
      return 1;

   *bufferSize = rows * cols * GT_SAVED_CELL;

   return 0;
}

/* Replicate a character to the screen */
int gtRepChar( unsigned short row, unsigned short column, unsigned short character, unsigned short count )
{
   int col, end;

   if( !currentGt )
      return 1;

   end = IIF( ( int )column + count < currentGt->cols, ( int )column + count, currentGt->cols );
   for( col = column; col < end; ++col )
      gtPutCurrent( currentGt, row, col, 0, character );

   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* The color attribute, the frame flag and the character of one screen cell; 0 outside the screen */
int gtGetCell( int row, int col, int *color, uint8_t *attr, uint16_t *character )
{
   if( !currentGt || row < 0 || col < 0 || row >= currentGt->rows || col >= currentGt->cols )
      return 0;

   return currentGt->funcs->GetScrChar( currentGt, row, col, color, attr, character );
}

/* Writes one screen cell; the change shows after gtFlush() */
void gtPutCell( int row, int col, int color, uint8_t attr, uint16_t character )
{
   if( currentGt && row >= 0 && col >= 0 && row < currentGt->rows && col < currentGt->cols )
      currentGt->funcs->PutChar( currentGt, row, col, color, attr, character );
}

/* Show the changes */
void gtFlush( void )
{
   if( currentGt )
      currentGt->funcs->Flush( currentGt );
}

/* Display a saved screen region at a specified location */
int gtRest( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right,
              void *buffer )
{
   if( !currentGt || top > bottom || left > right )
      return 1;

   gtRestBuffer( currentGt, top, left, bottom, right, ( const unsigned char * )buffer );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Save a screen region for later display */
int gtSave( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right,
              void *buffer )
{
   if( !currentGt || top > bottom || left > right )
      return 1;

   gtSaveBuffer( currentGt, top, left, bottom, right, ( unsigned char * )buffer );

   return 0;
}

/* Save the whole screen and the cursor position, target of SAVE SCREEN */
int gtSaveScreen( void )
{
   GT_BASE *gt = currentGt;
   size_t size;

   if( !gt )
      return 1;

   gtGetPos( &gt->savedRow, &gt->savedCol );
   gt->savedMaxRow = gtMaxRow();
   gt->savedMaxCol = gtMaxCol();
   gtRectSize( 0, 0, gt->savedMaxRow, gt->savedMaxCol, &size );
   xfree( gt->savedScreen );
   gt->savedScreen = ( char * )xgrab( size );

   return gtSave( 0, 0, gt->savedMaxRow, gt->savedMaxCol, gt->savedScreen );
}

/* Restore the screen saved by gtSaveScreen(), target of RESTORE SCREEN */
int gtRestScreen( void )
{
   GT_BASE *gt = currentGt;

   if( !gt || !gt->savedScreen )
      return 1;

   gtRest( 0, 0, gt->savedMaxRow, gt->savedMaxCol, gt->savedScreen );
   xfree( gt->savedScreen );
   gt->savedScreen = NULL;

   return gtSetPos( gt->savedRow, gt->savedCol );
}

/* Get the current screen dimensions */
int gtScrDim( unsigned short *height, unsigned short *width )
{
   int rows, cols;

   if( !currentGt )
      return 1;

   currentGt->funcs->GetSize( currentGt, &rows, &cols );
   *height = ( unsigned short )rows;
   *width = ( unsigned short )cols;

   return 0;
}

/* Scroll a region of the screen */
int gtScroll( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right,
                int rows, int cols )
{
   int color;

   if( !currentGt || top > bottom || left > right )
      return 1;

   color = currentGt->colors[currentGt->colorIndex];
   currentGt->funcs->Scroll( currentGt, top, left, bottom, right, color, ' ', rows, cols );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Scroll() with a color (a color string or an attribute) and a fill character (a string or a code) */
int gtScrollEx( unsigned short top, unsigned short left, unsigned short bottom, unsigned short right,
                  int rows, int cols, const ITEM *color, const ITEM *fill )
{
   int attr;
   int given = 1;
   uint16_t ch = ' ';
   uint32_t foreground, background;

   if( !currentGt || top > bottom || left > right )
      return 1;

   foreground = currentGt->foreground;
   background = currentGt->background;
   attr = currentGt->colors[currentGt->colorIndex];
   if( color != NULL && color->type == IT_STRING )
   {
      /* The color string is parsed by SetColor() and the colors are set back */
      int colors[16];
      unsigned int count = currentGt->colorCount;
      unsigned int index = currentGt->colorIndex;
      int result;

      memcpy( colors, currentGt->colors, sizeof( colors ) );
      result = gtSetColorStr( ( unsigned char * )color->value.string.text );

      attr = currentGt->colors[0];
      memcpy( currentGt->colors, colors, sizeof( colors ) );
      currentGt->colorCount = count;
      currentGt->colorIndex = index;
      currentGt->foreground = foreground;
      currentGt->background = background;
      if( result != 0 )
         return result;
   }
   else if( color != NULL && color->type == IT_INTEGER )
      attr = ( int )color->value.integer;
   else if( color != NULL && color->type == IT_DOUBLE )
      attr = ( int )color->value.number;
   else
      given = 0;

   if( attr < 0 )
   {
      attr = currentGt->colors[currentGt->colorIndex];
      given = 0;
   }

   if( fill != NULL && fill->type == IT_STRING && fill->value.string.length )
   {
      const unsigned char *text = ( const unsigned char * )fill->value.string.text;
      size_t pos = 0;

      ch = gtNextCharacter( currentGt, text, fill->value.string.length, &pos );
   }
   else if( fill != NULL && fill->type == IT_INTEGER && fill->value.integer >= 0 )
      ch = ( uint16_t )fill->value.integer;
   else if( fill != NULL && fill->type == IT_DOUBLE && fill->value.number >= 0 )
      ch = ( uint16_t )fill->value.number;

   /* A given color stands for the 24-bit colors in the cells that come in, which stay set afterwards */
   if( given )
   {
      currentGt->foreground = GT_RGB_DEFAULT;
      currentGt->background = GT_RGB_DEFAULT;
   }

   currentGt->funcs->Scroll( currentGt, top, left, bottom, right, attr, ch, rows, cols );
   currentGt->foreground = foreground;
   currentGt->background = background;
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Toggle asterisk (*) interpretation in color strings */
int gtSetBlink( int blink )
{
   if( !currentGt )
      return 1;

   if( currentGt->blink != ( blink != 0 ) )
   {
      currentGt->blink = blink != 0;
      return gtPostExt();
   }

   return 0;
}

/* Convert the first color of a color string, such as "W+/B", to a color attribute; -1 when invalid */
int gtColorToN( const char *colorString )
{
   const unsigned char *text = ( const unsigned char * )colorString;
   int color;

   return IIF( gtColorParse( &text, &color ) < 0, -1, color );
}

/* Change the color attributes setting */
int gtSetColorStr( unsigned char *colorString )
{
   const unsigned char *text = colorString;
   int colors[16], color, seen;
   unsigned int count = 0;

   if( !currentGt )
      return 1;

   memcpy( colors, currentGt->colors, sizeof( colors ) );
   if( !text || !*text )
      text = ( const unsigned char * )"W/N,N/W,N/N,N/N,N/W";

   /* A missing color keeps the old one; the enhanced color is also the unselected one */
   for( ;; )
   {
      if( count == 16 )
         return 1;

      seen = gtColorParse( &text, &color );
      if( seen < 0 )
         return 1;

      if( seen )
      {
         colors[count] = color;
         if( count == 1 )
            colors[4] = color;
      }

      ++count;
      if( !*text )
         break;

      ++text;
   }

   memcpy( currentGt->colors, colors, sizeof( colors ) );
   currentGt->colorCount = IIF( count > currentGt->colorCount, count, currentGt->colorCount );
   currentGt->colorIndex = 0;
   currentGt->foreground = GT_RGB_DEFAULT;
   currentGt->background = GT_RGB_DEFAULT;

   return 0;
}

/* SetColorExt(): 24-bit colors for the output */
int gtSetColorRGB( uint32_t foreground, uint32_t background )
{
   if( !currentGt || !currentGt->funcs->TrueColor( currentGt ) )
      return 1;

   currentGt->foreground = foreground;
   currentGt->background = background;

   return 0;
}

/* The 24-bit colors of the output; 1 when they are not set */
int gtGetColorRGB( uint32_t *foreground, uint32_t *background )
{
   if( !currentGt || currentGt->foreground == GT_RGB_DEFAULT )
      return 1;

   *foreground = currentGt->foreground;
   *background = currentGt->background;

   return 0;
}

/* Set the cursor shape */
int gtSetCursor( unsigned short cursorShape )
{
   if( !currentGt || cursorShape > 4 )
      return 1;

   currentGt->funcs->SetCursorStyle( currentGt, cursorShape );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Change display mode to specified number of rows & columns */
int gtSetMode( unsigned short rows, unsigned short cols )
{
   if( !currentGt || !rows || !cols )
      return 1;

   return IIF( currentGt->funcs->SetMode( currentGt, rows, cols ), 0, 1 );
}

/* Call the GT_RESIZEBLOCK block after the window changed the screen size, also while the user
   drags the window border */
void gtResizeNotify( GT_BASE *gt )
{
   ItemBlock block = ItemGetBlock( gt->resizeBlock );

   if( !block || gt->resizeActive )
      return;

   gt->resizeActive = 1;
   block( 0 );
   gt->resizeActive = 0;
}

/* Move the cursor to a new position */
int gtSetPos( unsigned short row, unsigned short column )
{
   if( !currentGt )
      return 1;

   currentGt->funcs->SetPos( currentGt, row, column );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Toggle snow suppression */
int gtSetSnowFlag( int noSnow )
{
   UNUSED( noSnow );

   return 0;
}

/* Write a string to the current screen location */
int gtWrite( unsigned char *text, unsigned short length )
{
   if( !currentGt )
      return 1;

   return gtWriteAt( ( unsigned short )currentGt->row, ( unsigned short )currentGt->col, text, length );
}

/* Write a string at the specified screen location */
int gtWriteAt( unsigned short row, unsigned short column, unsigned char *text, unsigned short length )
{
   size_t i = 0;
   int col = column;
   uint16_t character;

   if( !currentGt )
      return 1;

   while( i < length && col < currentGt->cols )
   {
      character = gtNextCharacter( currentGt, text, length, &i );
      gtPutCurrent( currentGt, row, col++, 0, character );
   }

   currentGt->funcs->SetPos( currentGt, row, IIF( col > currentGt->cols, currentGt->cols, col ) );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Write a string at the cursor in 24-bit colors */
int gtWriteExt( unsigned char *text, unsigned short length, uint32_t foreground, uint32_t background )
{
   unsigned short row, col;

   if( !currentGt )
      return 1;

   row = ( unsigned short )currentGt->row;
   col = ( unsigned short )currentGt->col;

   return gtWriteAtExt( row, col, text, length, foreground, background, 1 );
}

/* Write a string at a position in 24-bit colors */
int gtWriteAtExt( unsigned short row, unsigned short column, unsigned char *text, unsigned short length,
                    uint32_t foreground, uint32_t background, int setPos )
{
   size_t i = 0;
   int col = column;
   uint16_t character;

   if( !currentGt || !currentGt->funcs->TrueColor( currentGt ) )
      return 1;

   while( i < length && col < currentGt->cols )
   {
      character = gtNextCharacter( currentGt, text, length, &i );
      gtPutCharExt( currentGt, row, col++, 0, character, foreground, background );
   }

   if( setPos )
      currentGt->funcs->SetPos( currentGt, row, IIF( col > currentGt->cols, currentGt->cols, col ) );

   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Perform a console style write to the screen */
int gtWriteCon( const char *text, size_t length )
{
   if( !currentGt )
      return 1;

   currentGt->funcs->WriteCon( currentGt, text, length );
   currentGt->funcs->Flush( currentGt );

   return currentGt->outputError;
}

/* Before the program gives the screen to another program */
int gtSuspend( void )
{
   return IIF( currentGt && currentGt->funcs->Suspend( currentGt ), 0, 1 );
}

/* After another program used the screen */
int gtResume( void )
{
   return IIF( currentGt && currentGt->funcs->Resume( currentGt ), 0, 1 );
}

/* Whether a GT driver is running. This is the availability contract; gtVersion() is only informational. */
int gtActive( void )
{
   return currentGt != NULL;
}

/* Does the screen show 24-bit colors? */
int gtHasTrueColor( void )
{
   return currentGt && currentGt->funcs->TrueColor( currentGt );
}

/* Does the stream (0 input, 1 output, 2 error) go to the screen? */
int gtIsConsole( int stream )
{
   if( !currentGt )
      return 0;

   if( stream == 1 )
      return currentGt->stdoutConsole;

   if( stream == 2 )
      return currentGt->stderrConsole;

   return stream == 0;
}

/* The name of the driver */
const char *gtVersion( int type )
{
   return IIF( currentGt, currentGt->funcs->Version( currentGt, type ), "" );
}

/* gtInfo() */
int gtInfo( int type, ITEM *newValue, ITEM *newValue2, ITEM *result )
{
   GT_INFO info = { newValue, newValue2, result };

   return currentGt && currentGt->funcs->Info( currentGt, type, &info );
}

/* Alert() */
int gtAlert( ITEM *message, ITEM *options, int colorNormal, int colorHigh, double delay )
{
   if( !currentGt )
      return 0;

   return currentGt->funcs->Alert( currentGt, message, options, colorNormal, colorHigh, delay );
}

/* GfxPrimitive() */
int gtGfxPrimitive( int type, int top, int left, int bottom, int right, int color )
{
   if( !currentGt )
      return 0;

   return currentGt->funcs->GfxPrimitive( currentGt, type, top, left, bottom, right, color );
}

/* GfxText() */
void gtGfxText( int top, int left, const char *text, int color, int size, int width )
{
   if( currentGt )
      currentGt->funcs->GfxText( currentGt, top, left, text, color, size, width );
}

/* ---------------------------------------------------------------------------------------------
   Shared by the drivers
   --------------------------------------------------------------------------------------------- */

/* A palette color as GT_PALETTE gives it: 0x00BBGGRR */
int gtPaletteValue( const uint8_t color[3] )
{
   return ( int )color[0] | ( ( int )color[1] << 8 ) | ( ( int )color[2] << 16 );
}

/* Change a palette color to value 0x00BBGGRR of GT_PALETTE; 1 when it changed, 0 for the same color or a
   value outside 0 to 0xFFFFFF */
int gtSetPaletteValue( uint8_t color[3], int64_t value )
{
   if( value < 0 || value > 0xFFFFFF || value == gtPaletteValue( color ) )
      return 0;

   color[0] = ( uint8_t )value;
   color[1] = ( uint8_t )( value >> 8 );
   color[2] = ( uint8_t )( value >> 16 );

   return 1;
}

/* GT_PALETTE as 0x00BBGGRR: nIndex gives one color and nNew changes it, otherwise the result is the
   whole palette and aNew of 16 colors changes it; -1 for wrong arguments, 1 when the palette changed,
   otherwise 0 */
int gtInfoPalette( GT_INFO *info, uint8_t colors[16][3] )
{
   int     index;
   int64_t value;
   int     changed = 0;

   if( info->newValue && IS_NUMERIC( info->newValue ) )
   {
      if( !gtInfoInteger( info->newValue, 0, 15, &value ) )
         return -1;

      index = ( int )value;
      info->result = ItemPutNI( info->result, gtPaletteValue( colors[index] ) );
      if( gtInfoInteger( info->newValue2, 0, 0xFFFFFF, &value ) )
         changed = gtSetPaletteValue( colors[index], value );

      return changed;
   }

   if( !info->result )
      info->result = ItemNew( NULL );
   ArrayNew( info->result, 16 );
   for( index = 0; index < 16; ++index )
      ArraySetNI( info->result, index + 1, gtPaletteValue( colors[index] ) );

   if( info->newValue )
   {
      int64_t values[16];

      if( !IS_ARRAY( info->newValue ) || ArrayLen( info->newValue ) != 16 )
         return -1;

      for( index = 0; index < 16; ++index )
      {
         if( !gtInfoInteger( ArrayGetItemPtr( info->newValue, index + 1 ), 0, 0xFFFFFF, &values[index] ) )
            return -1;
      }

      for( index = 0; index < 16; ++index )
         changed |= gtSetPaletteValue( colors[index], values[index] );
   }

   return changed;
}

/* The colors of a cell as 0xRRGGBB: the 24-bit colors of DispOutAtExt() and DispBoxExt(), otherwise the
   palette entries of its color attribute */
void gtCellColors( GT_BASE *gt, uint8_t colors[16][3], int row, int col, int color, uint32_t *fore, uint32_t *back )
{
   const GT_CELL *cell = &gt->screenBuffer[( size_t )row * gt->cols + col];
   const uint8_t *rgb;

   rgb = colors[color & 0x0F];
   *fore = cell->foreground;
   if( *fore == GT_RGB_DEFAULT )
      *fore = ( uint32_t )rgb[0] << 16 | ( uint32_t )rgb[1] << 8 | rgb[2];

   rgb = colors[( color >> 4 ) & 0x0F];
   *back = cell->background;
   if( *back == GT_RGB_DEFAULT )
      *back = ( uint32_t )rgb[0] << 16 | ( uint32_t )rgb[1] << 8 | rgb[2];
}

/* A gtInfo() number from minimum to maximum; 0 when the item is not one */
int gtInfoInteger( ITEM *item, int minimum, int maximum, int64_t *value )
{
   double number;

   if( !item || !IS_NUMERIC( item ) )
      return 0;

   number = ItemGetND( item );
   if( !isfinite( number ) || number < minimum || number > maximum )
      return 0;

   *value = ( int64_t )number;

   return 1;
}

/* A gtInfo() result of two numbers { first, second } */
void gtInfoPairResult( GT_INFO *info, int first, int second )
{
   if( !info->result )
      info->result = ItemNew( NULL );
   ArrayNew( info->result, 2 );
   ArraySetNI( info->result, 1, first );
   ArraySetNI( info->result, 2, second );
}

/* GFX_ELLIPSE: the half width of the ellipse at position, radius along the axis of position and
   otherRadius across it */
int64_t gtEllipseOffset( int64_t position, int center, int radius, int otherRadius )
{
   int64_t     distance = llabs( position - center );
   long double span = sqrtl( ( long double )( radius - distance ) * ( radius + distance ) );

   return ( int64_t )floorl( span * otherRadius / radius + 0.5L );
}

/* MPresent() */
int mouseIsPresent( void )
{
   return currentGt && currentGt->funcs->MouseIsPresent( currentGt );
}

/* NumButtons() */
int mouseCountButton( void )
{
   return IIF( currentGt, currentGt->funcs->MouseCountButton( currentGt ), 0 );
}

/* MLeftDown() and MRightDown() */
int mouseButtonState( int button )
{
   return currentGt && currentGt->funcs->MouseButtonState( currentGt, button );
}

/* MSetBounds(): the region the mouse is held in; a NIL bottom or right is the
   edge of the screen, so the region follows the size of the screen */
static int mouseBounds[ 4 ] = { 0, 0, NIL, NIL };

/* The region of MSetBounds() on the screen as it is now */
void mouseGetBounds( int *top, int *left, int *bottom, int *right )
{
   *bottom = IIF( mouseBounds[ 2 ] == NIL, gtMaxRow(), MIN( mouseBounds[ 2 ], gtMaxRow() ) );
   *right = IIF( mouseBounds[ 3 ] == NIL, gtMaxCol(), MIN( mouseBounds[ 3 ], gtMaxCol() ) );
   *top = MIN( mouseBounds[ 0 ], *bottom );
   *left = MIN( mouseBounds[ 1 ], *right );
}

/* MSaveState(): the region as it was set; a NIL bottom or right is the edge of the screen */
void mouseKeptBounds( int *top, int *left, int *bottom, int *right )
{
   *top = mouseBounds[ 0 ];
   *left = mouseBounds[ 1 ];
   *bottom = mouseBounds[ 2 ];
   *right = mouseBounds[ 3 ];
}

/* MSetBounds(): NIL is the edge of the screen; a bottom or right on the edge is kept as NIL */
void mouseSetBounds( int top, int left, int bottom, int right )
{
   unsigned short rect[ 4 ];
   int            limit[ 2 ] = { gtMaxRow(), gtMaxCol() };

   wtuiRange( top, left, bottom, right, rect, 1 );
   for( int i = 0; i < 2; ++i )
   {
      mouseBounds[ i ] = rect[ i ];
      mouseBounds[ i + 2 ] = IIF( rect[ i + 2 ] == limit[ i ], NIL, rect[ i + 2 ] );
   }
}

/* Holds row and col in the region of MSetBounds(); the whole screen holds nothing, so a driver
   may still give a position off the screen as before */
void mouseHold( int *row, int *col )
{
   int top, left, bottom, right;

   if( mouseBounds[ 0 ] == 0 && mouseBounds[ 1 ] == 0 && mouseBounds[ 2 ] == NIL && mouseBounds[ 3 ] == NIL )
      return;

   mouseGetBounds( &top, &left, &bottom, &right );
   *row = MIN( MAX( *row, top ), bottom );
   *col = MIN( MAX( *col, left ), right );
}

/* The mouse position, held in the region of MSetBounds(); 0, 0 without a screen */
void mouseGetPos( int *row, int *col )
{
   if( currentGt )
   {
      currentGt->funcs->MouseGetPos( currentGt, row, col );
      mouseHold( row, col );
   }
   else
   {
      *row = 0;
      *col = 0;
   }
}

/* SetMouse(): the position is held in the region of MSetBounds() */
void mouseSetPos( int row, int col )
{
   if( currentGt )
   {
      mouseHold( &row, &col );
      currentGt->funcs->MouseSetPos( currentGt, row, col );
   }
}

/* MSetCursor(): shows or hides the mouse pointer over the window */
void mouseSetCursor( int visible )
{
   if( currentGt )
      currentGt->funcs->MouseSetCursor( currentGt, visible != 0 );
}

/* MDblClk() */
int mouseGetDoubleClickSpeed( void )
{
   return IIF( currentGt, currentGt->funcs->MouseGetDoubleClickSpeed( currentGt ), 0 );
}

/* MDblClk( nNew ): returns the previous time */
int mouseSetDoubleClickSpeed( int speed )
{
   int previous = 0;

   if( currentGt )
   {
      previous = currentGt->mouseDoubleClickSpeed;
      currentGt->mouseDoubleClickSpeed = IIF( speed >= 0, speed, 0 );
   }

   return previous;
}

/* MRow() */
int mouseRow( void )
{
   int row, col;

   mouseGetPos( &row, &col );

   return row;
}

/* MCol() */
int mouseCol( void )
{
   int row, col;

   mouseGetPos( &row, &col );

   return col;
}

/* ---------------------------------------------------------------------------------------------
   Shared by the API (xdev-wtui.c)
   --------------------------------------------------------------------------------------------- */

int wtuiEventMask = INKEY_KEYBOARD;
int wtuiEpoch = 1900;
int wtuiPointer = 1;

int wtuiDefault( int value, int omitted )
{
   return IIF( value == NIL, omitted, value );
}

static void wtuiStop( void )
{
   gtExit();
}

// The screen opens with the first call that needs it and closes at the end of the program
void wtuiStart( void )
{
   static int started = 0;

   if( !started )
   {
      started = 1;
      /* without a screen no function can work; gtInit() has written the reason */
      if( gtInit( 0, 1, 2 ) != 0 )
         exit( 1 );

      atexit( wtuiStop );
   }
}

// A screen region: omitted coordinates are the screen borders, values outside are moved inside
void wtuiRange( int top, int left, int bottom, int right, unsigned short rect[ 4 ], int ordered )
{
   int value[ 4 ] = { wtuiDefault( top, 0 ), wtuiDefault( left, 0 ), wtuiDefault( bottom, gtMaxRow() ), wtuiDefault( right, gtMaxCol() ) };
   int limit[ 2 ] = { gtMaxRow(), gtMaxCol() };

   for( int i = 0; i < 4; ++i )
   {
      if( value[ i ] < 0 )
         value[ i ] = 0;
      else if( value[ i ] > limit[ i % 2 ] )
         value[ i ] = limit[ i % 2 ];

      rect[ i ] = ( unsigned short )value[ i ];
   }

   for( int i = 0; ordered && i < 2; ++i )
   {
      if( rect[ i ] > rect[ i + 2 ] )
      {
         unsigned short swap = rect[ i ];

         rect[ i ] = rect[ i + 2 ];
         rect[ i + 2 ] = swap;
      }
   }
}

// A color string for one call; the colors from before are kept in colors and rgb
int wtuiColorEnter( const char *color, unsigned char *colors, uint32_t *rgb )
{
   int extended = gtGetColorRGB( &rgb[ 0 ], &rgb[ 1 ] ) == 0;

   gtGetColorStr( colors );
   gtSetColorStr( ( unsigned char * )color );

   return extended;
}

void wtuiColorLeave( unsigned char *colors, const uint32_t *rgb, int extended )
{
   gtSetColorStr( colors );

   if( extended )
      gtSetColorRGB( rgb[ 0 ], rgb[ 1 ] );
}

// gtInfo() of a setting whose previous value is not needed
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

// A setting given as the array { first, second }
void wtuiInfoPair( int type, int first, int second )
{
   ITEM value = ITEM_NIL_INIT;

   ArrayNew( &value, 2 );
   ArraySetNI( &value, 1, first );
   ArraySetNI( &value, 2, second );
   wtuiInfo( type, &value, NULL );
   ItemClear( &value );
}

// A callback of the window; NULL removes it
void wtuiInfoBlock( int type, ItemBlock block )
{
   ITEM value = ITEM_NIL_INIT;

   if( block )
      ItemPutBlock( &value, block );

   wtuiInfo( type, &value, NULL );
   ItemClear( &value );
}

// The value of a setting read as a logical value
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

// The value of a setting read as text; the text stays in *text until the next call with the same text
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

// The value of a setting read from the array { first, second }
void wtuiInfoGetPair( int type, int *first, int *second )
{
   ITEM result = ITEM_NIL_INIT;

   wtuiStart();
   gtInfo( type, NULL, NULL, &result );
   *first = ArrayGetNI( &result, 1 );
   *second = ArrayGetNI( &result, 2 );
   ItemClear( &result );
}

// One bit of a setting made of bits (GT_KBDSHIFTS, GT_FONTATTRIBUTE)
xBool wtuiInfoGetBit( int type, int bit )
{
   return IIF( wtuiInfoGetNI( type ) & bit, T, F );
}

void wtuiInfoBit( int type, int bit, xBool on )
{
   int bits = wtuiInfoGetNI( type );

   wtuiInfoNI( type, IIF( on, bits | bit, bits & ~bit ) );
}

int wtuiDaysInMonth( int year, int month )
{
   static const int days[ 12 ] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

   if( month == 2 && ( ( year % 4 == 0 && year % 100 != 0 ) || year % 400 == 0 ) )
      return 29;

   return days[ month - 1 ];
}

void wtuiDateFormat( int date, const char *format, char *text )
{
   int   size = ( int )strlen( format );
   int   count = 0;
   char  digits[ 12 ]; /* 8 digits; room for any int, so gcc sees no truncation */
   xBool usedDay = F, usedMonth = F, usedYear = F;

   size = IIF( size > 10, 10, size );
   if( date <= 0 )
   {
      for( ; count < size; ++count )
         text[ count ] = ( char )IIF( strchr( "DdMmYy", format[ count ] ), ' ', format[ count ] );

      text[ count ] = 0;
      return;
   }

   snprintf( digits, sizeof( digits ), "%08d", date );
   while( count < size )
   {
      int letter = toupper( ( unsigned char )*format++ );
      int length = 1;

      while( toupper( ( unsigned char )*format ) == letter && count < size )
      {
         ++format;
         if( count + length < size )
            ++length;
      }

      if( letter == 'D' || letter == 'M' )
      {
         xBool      *used = IIF( letter == 'D', &usedDay, &usedMonth );
         const char *part = IIF( letter == 'D', digits + 6, digits + 4 );

         if( !*used )
         {
            for( int i = IIF( length > 4, 1, length ); i > 1 && count < size; --i )
            {
               text[ count++ ] = part[ 0 ];
               --length;
            }

            if( count < size )
            {
               text[ count++ ] = part[ 1 ];
               --length;
            }
         }

         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;

         *used = T;
      }
      else if( letter == 'Y' )
      {
         static const int first[ 5 ] = { 3, 3, 2, 1, 0 };

         if( !usedYear )
         {
            for( int i = first[ IIF( length > 4, 1, length ) ]; i < 4 && count < size; ++i )
            {
               text[ count++ ] = digits[ i ];
               --length;
            }
         }

         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;

         usedYear = T;
      }
      else
      {
         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;
      }
   }

   text[ count ] = 0;
}

int wtuiDateUnformat( const char *text, const char *format, int epochYear )
{
   int day = 0, month = 0, year = 0;
   int dayPos = 0, monthPos = 0, yearPos = 0;
   int used = 0;
   int separator = 1;

   for( const char *p = format; *p && used < 3; ++p )
   {
      int letter = toupper( ( unsigned char )*p );
      int found = ( dayPos != 0 ) + ( monthPos != 0 ) + ( yearPos != 0 );

      if( letter == 'D' && dayPos == 0 )
         dayPos = found + 1;
      else if( letter == 'M' && monthPos == 0 )
         monthPos = found + 1;
      else if( letter == 'Y' && yearPos == 0 )
         yearPos = found + 1;
      else
         continue;

      ++used;
   }

   used = 0;
   for( const char *p = text; *p; ++p )
   {
      if( isdigit( ( unsigned char )*p ) )
      {
         if( dayPos == 1 )
            day = day * 10 + *p - '0';
         else if( monthPos == 1 )
            month = month * 10 + *p - '0';
         else if( yearPos == 1 )
            year = year * 10 + *p - '0';

         separator = 0;
      }
      else if( separator == 0 )
      {
         separator = 1;
         --dayPos;
         --monthPos;
         --yearPos;
         if( ++used >= 3 )
            break;
      }
   }

   if( year >= 0 && year < 100 )
      year += ( epochYear / 100 + IIF( year < epochYear % 100, 1, 0 ) ) * 100;

   if( year < 0 || year > 9999 || month < 1 || month > 12 || day < 1 || day > wtuiDaysInMonth( year, month ) )
      return 0;

   return year * 10000 + month * 100 + day;
}

int wtuiDaysToDate( long days )
{
   long     z = days + 719468;
   long     era = IIF( z >= 0, z, z - 146096 ) / 146097;
   unsigned dayOfEra = ( unsigned )( z - era * 146097 );
   unsigned yearOfEra = ( dayOfEra - dayOfEra / 1460 + dayOfEra / 36524 - dayOfEra / 146096 ) / 365;
   unsigned dayOfYear = dayOfEra - ( 365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100 );
   unsigned shifted = ( 5 * dayOfYear + 2 ) / 153;
   unsigned day = dayOfYear - ( 153 * shifted + 2 ) / 5 + 1;
   unsigned month = IIF( shifted < 10, shifted + 3, shifted - 9 );
   long     year = ( long )yearOfEra + era * 400 + ( month <= 2 );

   if( year < 1 || year > 9999 )
      return 0;

   return ( int )( year * 10000 + ( long )month * 100 + ( long )day );
}

long wtuiDays( int date )
{
   int      year = date / 10000;
   unsigned month = ( unsigned )( date / 100 % 100 );
   unsigned day = ( unsigned )( date % 100 );
   int      era;
   unsigned yearOfEra, dayOfYear, dayOfEra;

   year -= month <= 2;
   era = IIF( year >= 0, year, year - 399 ) / 400;
   yearOfEra = ( unsigned )( year - era * 400 );
   dayOfYear = ( 153 * IIF( month > 2, month - 3, month + 9 ) + 2 ) / 5 + day - 1;
   dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;

   return ( long )era * 146097 + ( long )dayOfEra - 719468;
}

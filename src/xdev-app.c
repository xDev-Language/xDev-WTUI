#include "xdev-app-internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
   APP_OUT_MAX = 512,
   APP_ROWS    = 25,
   APP_COLS    = 80
};

typedef struct
{
   char  color[ 128 ];
   int   cursor;
   xBool blink;
   int   eventMask;
   int   scoreboard;
   int   closeMode;
} AppScreen;

static App *appCurrent = NULL;

static xBool appQuit = F;

static xBool appClipSet = F;
static int   appClipTop;
static int   appClipLeft;
static int   appClipBottom;
static int   appClipRight;

static void appNoMemory( void )
{
   OutErr( "xdev-app: out of memory\n" );
   exit( 1 );
}

void *appGrab( size_t size )
{
   void *memory = calloc( 1, IIF( size, size, 1 ) );

   if( !memory )
      appNoMemory();

   return memory;
}

char *appDup( const char *text )
{
   size_t size = strlen( text ) + 1;

   return memcpy( appGrab( size ), text, size );
}

void appSet( char **target, const char *text )
{
   char *copy = IIF( text, appDup( text ), NULL );

   free( *target );
   *target = copy;
}

void *appAppend( void *list, int *count, void *element )
{
   void **grown = realloc( list, ( size_t )( *count + 1 ) * sizeof( void * ) );

   if( !grown )
      appNoMemory();

   grown[ ( *count )++ ] = element;

   return grown;
}

int appBytes( const char *text )
{
   unsigned char lead  = ( unsigned char )*text;
   int           bytes = IIF( lead >= 0xF0, 4, IIF( lead >= 0xE0, 3, IIF( lead >= 0xC0, 2, 1 ) ) );

   if( !lead )
      return 0;

   for( int i = 1; i < bytes; ++i )
   {
      if( ( ( unsigned char )text[ i ] & 0xC0 ) != 0x80 )
         return i;
   }

   return bytes;
}

int appLength( const char *text )
{
   int count = 0;

   if( text )
   {
      for( ; *text; text += appBytes( text ) )
         ++count;
   }

   return count;
}

const char *appAt( const char *text, int position )
{
   for( ; position > 0 && *text; --position )
      text += appBytes( text );

   return text;
}

void appClip( int top, int left, int bottom, int right )
{
   appClipSet    = T;
   appClipTop    = IIF( top < 0, 0, top );
   appClipLeft   = IIF( left < 0, 0, left );
   appClipBottom = IIF( bottom > MaxRow(), MaxRow(), bottom );
   appClipRight  = IIF( right > MaxCol(), MaxCol(), right );
}

void appClipOff( void )
{
   appClipSet = F;
}

void appOut( int row, int col, const char *text, int width, const char *color )
{
   char        buffer[ APP_OUT_MAX * 4 + 1 ];
   size_t      used  = 0;
   const char *from  = IIF( text, text, "" );
   int         first = col;
   int         last;

   if( !appClipSet )
   {
      appClip( 0, 0, MaxRow(), MaxCol() );
      appClipSet = F;
   }

   if( width < 0 )
      width = appLength( from );

   last = col + width - 1;
   if( row < appClipTop || row > appClipBottom )
      return;

   if( first < appClipLeft )
   {
      from  = appAt( from, appClipLeft - first );
      first = appClipLeft;
   }

   if( last > appClipRight )
      last = appClipRight;

   if( last - first + 1 > APP_OUT_MAX )
      last = first + APP_OUT_MAX - 1;

   if( first > last )
      return;

   for( int cell = first; cell <= last; ++cell )
   {
      int bytes = appBytes( from );

      if( bytes )
      {
         memcpy( buffer + used, from, ( size_t )bytes );
         used += ( size_t )bytes;
         from += bytes;
      }
      else
         buffer[ used++ ] = ' ';
   }

   buffer[ used ] = '\0';
   DispOutAt( row, first, buffer, color );
}

void appFill( int top, int left, int bottom, int right, const char *color )
{
   for( int row = top; row <= bottom; ++row )
      appOut( row, left, "", right - left + 1, color );
}

static int appScrollWide( void )
{
   return appGadgetWidth( GD_UP );
}

static void appScrollCell( xBool vertical, int offset, int along, const char *text, int width, const char *color )
{
   if( vertical )
      appOut( along, offset, text, width, color );
   else
      appOut( offset, along, text, width, color );
}

static int appScrollArrow( xBool vertical )
{
   return IIF( vertical, 1, appScrollWide() );
}

static int appScrollThumb( int length, int pos, int page, int total, int *size )
{
   int thumb = 0;

   *size = 0;
   if( length > 0 && page > 0 && total > page )
   {
      *size = length * page / total;
      *size = IIF( *size < 1, 1, *size );
      thumb = ( length - *size ) * pos / ( total - 1 );
      thumb = IIF( thumb < 0, 0, IIF( thumb > length - *size, length - *size, thumb ) );
   }

   return thumb;
}

static void appScrollBar( xBool vertical, int offset, int start, int end, int pos, int page, int total )
{
   int wide   = appScrollWide();
   int arrow  = appScrollArrow( vertical );
   int across = IIF( vertical, wide, 1 );
   int length = end - start + 1 - 2 * arrow;
   int size;
   int thumb = appScrollThumb( length, pos, page, total, &size );

   appScrollCell( vertical, offset, start, appGadget( IIF( vertical, GD_UP, GD_LEFT ) ), wide, APP_CLR_SCROLL );
   appScrollCell( vertical, offset, end - arrow + 1, appGadget( IIF( vertical, GD_DOWN, GD_RIGHT ) ), wide, APP_CLR_SCROLL );
   for( int i = 0; i < length; ++i )
      appScrollCell( vertical, offset, start + arrow + i, "", across, IIF( i >= thumb && i < thumb + size, APP_CLR_THUMB, APP_CLR_TRACK ) );
}

int appWindowRing( const Window *window )
{
   return IIF( window->border && window->bottom - window->top >= 2 && window->right - window->left >= 2 && appGadgetPictures(), 1, 0 );
}

void appWindowClient( const Window *window, int *top, int *left, int *bottom, int *right )
{
   int ring = appWindowRing( window );

   *top    = window->top + IIF( window->title || window->border, 1, 0 ) + IIF( window->menuCount, 1, 0 );
   *left   = window->left + IIF( window->border, 1, 0 );
   *bottom = window->bottom - IIF( ring, 1 + IIF( window->hScroll, 1, 0 ), IIF( window->border || window->hScroll, 1, 0 ) ) -
             IIF( window->status, 1, 0 );
   *right  = window->right - IIF( window->vScroll, ring + appScrollWide(), IIF( window->border, 1, 0 ) );
}

static xBool appScrollPlace( const Window *window, xBool vertical, int *offset, int *start, int *end )
{
   int ring = appWindowRing( window );

   if( vertical )
   {
      *offset = window->right - ring - appScrollWide() + 1;
      *start  = window->top + IIF( window->title || window->border, 1, 0 );
      *end    = window->bottom - IIF( ring, 1 + IIF( window->hScroll, 1, 0 ), IIF( window->hScroll || window->border, 1, 0 ) );
   }
   else
   {
      *offset = window->bottom - ring;
      *start  = window->left + ring;
      *end    = window->right - ring - IIF( window->vScroll, appScrollWide(), 0 );
   }

   return IIF( vertical, window->vScroll, window->hScroll ) && *end > *start;
}

static xBool appTitleBoxes( const Window *window )
{
   int width = window->right - window->left + 1 - appWindowRing( window ) * 2;

   return width >= appGadgetWidth( GD_SYSTEM ) + appGadgetWidth( GD_MAXIMIZE ) * 2 + 3;
}

static int appTitleBox( const Window *window, xBool last )
{
   if( window->full )
      return IIF( last, IIF( GtIsMaximized(), GD_RESTORE, GD_MAXIMIZE ), GD_MINIMIZE );

   if( last )
      return IIF( window->maximized && !window->minimized, GD_RESTORE, GD_MAXIMIZE );

   return IIF( window->minimized, GD_RESTORE, GD_MINIMIZE );
}

static xBool appSizePlace( const Window *window, int *row, int *col )
{
   int ring = appWindowRing( window );

   *row = window->bottom - ring;
   *col = window->right - ring - appScrollWide() + 1;

   return window->vScroll && window->hScroll && !window->minimized;
}

static xBool appCanFocus( const Control *ctrl )
{
   return ctrl->enabled && ctrl->canFocus && ctrl->visible;
}

static int appFocusFind( const Window *window, int from, int step, xBool wrap )
{
   int position = from;

   for( int i = 0; i < window->count; ++i )
   {
      position += step;
      if( position < 0 || position >= window->count )
      {
         if( !wrap )
            return -1;

         position = IIF( step > 0, 0, window->count - 1 );
      }

      if( appCanFocus( window->controls[ position ] ) )
         return position;
   }

   return -1;
}

static Control *appScrollTarget( const Window *window, int *position )
{
   int first = -1;

   if( window->focus >= 0 && window->focus < window->count && window->controls[ window->focus ]->scroll )
      first = window->focus;

   for( int i = 0; first < 0 && i < window->count; ++i )
   {
      if( window->controls[ i ]->scroll && window->controls[ i ]->visible )
         first = i;
   }

   if( position )
      *position = first;

   return IIF( first >= 0, window->controls[ first ], NULL );
}

static void appMaximizedFrame( const Window *window, int *top, int *left, int *bottom, int *right )
{
   const App *root = window->app;

   while( root->parent )
      root = root->parent;

   *top    = 0;
   *left   = 0;
   *bottom = MaxRow();
   *right  = MaxCol();
   if( root->main != window )
      appWindowClient( root->main, top, left, bottom, right );
}

static void appWindowKeep( Window *window )
{
   int down   = IIF( window->bottom > MaxRow(), MaxRow() - window->bottom, 0 );
   int across = IIF( window->right > MaxCol(), MaxCol() - window->right, 0 );

   down   = IIF( window->top + down < 0, -window->top, down );
   across = IIF( window->left + across < 0, -window->left, across );
   window->top += down;
   window->bottom += down;
   window->left += across;
   window->right += across;
}

static void appWindowLayout( Window *window )
{
   int top, left, bottom, right;

   if( window->full )
   {
      window->top    = 0;
      window->left   = 0;
      window->bottom = MaxRow();
      window->right  = MaxCol();
   }

   if( window->maximized && !window->minimized )
   {
      appMaximizedFrame( window, &top, &left, &bottom, &right );
      window->top    = top;
      window->left   = left;
      window->bottom = bottom;
      window->right  = right;
   }

   appWindowKeep( window );
   appWindowClient( window, &top, &left, &bottom, &right );
   for( int i = 0; i < window->count; ++i )
   {
      Control *ctrl       = window->controls[ i ];
      int      ctrlTop    = top + ctrl->row;
      int      ctrlLeft   = left + ctrl->col;
      int      height     = IIF( ctrl->height > 0, ctrl->height, bottom - ctrlTop + 1 + ctrl->height );
      int      width      = IIF( ctrl->width > 0, ctrl->width, right - ctrlLeft + 1 + ctrl->width );
      int      ctrlBottom = ctrlTop + height - 1;
      int      ctrlRight  = ctrlLeft + width - 1;

      ctrl->visible = height > 0 && width > 0 && ctrl->row >= 0 && ctrl->col >= 0 && ctrlBottom <= bottom && ctrlRight <= right;
      if( !ctrl->placed || ctrlTop != ctrl->top || ctrlLeft != ctrl->left || ctrlBottom != ctrl->bottom || ctrlRight != ctrl->right )
      {
         ctrl->top    = ctrlTop;
         ctrl->left   = ctrlLeft;
         ctrl->bottom = ctrlBottom;
         ctrl->right  = ctrlRight;
         ctrl->placed = T;
         if( ctrl->place )
            ctrl->place( ctrl );
      }
   }
}

static void appLayout( App *app )
{
   appWindowLayout( app->main );
   for( int i = 0; i < app->windowCount; ++i )
      appWindowLayout( app->windows[ i ] );
}

static void appFrameCell( const Window *window, const char *under, int row, int col, int gadget, int ink )
{
   int width = window->right - window->left + 1;
   int back  = ColorToN( APP_CLR_CLIENT ) >> 4;

   if( under )
      back = ( unsigned char )under[ ( ( row - window->top ) * width + col - window->left ) * APP_SAVED_CELL + 2 ] >> 4;

   appOut( row, col, appGadget( gadget ), 1, NToColor( ink | back << 4, T ) );
}

static void appFrameDraw( const Window *window, const char *under, xBool active )
{
   int ink = ColorToN( IIF( active, APP_CLR_TITLE, APP_CLR_TITLE_OFF ) ) >> 4;

   for( int row = window->top + 1; row < window->bottom; ++row )
   {
      appFrameCell( window, under, row, window->left, GD_EDGE_LEFT, ink );
      appFrameCell( window, under, row, window->right, GD_EDGE_RIGHT, ink );
   }

   for( int col = window->left + 1; col < window->right; ++col )
   {
      appFrameCell( window, under, window->bottom, col, GD_EDGE_BOTTOM, ink );
      if( !window->title )
         appFrameCell( window, under, window->top, col, GD_EDGE_TOP, ink );
   }

   appFrameCell( window, under, window->top, window->left, IIF( window->title, GD_EDGE_LEFT, GD_CORNER_TOP_LEFT ), ink );
   appFrameCell( window, under, window->top, window->right, IIF( window->title, GD_EDGE_RIGHT, GD_CORNER_TOP_RIGHT ), ink );
   appFrameCell( window, under, window->bottom, window->left, GD_CORNER_BOTTOM_LEFT, ink );
   appFrameCell( window, under, window->bottom, window->right, GD_CORNER_BOTTOM_RIGHT, ink );
}

static void appTitleDraw( const Window *window, xBool active )
{
   const char *color   = IIF( active, APP_CLR_TITLE, APP_CLR_TITLE_OFF );
   const char *gadget  = IIF( active, APP_CLR_GADGET, APP_CLR_GADGET_OFF );
   int         ring    = appWindowRing( window );
   int         left    = window->left + ring;
   int         right   = window->right - ring;
   int         width   = right - left + 1;
   int         system  = appGadgetWidth( GD_SYSTEM );
   int         size    = appGadgetWidth( GD_MAXIMIZE );
   xBool       gadgets = appTitleBoxes( window );
   int         room    = width - IIF( gadgets, system + size * 2 + 1, 0 );
   int         length  = appLength( window->title );

   length = IIF( length > room, room, length );
   appOut( window->top, left, "", width, color );
   appOut( window->top, left + ( width - length ) / 2, window->title, length, color );
   if( gadgets )
   {
      appOut( window->top, left, appGadget( GD_SYSTEM ), system, gadget );
      appOut( window->top, right - size * 2 + 1, appGadget( appTitleBox( window, F ) ), size, gadget );
      appOut( window->top, right - size + 1, appGadget( appTitleBox( window, T ) ), size, gadget );
   }
}

static void appWindowDraw( Window *window, xBool active )
{
   int      info[ SI_COUNT ] = { 0 };
   int      top, left, bottom, right;
   int      offset, start, end;
   Control *target = appScrollTarget( window, NULL );
   int      ring   = appWindowRing( window );
   int      sizeRow, sizeCol;

   appWindowClient( window, &top, &left, &bottom, &right );
   appClip( window->top, window->left, window->bottom, window->right );

   if( window->minimized )
   {
      appTitleDraw( window, active );
      appClipOff();
      return;
   }

   if( ring )
   {
      char *under = NULL;

      if( window->top >= 0 && window->left >= 0 && window->bottom <= MaxRow() && window->right <= MaxCol() )
         under = SaveScreen( window->top, window->left, window->bottom, window->right );

      appFill( window->top, window->left + 1, window->bottom - 1, window->right - 1, APP_CLR_CLIENT );
      appFrameDraw( window, under, active );
      free( under );
   }
   else
   {
      appFill( window->top, window->left, window->bottom, window->right, APP_CLR_CLIENT );
      if( window->border && window->bottom > window->top && window->right > window->left )
         DispBox( window->top, window->left, window->bottom, window->right, B_SINGLE, APP_CLR_FRAME );
   }

   if( window->title )
      appTitleDraw( window, active );

   if( window->menuCount )
      appMenuBarDraw( window, -1 );

   if( window->status )
   {
      appOut( bottom + 1, left, "", right - left + 1, APP_CLR_STATUS );
      appOut( bottom + 1, left + 1, window->status, right - left, APP_CLR_STATUS );
   }

   if( target )
      target->scroll( target, info );

   if( appScrollPlace( window, T, &offset, &start, &end ) )
      appScrollBar( T, offset, start, end, info[ SI_VPOS ], info[ SI_VPAGE ], info[ SI_VTOTAL ] );

   if( appScrollPlace( window, F, &offset, &start, &end ) )
      appScrollBar( F, offset, start, end, info[ SI_HPOS ], info[ SI_HPAGE ], info[ SI_HTOTAL ] );

   if( appSizePlace( window, &sizeRow, &sizeCol ) )
      appOut( sizeRow, sizeCol, appGadget( GD_SIZE ), appScrollWide(), APP_CLR_SCROLL );

   appClip( top, left, bottom, right );
   for( int i = 0; i < window->count; ++i )
   {
      Control *ctrl = window->controls[ i ];

      if( ctrl->visible && ctrl->display )
         ctrl->display( ctrl );
   }

   appClipOff();
}

static void appDraw( App *app, xBool top )
{
   if( app->parent )
      appDraw( app->parent, F );
   else if( !app->main->full )
      appFill( 0, 0, MaxRow(), MaxCol(), APP_CLR_CLIENT );

   appLayout( app );
   appWindowDraw( app->main, top && app->active == app->main );
   for( int i = 0; i < app->windowCount; ++i )
      appWindowDraw( app->windows[ i ], top && app->active == app->windows[ i ] );

   app->dirty = F;
}

void appDrawAll( App *app )
{
   DispBegin();
   appDraw( app, T );
   DispEnd();
}

void appDirty( App *app )
{
   if( app )
      app->dirty = T;
}

static xBool appAreaCovered( const Control *ctrl, int top, int left, int bottom, int right )
{
   const App *app = ControlGetApp( ctrl );
   xBool      over;

   if( !app || !ctrl->window )
      return F;

   over = ctrl->window->main;
   for( int i = 0; i < app->windowCount; ++i )
   {
      const Window *window = app->windows[ i ];

      if( over && window->top <= bottom && window->bottom >= top && window->left <= right && window->right >= left )
         return T;

      if( window == ctrl->window )
         over = T;
   }

   return F;
}

xBool appCovered( const Control *ctrl )
{
   return appAreaCovered( ctrl, ctrl->top, ctrl->left, ctrl->bottom, ctrl->right );
}

char *appKeep( const Control *ctrl )
{
   if( !appCovered( ctrl ) )
      return NULL;

   DispBegin();

   return SaveScreen( 0, 0, MaxRow(), MaxCol() );
}

void appKeepEnd( char *screen )
{
   if( !screen )
      return;

   RestScreen( 0, 0, MaxRow(), MaxCol(), screen );
   free( screen );
   DispEnd();
}

static Control *appWanted( App *app )
{
   Window *window = app->active;

   if( !app->running || !window )
      return NULL;

   if( window->focus < 0 || window->focus >= window->count || !appCanFocus( window->controls[ window->focus ] ) )
      window->focus = appFocusFind( window, -1, 1, F );

   return IIF( window->focus >= 0, window->controls[ window->focus ], NULL );
}

static void appBlur( App *app )
{
   Control *ctrl = app->focused;

   if( !ctrl )
      return;

   app->focused   = NULL;
   ctrl->hasFocus = F;
   if( ctrl->focus )
      ctrl->focus( ctrl, F );

   app->dirty = T;
}

static void appFocusSync( App *app )
{
   Control *wanted = appWanted( app );

   if( wanted == app->focused )
      return;

   appBlur( app );
   appLayout( app );
   wanted       = appWanted( app );
   app->focused = wanted;
   if( wanted )
   {
      wanted->hasFocus = T;
      if( wanted->focus )
         wanted->focus( wanted, T );
   }

   app->dirty = T;
}

static void appCursor( App *app )
{
   if( app->focused && app->focused->visible && app->focused->cursor )
   {
      app->focused->cursor( app->focused );
      if( appAreaCovered( app->focused, Row(), Col(), Row(), Col() ) )
         SetCursor( SC_NONE );
   }
   else
      SetCursor( SC_NONE );
}

static void appFocusStep( App *app, Window *window, int step )
{
   int position = appFocusFind( window, window->focus, step, T );

   if( position >= 0 && position != window->focus )
   {
      window->focus = position;
      app->dirty    = T;
   }
}

void appAction( App *app, Control *ctrl )
{
   AppAction action = ctrl->action;
   xBool     closes = ctrl->closes;
   int       result = ctrl->result;

   if( !action && !closes )
      return;

   if( app->focused && app->focused->commit )
      app->focused->commit( app->focused );

   if( action )
      action( app, ctrl );

   if( closes )
      AppClose( app, result );

   if( app->focused && app->focused->reload )
      app->focused->reload( app->focused );

   app->dirty = T;
}

static void appMenuOpen( App *app, Window *window, int position )
{
   Control *chosen = appMenuRun( app, window, position );

   app->dirty = T;
   if( chosen )
      appAction( app, chosen );
}

static void appPress( App *app, Window *window, int position )
{
   Control *ctrl = window->controls[ position ];

   if( appCanFocus( ctrl ) )
   {
      window->focus = position;
      appFocusSync( app );
   }

   app->dirty = T;
   if( app->running && ctrl->enabled && ctrl->press )
      ctrl->press( ctrl );
}

static xBool appShortcut( App *app, Window *window, int key )
{
   Window *places[ 2 ] = { window, IIF( window != app->main, app->main, NULL ) };

   if( !key )
      return F;

   for( int i = 0; i < 2 && places[ i ]; ++i )
   {
      Control *item     = appMenuItemKey( places[ i ], key );
      int      position = appMenuKey( places[ i ], key );

      if( item )
      {
         appAction( app, item );
         return T;
      }

      if( position >= 0 )
      {
         appMenuOpen( app, places[ i ], position );
         return T;
      }
   }

   for( int i = 0; i < window->count; ++i )
   {
      Control *ctrl = window->controls[ i ];

      if( ctrl->key == key && ctrl->enabled && ctrl->visible )
      {
         appPress( app, window, i );
         return T;
      }
   }

   return F;
}

static xBool appCloseAsk( App *app )
{
   if( app->onKey && app->onKey( app, K_CLOSE ) )
      return F;

   AppClose( app, 0 );

   return T;
}

void appQuitKey( App *app )
{
   if( appCloseAsk( app ) && app->parent )
      appQuit = T;

   app->dirty = T;
}

int appInkey( void )
{
   int key = Inkey( 0, INKEY_ALL | INKEY_MWHEEL | INKEY_GTEVENT );

   if( key == K_INS && GtIsShift() )
      key = AK_SH_INS;
   else if( key == K_DEL && GtIsShift() )
      key = AK_SH_DEL;

   return key;
}

static xBool appMouseMoved( App *app )
{
   int key = appInkey();

   if( key == K_CLOSE )
      appQuitKey( app );

   return key == K_MOUSEMOVE;
}

static void appGadgetPushed( int row, int col, int gadget, const char *color )
{
   int attribute = ColorToN( color );

   appOut( row, col, appGadget( gadget ), appGadgetWidth( gadget ),
           NToColor( ( ( attribute >> 4 ) & 0x0F ) | ( ( attribute & 0x0F ) << 4 ), T ) );
}

static xBool appGadgetPush( App *app, int row, int col, int gadget, const char *color )
{
   int key;

   appDrawAll( app );
   appGadgetPushed( row, col, gadget, color );
   do
      key = appInkey();
   while( key == K_MOUSEMOVE );

   if( key == K_CLOSE )
      appQuitKey( app );

   app->dirty = T;

   return key == K_LBUTTONUP && MRow() == row && MCol() >= col && MCol() < col + appGadgetWidth( gadget );
}

xBool appGadgetHeld( App *app, int row, int col, int gadget, const char *color, xBool first )
{
   int key;

   if( !app->running || !MLeftDown() )
      return F;

   appDrawAll( app );
   appGadgetPushed( row, col, gadget, color );
   do
      key = Inkey( IIF( first, 0.4, 0.05 ), INKEY_ALL | INKEY_MWHEEL | INKEY_GTEVENT );
   while( key == K_MOUSEMOVE );

   if( key == K_CLOSE )
      appQuitKey( app );

   app->dirty = T;

   return key == 0 && MLeftDown();
}

static Window *appWindowAt( const App *app, int row, int col )
{
   for( int i = app->windowCount; i >= 0; --i )
   {
      Window *window = IIF( i, app->windows[ i - 1 ], app->main );

      if( row >= window->top && row <= window->bottom && col >= window->left && col <= window->right )
         return window;
   }

   return NULL;
}

static void appMinimize( App *app, Window *window )
{
   if( window->minimized )
   {
      if( window->top + window->height > MaxRow() )
         window->top = IIF( window->height > MaxRow(), 0, MaxRow() - window->height );

      window->bottom = window->top + window->height;
   }
   else
   {
      window->height = window->bottom - window->top;
      window->bottom = window->top;
   }

   window->minimized = !window->minimized;
   app->dirty        = T;
}

static void appMaximize( App *app, Window *window )
{
   int top, left, bottom, right;

   if( window->minimized )
   {
      appMinimize( app, window );
      if( window->maximized )
         return;
   }

   if( window->maximized )
   {
      window->top    = window->normal[ 0 ];
      window->left   = window->normal[ 1 ];
      window->bottom = window->normal[ 2 ];
      window->right  = window->normal[ 3 ];
   }
   else
   {
      appMaximizedFrame( window, &top, &left, &bottom, &right );
      window->normal[ 0 ] = window->top;
      window->normal[ 1 ] = window->left;
      window->normal[ 2 ] = window->bottom;
      window->normal[ 3 ] = window->right;
      window->top         = top;
      window->left        = left;
      window->bottom      = bottom;
      window->right       = right;
   }

   window->maximized = !window->maximized;
   app->dirty        = T;
}

static void appSizeKeep( const Window *window, int *bottom, int *right )
{
   int height = 5;
   int width  = appGadgetWidth( GD_SYSTEM ) + appGadgetWidth( GD_MAXIMIZE ) * 2 + 4;

   *bottom = IIF( *bottom < window->top + height, window->top + height, *bottom );
   *bottom = IIF( *bottom > MaxRow(), MaxRow(), *bottom );
   *right  = IIF( *right < window->left + width, window->left + width, *right );
   *right  = IIF( *right > MaxCol(), MaxCol(), *right );
}

static void appResize( App *app, Window *window, int row, int col )
{
   int down   = window->bottom - row;
   int across = window->right - col;

   while( appMouseMoved( app ) )
   {
      int bottom = MRow() + down;
      int right  = MCol() + across;

      appSizeKeep( window, &bottom, &right );
      if( bottom != window->bottom || right != window->right )
      {
         window->bottom = bottom;
         window->right  = right;
         appDrawAll( app );
      }
   }

   app->dirty = T;
}

static void appDrag( App *app, Window *window, int col )
{
   int height = window->bottom - window->top;
   int width  = window->right - window->left;
   int hold   = col - window->left;

   while( appMouseMoved( app ) )
   {
      int top  = MRow();
      int left = MCol() - hold;

      top  = IIF( top > MaxRow() - height, MaxRow() - height, top );
      top  = IIF( top < 0, 0, top );
      left = IIF( left > MaxCol() - width, MaxCol() - width, left );
      left = IIF( left < 0, 0, left );
      if( top != window->top || left != window->left )
      {
         window->top    = top;
         window->left   = left;
         window->bottom = top + height;
         window->right  = left + width;
         appDrawAll( app );
      }
   }

   app->dirty = T;
}

static void appFrameKeys( App *app, Window *window, xBool size )
{
   int   before[ 4 ] = { window->top, window->left, window->bottom, window->right };
   int   height      = window->bottom - window->top;
   int   width       = window->right - window->left;
   xBool open        = T;

   while( open )
   {
      int down   = 0;
      int across = 0;
      int top, left, bottom, right;

      switch( appInkey() )
      {
      case K_UP:
         down = -1;
         break;

      case K_DOWN:
         down = 1;
         break;

      case K_LEFT:
         across = -1;
         break;

      case K_RIGHT:
         across = 1;
         break;

      case K_ESC:
         window->top    = before[ 0 ];
         window->left   = before[ 1 ];
         window->bottom = before[ 2 ];
         window->right  = before[ 3 ];
         open           = F;
         break;

      case K_CLOSE:
         appQuitKey( app );
         open = F;
         break;

      case K_ENTER:
      case K_LBUTTONDOWN:
         open = F;
         break;

      default:
         break;
      }

      if( !down && !across )
         continue;

      if( size )
      {
         bottom = window->bottom + down;
         right  = window->right + across;
         appSizeKeep( window, &bottom, &right );
      }
      else
      {
         top          = window->top + down;
         left         = window->left + across;
         top          = IIF( top > MaxRow() - height, MaxRow() - height, top );
         top          = IIF( top < 0, 0, top );
         left         = IIF( left > MaxCol() - width, MaxCol() - width, left );
         left         = IIF( left < 0, 0, left );
         window->top  = top;
         window->left = left;
         bottom       = top + height;
         right        = left + width;
      }

      window->bottom = bottom;
      window->right  = right;
      appDrawAll( app );
   }

   app->dirty = T;
}

static void appSystemMenu( App *app, Window *window )
{
   int      left     = window->left + appWindowRing( window );
   xBool    large    = IIF( window->full, GtIsMaximized(), window->maximized && !window->minimized );
   xBool    fixed    = window->full || window->maximized;
   Menu    *menu     = MenuNew( "", 0, NULL );
   Control *restore  = MenuAdd( menu, "Restore", 0, OPTS(.disabled = !large && !window->minimized ) );
   Control *move     = MenuAdd( menu, "Move", 0, OPTS(.disabled = fixed ) );
   Control *size     = MenuAdd( menu, "Size", 0, OPTS(.disabled = fixed || window->minimized ) );
   Control *minimize = MenuAdd( menu, "Minimize", 0, OPTS(.disabled = window->minimized ) );
   Control *maximize = MenuAdd( menu, "Maximize", 0, OPTS(.disabled = large ) );
   Control *close;
   Control *chosen;
   int      key;

   MenuAddLine( menu );
   close  = MenuAdd( menu, "Close", IIF( window->main, 0, K_CTRL_F4 ), NULL );
   chosen = appMenuPopup( app, menu, window->top, left, &key );
   if( !chosen && key == K_LDBLCLK && MRow() == window->top && MCol() >= left && MCol() < left + appGadgetWidth( GD_SYSTEM ) )
      chosen = close;

   if( chosen == move || chosen == size )
      appFrameKeys( app, window, chosen == size );
   else if( chosen == close && window->main )
      appCloseAsk( app );
   else if( chosen == close )
      WindowClose( window );
   else if( chosen && window->full )
   {
      if( chosen == minimize )
         GtSetMinimized( T );
      else
         GtSetMaximized( chosen == maximize );
   }
   else if( chosen == minimize || ( chosen == restore && window->minimized ) )
      appMinimize( app, window );
   else if( chosen )
      appMaximize( app, window );

   MenuFree( menu );
   app->dirty = T;
}

static void appTitleClick( App *app, Window *window, int col, xBool twice )
{
   int   size  = appGadgetWidth( GD_MAXIMIZE );
   int   ring  = appWindowRing( window );
   int   left  = window->left + ring;
   int   right = window->right - ring;
   xBool boxes = appTitleBoxes( window );

   if( boxes && col >= left && col < left + appGadgetWidth( GD_SYSTEM ) )
   {
      if( appGadgetPush( app, window->top, left, GD_SYSTEM, APP_CLR_GADGET ) )
         appSystemMenu( app, window );
   }
   else if( boxes && col > right - size * 2 && col <= right )
   {
      xBool last = col > right - size;

      if( !appGadgetPush( app, window->top, right - size * IIF( last, 1, 2 ) + 1, appTitleBox( window, last ), APP_CLR_GADGET ) )
         return;

      if( !window->full )
      {
         if( last )
            appMaximize( app, window );
         else
            appMinimize( app, window );
      }
      else if( last )
         GtSetMaximized( !GtIsMaximized() );
      else
         GtSetMinimized( T );
   }
   else if( twice && window->full )
      GtSetMaximized( !GtIsMaximized() );
   else if( twice && window->minimized )
      appMinimize( app, window );
   else if( twice )
      appMaximize( app, window );
   else if( !window->full && !window->maximized )
      appDrag( app, window, col );
}

static void appSend( App *app, Control *ctrl, int key, int times )
{
   for( int i = 0; i < times && ctrl->enabled && ctrl->event; ++i )
      ctrl->event( ctrl, key );

   app->dirty = T;
}

static int appScrollPart( xBool vertical, int at, int start, int end, int pos, int page, int total )
{
   int arrow = appScrollArrow( vertical );
   int size;
   int thumb = start + arrow + appScrollThumb( end - start + 1 - 2 * arrow, pos, page, total, &size );

   if( at < start + arrow )
      return -1;

   if( at > end - arrow )
      return 1;

   return IIF( !size, 0, IIF( at < thumb, -2, IIF( at >= thumb + size, 2, 0 ) ) );
}

static void appScrollDrag( App *app, Window *window, Control *target, xBool vertical, int at )
{
   int   arrow = appScrollArrow( vertical );
   int   hold  = -1;
   int   last  = -1;
   xBool held  = T;

   while( held )
   {
      int info[ SI_COUNT ] = { 0 };
      int offset, start, end;
      int total, room, size, thumb, wanted;

      if( !appScrollPlace( window, vertical, &offset, &start, &end ) )
         break;

      target->scroll( target, info );
      total = info[ IIF( vertical, SI_VTOTAL, SI_HTOTAL ) ];
      room  = end - start + 1 - 2 * arrow;
      thumb = appScrollThumb( room, info[ IIF( vertical, SI_VPOS, SI_HPOS ) ], info[ IIF( vertical, SI_VPAGE, SI_HPAGE ) ], total, &size );
      room -= size;
      if( !size || room < 1 )
         break;

      if( hold < 0 )
         hold = at - start - arrow - thumb;
      else
      {
         wanted = at - start - arrow - hold;
         wanted = IIF( wanted < 0, 0, IIF( wanted > room, room, wanted ) );
         wanted = ( wanted * ( total - 1 ) + room - 1 ) / room;
         if( wanted != last )
         {
            last = wanted;
            target->seek( target, vertical, wanted );
            appDrawAll( app );

            if( !app->running || !MLeftDown() )
               break;
         }
      }

      held = appMouseMoved( app );
      at   = IIF( vertical, MRow(), MCol() );
   }

   app->dirty = T;
}

static xBool appScrollClick( App *app, Window *window, int row, int col )
{
   int      info[ SI_COUNT ] = { 0 };
   int      offset, start, end;
   int      position;
   Control *target   = appScrollTarget( window, &position );
   xBool    vertical = T;
   int      part;
   int      key = 0;

   if( target )
      target->scroll( target, info );

   if( appScrollPlace( window, T, &offset, &start, &end ) && col >= offset && col < offset + appScrollWide() && row >= start && row <= end )
   {
      part = appScrollPart( T, row, start, end, info[ SI_VPOS ], info[ SI_VPAGE ], info[ SI_VTOTAL ] );
      key  = IIF( part == -1, K_UP, IIF( part == 1, K_DOWN, IIF( part == -2, K_PGUP, IIF( part == 2, K_PGDN, 0 ) ) ) );
   }
   else if( appScrollPlace( window, F, &offset, &start, &end ) && row == offset && col >= start && col <= end )
   {
      vertical = F;
      part     = appScrollPart( F, col, start, end, info[ SI_HPOS ], info[ SI_HPAGE ], info[ SI_HTOTAL ] );
      key      = IIF( part < 0, K_LEFT, IIF( part > 0, K_RIGHT, 0 ) );
   }
   else
      return F;

   if( !target || !appCanFocus( target ) )
      return T;

   window->focus = position;
   appFocusSync( app );
   if( !key )
   {
      if( target->seek )
         appScrollDrag( app, window, target, vertical, IIF( vertical, row, col ) );
   }
   else if( part == -1 || part == 1 )
   {
      int   gadget = IIF( vertical, IIF( part < 0, GD_UP, GD_DOWN ), IIF( part < 0, GD_LEFT, GD_RIGHT ) );
      int   along  = IIF( part < 0, start, end - appScrollArrow( vertical ) + 1 );
      xBool held   = T;

      for( int i = 0; held; ++i )
      {
         appSend( app, target, key, 1 );
         held = appGadgetHeld( app, IIF( vertical, along, offset ), IIF( vertical, offset, along ), gadget, APP_CLR_SCROLL, i == 0 );
      }
   }
   else
      appSend( app, target, key, 1 );

   return T;
}

static int appControlAt( const Window *window, int row, int col )
{
   int top, left, bottom, right;

   appWindowClient( window, &top, &left, &bottom, &right );
   if( row < top || row > bottom || col < left || col > right )
      return -1;

   for( int position = window->count - 1; position >= 0; --position )
   {
      const Control *ctrl = window->controls[ position ];

      if( ctrl->visible && ctrl->enabled && row >= ctrl->top && row <= ctrl->bottom && col >= ctrl->left && col <= ctrl->right )
         return position;
   }

   return -1;
}

static void appMouse( App *app, int key )
{
   int      row = MRow();
   int      col = MCol();
   int      top, left, bottom, right;
   int      sizeRow, sizeCol;
   int      position;
   Window  *window;
   Control *ctrl = NULL;

   window = appWindowAt( app, row, col );

   if( key == K_MWFORWARD || key == K_MWBACKWARD )
   {
      position = IIF( window, appControlAt( window, row, col ), -1 );
      ctrl     = IIF( position >= 0 && window->controls[ position ]->scroll, window->controls[ position ], app->focused );
      if( ctrl )
         appSend( app, ctrl, IIF( key == K_MWFORWARD, K_UP, K_DOWN ), 3 );

      return;
   }

   if( ( key != K_LBUTTONDOWN && key != K_LDBLCLK ) || !window )
      return;

   appWindowClient( window, &top, &left, &bottom, &right );
   if( !window->main || row >= top )
      AppSetActive( app, window );

   if( window->title && row == window->top )
   {
      appTitleClick( app, window, col, key == K_LDBLCLK );
      return;
   }

   if( appScrollClick( app, window, row, col ) )
      return;

   if( ( appSizePlace( window, &sizeRow, &sizeCol ) && row == sizeRow && col >= sizeCol && col < sizeCol + appScrollWide() ) ||
       ( window->border && !window->minimized && row == window->bottom && col == window->right ) )
   {
      if( !window->full && !window->maximized )
         appResize( app, window, row, col );

      return;
   }

   if( window->menuCount && row == appMenuRow( window ) )
   {
      if( ( position = appMenuHit( window, row, col ) ) >= 0 )
         appMenuOpen( app, window, position );

      return;
   }

   if( ( position = appControlAt( window, row, col ) ) < 0 )
      return;

   ctrl = window->controls[ position ];
   if( appCanFocus( ctrl ) )
   {
      window->focus = position;
      appFocusSync( app );
   }

   app->dirty = T;
   if( app->running && ctrl->enabled && ctrl->click )
      ctrl->click( ctrl, row, col, key == K_LDBLCLK );
}

static void appKey( App *app, int key )
{
   Window  *window = app->active;
   Control *ctrl   = app->focused;
   xBool    command;
   int      result = CE_IGNORED;
   int      position;

   if( key == 0 || key == K_MOUSEMOVE )
      return;

   if( key == K_CLOSE )
   {
      appQuitKey( app );
      return;
   }

   if( key == K_RESIZE )
   {
      app->dirty = T;
      return;
   }

   if( key > K_MOUSEMOVE && key <= K_MWBACKWARD )
   {
      appMouse( app, key );
      return;
   }

   if( key >= K_RESIZE && key <= K_MENU )
      return;

   command = !*GtKeyChar( key ) && ( key < 0 || key > 255 || key == K_F1 );
   if( command && appShortcut( app, window, key ) )
      return;

   if( ctrl && ctrl->enabled && ctrl->event )
      result = ctrl->event( ctrl, key );

   if( result == CE_IGNORED && !command && appShortcut( app, window, key ) )
      return;

   if( ( result == CE_IGNORED || ( result == CE_CANCEL && key == K_ESC ) ) && app->onKey && app->onKey( app, key ) )
   {
      app->dirty = T;
      return;
   }

   window = app->active;
   if( result == CE_IGNORED )
   {
      switch( key )
      {
      case K_TAB:
      case K_DOWN:
         result = CE_NEXT;
         break;

      case K_SH_TAB:
      case K_UP:
         result = CE_PREV;
         break;

      case K_ENTER:
         result = CE_ENTER;
         break;

      case K_ESC:
         result = CE_CANCEL;
         break;

      case K_F10:
         if( window->menuCount )
            appMenuOpen( app, window, 0 );
         else if( app->main->menuCount )
            appMenuOpen( app, app->main, 0 );

         return;

      case K_CTRL_F6:
         AppNextWindow( app );
         return;

      case K_ALT_MINUS:
         if( window->title )
            appSystemMenu( app, window );

         return;

      default:
         if( key == K_CTRL_F4 && !window->main )
            WindowClose( window );

         return;
      }
   }

   switch( result )
   {
   case CE_NEXT:
      appFocusStep( app, window, 1 );
      break;

   case CE_PREV:
      appFocusStep( app, window, -1 );
      break;

   case CE_ENTER:
      if( ( position = appFocusFind( window, window->focus, 1, F ) ) >= 0 )
      {
         window->focus = position;
         app->dirty    = T;
      }
      else if( window->main )
         AppClose( app, 1 );
      else
         appFocusStep( app, window, 1 );

      break;

   case CE_WRITE:
      AppClose( app, 1 );
      break;

   case CE_CANCEL:
      if( app->focused && app->focused->cancel )
         app->focused->cancel( app->focused );

      AppClose( app, 0 );
      break;

   default:
      break;
   }
}

static void appScreenBegin( const App *app, AppScreen *screen )
{
   SetMode( app->rows, app->cols );
   snprintf( screen->color, sizeof( screen->color ), "%s", SetColor( NULL ) );
   screen->cursor     = SetCursor( NIL );
   screen->blink      = SetBlink( F );
   screen->eventMask  = Set( _SET_EVENTMASK, INKEY_ALL | INKEY_MWHEEL | INKEY_GTEVENT );
   screen->scoreboard = Set( _SET_SCOREBOARD, F );
   screen->closeMode  = GtGetCloseMode();
   GtSetCloseMode( CLOSE_KEY );
   SetColor( APP_CLR_CLIENT );
   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
}

static void appScreenEnd( const AppScreen *screen )
{
   GtSetCloseMode( screen->closeMode );
   Set( _SET_SCOREBOARD, screen->scoreboard );
   Set( _SET_EVENTMASK, screen->eventMask );
   SetBlink( screen->blink );
   SetColor( screen->color );
   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   SetPos( 0, 0 );
   SetCursor( screen->cursor );
}

static Window *appWindowNew( App *app, xBool main )
{
   Window *window = appGrab( sizeof( Window ) );

   window->app    = app;
   window->main   = main;
   window->full   = main;
   window->border = !main;
   window->focus  = -1;

   return window;
}

void appWindowFree( Window *window )
{
   if( !window )
      return;

   for( int i = 0; i < window->menuCount; ++i )
   {
      window->menus[ i ]->window = NULL;
      MenuFree( window->menus[ i ] );
   }

   for( int i = 0; i < window->count; ++i )
   {
      window->controls[ i ]->window = NULL;
      ControlFree( window->controls[ i ] );
   }

   free( window->menus );
   free( window->controls );
   free( window->title );
   free( window->status );
   free( window );
}

static void appSweep( App *app )
{
   for( int i = 0; i < app->trashCount; ++i )
      appWindowFree( app->trash[ i ] );

   free( app->trash );
   app->trash      = NULL;
   app->trashCount = 0;
}

Control *WindowAdd( Window *window, Control *ctrl )
{
   if( !window || !ctrl || ctrl->window || ctrl->menu )
      return ctrl;

   ctrl->window     = window;
   window->controls = appAppend( window->controls, &window->count, ctrl );
   appDirty( window->app );

   return ctrl;
}

Menu *WindowAddMenu( Window *window, Menu *menu )
{
   if( !window || !menu || menu->window )
      return menu;

   menu->window  = window;
   window->menus = appAppend( window->menus, &window->menuCount, menu );
   appDirty( window->app );

   return menu;
}

void WindowClose( Window *window )
{
   App *app;
   int  position = 0;

   if( !window )
      return;

   app = window->app;
   if( window->main )
   {
      AppClose( app, 0 );
      return;
   }

   if( app->focused && app->focused->window == window )
      appBlur( app );

   while( position < app->windowCount && app->windows[ position ] != window )
      ++position;

   if( position == app->windowCount )
      return;

   memmove( &app->windows[ position ], &app->windows[ position + 1 ], ( size_t )( app->windowCount - position - 1 ) * sizeof( Window * ) );
   --app->windowCount;
   app->trash = appAppend( app->trash, &app->trashCount, window );
   if( app->active == window )
      app->active = IIF( app->windowCount, app->windows[ app->windowCount - 1 ], app->main );

   app->dirty = T;
}

App *WindowGetApp( const Window *window )
{
   return IIF( window, window->app, NULL );
}

void *WindowGetCargo( const Window *window )
{
   return IIF( window, window->cargo, NULL );
}

Control *WindowGetControl( const Window *window, int position )
{
   return IIF( window && position >= 0 && position < window->count, window->controls[ position ], NULL );
}

int WindowGetCount( const Window *window )
{
   return IIF( window, window->count, 0 );
}

Control *WindowGetFocus( const Window *window )
{
   return IIF( window && window->focus >= 0 && window->focus < window->count, window->controls[ window->focus ], NULL );
}

xBool WindowGetFrame( const Window *window, int *top, int *left, int *bottom, int *right )
{
   if( !window || !top || !left || !bottom || !right )
      return F;

   *top    = window->top;
   *left   = window->left;
   *bottom = window->bottom;
   *right  = window->right;

   return T;
}

const char *WindowGetTitle( const Window *window )
{
   return IIF( window, window->title, NULL );
}

Window *WindowNew( App *app, int top, int left, int bottom, int right, const char *title )
{
   Window *window;

   if( !app )
      return NULL;

   window         = appWindowNew( app, F );
   window->top    = top;
   window->left   = left;
   window->bottom = bottom;
   window->right  = right;
   appSet( &window->title, title );
   app->windows = appAppend( app->windows, &app->windowCount, window );
   if( app->running )
      app->active = window;

   app->dirty = T;

   return window;
}

xBool WindowSetBorder( Window *window, xBool border )
{
   if( !window )
      return F;

   window->border = border;
   appDirty( window->app );

   return T;
}

xBool WindowSetCargo( Window *window, void *cargo )
{
   if( !window )
      return F;

   window->cargo = cargo;

   return T;
}

xBool WindowSetFocus( Window *window, Control *ctrl )
{
   if( !window || !ctrl )
      return F;

   for( int i = 0; i < window->count; ++i )
   {
      if( window->controls[ i ] == ctrl )
      {
         window->focus = i;
         appDirty( window->app );
         return T;
      }
   }

   return F;
}

xBool WindowSetFrame( Window *window, int top, int left, int bottom, int right )
{
   if( !window || bottom < top || right < left )
      return F;

   if( window->full )
      window->border = T;

   window->full      = F;
   window->maximized = F;
   window->minimized = F;
   window->top       = top;
   window->left      = left;
   window->bottom    = bottom;
   window->right     = right;
   appDirty( window->app );

   return T;
}

xBool WindowSetScroll( Window *window, xBool vertical, xBool horizontal )
{
   if( !window )
      return F;

   window->vScroll = vertical;
   window->hScroll = horizontal;
   appDirty( window->app );

   return T;
}

xBool WindowSetStatus( Window *window, const char *text )
{
   if( !window )
      return F;

   appSet( &window->status, text );
   appDirty( window->app );

   return T;
}

xBool WindowSetTitle( Window *window, const char *title )
{
   if( !window )
      return F;

   appSet( &window->title, title );
   appDirty( window->app );

   return T;
}

Control *AppAdd( App *app, Control *ctrl )
{
   return WindowAdd( AppWindow( app ), ctrl );
}

void AppClose( App *app, int result )
{
   if( !app )
      return;

   app->result  = result;
   app->running = F;
}

int AppExec( App *app )
{
   int result;

   if( !app || app->running )
      return 0;

   result = AppRun( app );
   AppFree( app );

   return result;
}

void AppFree( App *app )
{
   if( !app || app->running )
      return;

   appSweep( app );
   for( int i = 0; i < app->windowCount; ++i )
      appWindowFree( app->windows[ i ] );

   appWindowFree( app->main );
   free( app->windows );
   free( app );
}

Window *AppGetActive( const App *app )
{
   return IIF( app, app->active, NULL );
}

void *AppGetCargo( const App *app )
{
   return IIF( app, app->cargo, NULL );
}

Window *AppGetWindow( const App *app, int position )
{
   return IIF( app && position >= 0 && position < app->windowCount, app->windows[ position ], NULL );
}

int AppGetWindowCount( const App *app )
{
   return IIF( app, app->windowCount, 0 );
}

App *AppNew( void )
{
   App *app = appGrab( sizeof( App ) );

   app->main   = appWindowNew( app, T );
   app->active = app->main;
   app->rows   = APP_ROWS;
   app->cols   = APP_COLS;
   app->dirty  = T;

   return app;
}

xBool AppNextWindow( App *app )
{
   if( !app || !app->windowCount )
      return F;

   if( app->active == app->main )
      app->cycle = 0;
   else if( ++app->cycle >= app->windowCount )
      return AppSetActive( app, app->main );

   return AppSetActive( app, app->windows[ 0 ] );
}

AppKeyBlock AppOnKey( App *app, AppKeyBlock block )
{
   AppKeyBlock old;

   if( !app )
      return NULL;

   old        = app->onKey;
   app->onKey = block;

   return old;
}

void AppRefresh( App *app )
{
   appDirty( app );
}

int AppRun( App *app )
{
   AppScreen screen;

   if( !app || app->running )
      return 0;

   app->parent = appCurrent;
   appCurrent  = app;
   if( !app->parent )
   {
      appQuit = F;
      appScreenBegin( app, &screen );
   }

   app->running = T;
   app->result  = 0;
   app->dirty   = T;
   while( app->running )
   {
      if( appQuit )
      {
         appQuit = F;
         appQuitKey( app );
         continue;
      }

      appSweep( app );
      appLayout( app );
      appFocusSync( app );
      if( app->dirty )
         appDrawAll( app );

      appCursor( app );
      appKey( app, appInkey() );
   }

   app->running = F;
   appBlur( app );
   appSweep( app );
   appCurrent = app->parent;
   if( app->parent )
      app->parent->dirty = T;
   else
      appScreenEnd( &screen );

   app->parent = NULL;

   return app->result;
}

xBool AppSetActive( App *app, Window *window )
{
   int position = 0;

   if( !app || !window || window->app != app )
      return F;

   if( !window->main )
   {
      while( position < app->windowCount && app->windows[ position ] != window )
         ++position;

      if( position == app->windowCount )
         return F;

      memmove( &app->windows[ position ], &app->windows[ position + 1 ],
               ( size_t )( app->windowCount - position - 1 ) * sizeof( Window * ) );
      app->windows[ app->windowCount - 1 ] = window;
   }

   app->active = window;
   app->dirty  = T;

   return T;
}

xBool AppSetCargo( App *app, void *cargo )
{
   if( !app )
      return F;

   app->cargo = cargo;

   return T;
}

xBool AppSetMode( App *app, int rows, int cols )
{
   if( !app || rows < 1 || cols < 1 )
      return F;

   app->rows = rows;
   app->cols = cols;

   return T;
}

Window *AppWindow( const App *app )
{
   return IIF( app, app->main, NULL );
}

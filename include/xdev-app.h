#ifndef XDEV_APP_H
#define XDEV_APP_H

#include "xdev-wtui.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct App     App;
   typedef struct Window  Window;
   typedef struct Menu    Menu;
   typedef struct Control Control;

   typedef void ( *AppAction )( App *app, Control *ctrl );

   typedef xBool ( *AppKeyBlock )( App *app, int key );

   typedef void ( *ControlDisplayBlock )( Control *ctrl );
   typedef int ( *ControlEventBlock )( Control *ctrl, int key );

   typedef int ( *BrowseCountBlock )( Control *browse );
   typedef const char *( *BrowseCellBlock )( Control *browse, int row, int col );

   typedef xBool ( *BrowseDimBlock )( Control *browse, int row );

#define CE_IGNORED 0
#define CE_HANDLED 1
#define CE_NEXT    2
#define CE_PREV    3
#define CE_ENTER   4
#define CE_WRITE   5
#define CE_CANCEL  6

#define AK_SH_INS 2001
#define AK_SH_DEL 2002

   typedef struct
   {
      AppAction           action;
      AppAction           change;
      xBool               close;
      int                 result;
      const char         *color;
      xBool               disabled;
      xBool               frame;
      void               *cargo;
      ControlDisplayBlock display;
      ControlEventBlock   event;
      int                 height;
      int                 width;
   } ControlOpts;

   Control    *AppAdd( App *app, Control *ctrl );
   void        AppClose( App *app, int result );
   int         AppExec( App *app );
   void        AppFree( App *app );
   Window     *AppGetActive( const App *app );
   void       *AppGetCargo( const App *app );
   Window     *AppGetWindow( const App *app, int position );
   int         AppGetWindowCount( const App *app );
   const char *AppKeyName( int key );
   App        *AppNew( void );
   xBool       AppNextWindow( App *app );
   AppKeyBlock AppOnKey( App *app, AppKeyBlock block );
   void        AppRefresh( App *app );
   int         AppRun( App *app );
   xBool       AppSetActive( App *app, Window *window );
   xBool       AppSetCargo( App *app, void *cargo );
   xBool       AppSetMode( App *app, int rows, int cols );
   Window     *AppWindow( const App *app );

   Control    *WindowAdd( Window *window, Control *ctrl );
   Menu       *WindowAddMenu( Window *window, Menu *menu );
   void        WindowClose( Window *window );
   App        *WindowGetApp( const Window *window );
   void       *WindowGetCargo( const Window *window );
   Control    *WindowGetControl( const Window *window, int position );
   int         WindowGetCount( const Window *window );
   Control    *WindowGetFocus( const Window *window );
   xBool       WindowGetFrame( const Window *window, int *top, int *left, int *bottom, int *right );
   const char *WindowGetTitle( const Window *window );
   Window     *WindowNew( App *app, int top, int left, int bottom, int right, const char *title );
   xBool       WindowSetBorder( Window *window, xBool border );
   xBool       WindowSetCargo( Window *window, void *cargo );
   xBool       WindowSetFocus( Window *window, Control *ctrl );
   xBool       WindowSetFrame( Window *window, int top, int left, int bottom, int right );
   xBool       WindowSetScroll( Window *window, xBool vertical, xBool horizontal );
   xBool       WindowSetStatus( Window *window, const char *text );
   xBool       WindowSetTitle( Window *window, const char *title );

   Control *MenuAdd( Menu *menu, const char *label, int key, const ControlOpts *opts );
   void     MenuAddLine( Menu *menu );
   void     MenuFree( Menu *menu );
   Menu    *MenuNew( const char *label, int key, const ControlOpts *opts );

   void        ControlFree( Control *ctrl );
   AppAction   ControlGetAction( const Control *ctrl );
   App        *ControlGetApp( const Control *ctrl );
   void       *ControlGetCargo( const Control *ctrl );
   int         ControlGetCol( const Control *ctrl );
   const char *ControlGetColor( const Control *ctrl );
   xBool       ControlGetEnabled( const Control *ctrl );
   xBool       ControlGetHasFocus( const Control *ctrl );
   int         ControlGetHeight( const Control *ctrl );
   int         ControlGetKey( const Control *ctrl );
   const char *ControlGetLabel( const Control *ctrl );
   int         ControlGetLeft( const Control *ctrl );
   int         ControlGetRow( const Control *ctrl );
   int         ControlGetTop( const Control *ctrl );
   int         ControlGetWidth( const Control *ctrl );
   Window     *ControlGetWindow( const Control *ctrl );
   Control    *ControlNew( int row, int col, const char *label, int key, const ControlOpts *opts );
   void        ControlRefresh( Control *ctrl );
   xBool       ControlSetAction( Control *ctrl, AppAction action );
   xBool       ControlSetCargo( Control *ctrl, void *cargo );
   xBool       ControlSetColor( Control *ctrl, const char *color );
   xBool       ControlSetEnabled( Control *ctrl, xBool enabled );
   xBool       ControlSetKey( Control *ctrl, int key );
   xBool       ControlSetLabel( Control *ctrl, const char *label );

   Control    *FieldNew( int row, int col, char *buffer, int size, const char *picture, const ControlOpts *opts );
   struct Get *FieldGetGet( const Control *field );

   Control *ButtonNew( int row, int col, const char *label, int key, const ControlOpts *opts );

   Control *LabelNew( int row, int col, const char *text, const ControlOpts *opts );

   Control *CheckNew( int row, int col, const char *label, int key, xBool *value, const ControlOpts *opts );

   Control *RadioNew( int row, int col, const char *label, int key, int *value, int choice, const ControlOpts *opts );

   Control *SpinNew( int row, int col, int *value, int low, int high, const ControlOpts *opts );

   Control    *MemoNew( int row, int col, int height, int width, const char *text, const ControlOpts *opts );
   xBool       MemoGetChanged( const Control *memo );
   int         MemoGetCol( const Control *memo );
   int         MemoGetLine( const Control *memo );
   const char *MemoGetText( Control *memo );
   xBool       MemoInsert( Control *memo, const char *text );
   xBool       MemoSetChanged( Control *memo, xBool changed );
   xBool       MemoSetText( Control *memo, const char *text );

   Control *BrowseNew( int row, int col, int height, int width, BrowseCountBlock count, BrowseCellBlock cell, const ControlOpts *opts );
   xBool    BrowseAddColumn( Control *browse, const char *heading, int width );
   int      BrowseGetCol( const Control *browse );
   int      BrowseGetRow( const Control *browse );
   struct TBrowse *BrowseGetTBrowse( const Control *browse );
   xBool           BrowseSetDimBlock( Control *browse, BrowseDimBlock block );
   xBool           BrowseSetRow( Control *browse, int row );

#define ACTION( fn ) ( &( ControlOpts ){ .action = ( fn ) } )
#define CLOSE( n )   ( &( ControlOpts ){ .close = T, .result = ( n ) } )
#define OPTS( ... )  ( &( ControlOpts ){ __VA_ARGS__ } )

#define APP( name )                         \
   App *name( void )                        \
   {                                        \
      App     *app_    = AppNew();          \
      Window  *window_ = AppWindow( app_ ); \
      Menu    *menu_   = NULL;              \
      Control *last_   = NULL;

#define END_APP       \
   UNUSED( window_ ); \
   UNUSED( menu_ );   \
   UNUSED( last_ );   \
   return app_;       \
   }

#define WINDOW( top, left, bottom, right, title )                            \
   {                                                                         \
      Window  *window_ = WindowNew( app_, top, left, bottom, right, title ); \
      Menu    *menu_   = NULL;                                               \
      Control *last_   = NULL;

#define END_WINDOW    \
   UNUSED( window_ ); \
   UNUSED( menu_ );   \
   UNUSED( last_ );   \
   }

#define TITLE( text )                      WindowSetTitle( window_, text );
#define FRAME( top, left, bottom, right )  WindowSetFrame( window_, top, left, bottom, right );
#define BORDER( on )                       WindowSetBorder( window_, on );
#define SCROLLBARS( vertical, horizontal ) WindowSetScroll( window_, vertical, horizontal );
#define STATUS( text )                     WindowSetStatus( window_, text );
#define ON_KEY( fn )                       AppOnKey( app_, fn );

#define MENU( label, key )              menu_ = WindowAddMenu( window_, MenuNew( label, key, NULL ) );
#define MENU_ACTION( label, key, opts ) menu_ = WindowAddMenu( window_, MenuNew( label, key, opts ) );
#define MENU_ITEM( label, key, opts )   last_ = MenuAdd( menu_, label, key, opts );
#define MENU_LINE                       MenuAddLine( menu_ );
#define END_MENU                        menu_ = NULL;

#define APP_PAIR_( first, second, ... ) first, second

#define FIELD( row, col, buffer, size, ... ) \
   last_ = WindowAdd( window_, FieldNew( row, col, buffer, size, APP_PAIR_( __VA_ARGS__, NULL, NULL ) ) );
#define BUTTON( row, col, label, key, opts )          last_ = WindowAdd( window_, ButtonNew( row, col, label, key, opts ) );
#define SAY( row, col, text )                         last_ = WindowAdd( window_, LabelNew( row, col, text, NULL ) );
#define CHECK( row, col, label, key, variable, opts ) last_ = WindowAdd( window_, CheckNew( row, col, label, key, &( variable ), opts ) );
#define RADIO( row, col, label, key, variable, choice, opts ) \
   last_ = WindowAdd( window_, RadioNew( row, col, label, key, &( variable ), choice, opts ) );
#define SPIN( row, col, variable, low, high, opts ) last_ = WindowAdd( window_, SpinNew( row, col, &( variable ), low, high, opts ) );
#define MEMO( row, col, height, width, text, opts ) last_ = WindowAdd( window_, MemoNew( row, col, height, width, text, opts ) );
#define BROWSE( row, col, height, width, count, cell, opts ) \
   last_ = WindowAdd( window_, BrowseNew( row, col, height, width, count, cell, opts ) );
#define COLUMN( heading, width ) BrowseAddColumn( last_, heading, width );

#define NAME( variable )        variable = last_;
#define NAME_WINDOW( variable ) variable = window_;

#ifdef __cplusplus
}
#endif

#endif

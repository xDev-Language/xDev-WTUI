#ifndef XDEV_APP_INTERNAL_H
#define XDEV_APP_INTERNAL_H

#include "xdev-app.h"
#include "xdev-box.h"
#include "xdev-classes.h"
#include "xdev-inkey.h"
#include "xdev-set.h"
#include "xdev-setcursor.h"

#define APP_CLR_CLIENT     "W+/B"
#define APP_CLR_FRAME      "W+/B"
#define APP_CLR_TITLE      "N/W*"
#define APP_CLR_TITLE_OFF  "N/W"
#define APP_CLR_GADGET     "N/W*"
#define APP_CLR_GADGET_OFF "N+/W"
#define APP_CLR_MENU       "W+/BG"
#define APP_CLR_MENU_HOT   "B/BG"
#define APP_CLR_MENU_SEL   "N/W"
#define APP_CLR_MENU_OFF   "W/BG"
#define APP_CLR_STATUS     "N/BG"
#define APP_CLR_SCROLL     "N/W*"
#define APP_CLR_TRACK      "W/N"
#define APP_CLR_THUMB      "N/W"
#define APP_CLR_LABEL      "W+/B"
#define APP_CLR_FIELD      "N/W,N/W*"
#define APP_CLR_BUTTON     "N/W"
#define APP_CLR_BUTTON_ON  "N/BG*"
#define APP_CLR_BUTTON_OFF "N+/W"
#define APP_CLR_OFF        "W/B"
#define APP_CLR_MEMO       "W+/B"
#define APP_CLR_BROWSE     "W+/B,N/W,W/B,N+/W"

#define APP_SAVED_CELL 12

enum
{
   CK_CUSTOM,
   CK_LABEL,
   CK_BUTTON,
   CK_FIELD,
   CK_CHECK,
   CK_RADIO,
   CK_SPIN,
   CK_MEMO,
   CK_BROWSE,
   CK_MENU,
   CK_ITEM,
   CK_LINE
};

enum
{
   SI_VPOS,
   SI_VPAGE,
   SI_VTOTAL,
   SI_HPOS,
   SI_HPAGE,
   SI_HTOTAL,
   SI_COUNT
};

enum
{
   GD_SYSTEM,
   GD_MINIMIZE,
   GD_MAXIMIZE,
   GD_RESTORE,
   GD_UP,
   GD_DOWN,
   GD_LEFT,
   GD_RIGHT,
   GD_SIZE,
   GD_CHECK_OFF,
   GD_CHECK_ON,
   GD_RADIO_OFF,
   GD_RADIO_ON,
   GD_SPIN_DOWN,
   GD_SPIN_UP,
   GD_EDGE_LEFT,
   GD_EDGE_RIGHT,
   GD_EDGE_TOP,
   GD_EDGE_BOTTOM,
   GD_CORNER_TOP_LEFT,
   GD_CORNER_TOP_RIGHT,
   GD_CORNER_BOTTOM_LEFT,
   GD_CORNER_BOTTOM_RIGHT,
   GD_COUNT
};

struct Control
{
   int                 kind;
   int                 row;
   int                 col;
   int                 height;
   int                 width;
   int                 top;
   int                 left;
   int                 bottom;
   int                 right;
   xBool               placed;
   xBool               visible;
   char               *label;
   int                 key;
   xBool               enabled;
   xBool               canFocus;
   xBool               hasFocus;
   char               *color;
   ControlDisplayBlock display;
   ControlEventBlock   event;
   void ( *focus )( Control *ctrl, xBool on );
   void ( *cursor )( Control *ctrl );
   void ( *commit )( Control *ctrl );
   void ( *cancel )( Control *ctrl );
   void ( *reload )( Control *ctrl );
   void ( *place )( Control *ctrl );
   void ( *press )( Control *ctrl );
   void ( *click )( Control *ctrl, int row, int col, xBool twice );
   xBool ( *scroll )( Control *ctrl, int info[ SI_COUNT ] );
   void ( *seek )( Control *ctrl, xBool vertical, int pos );
   void ( *release )( Control *ctrl );
   AppAction action;
   AppAction change;
   xBool     closes;
   int       result;
   void     *cargo;
   Window   *window;
   Menu     *menu;
   void     *data;
   char     *buffer;
};

struct Menu
{
   Control  *head;
   Control **items;
   int       count;
   Window   *window;
   int       col;
};

struct Window
{
   App      *app;
   xBool     main;
   xBool     full;
   int       top;
   int       left;
   int       bottom;
   int       right;
   xBool     maximized;
   int       normal[ 4 ];
   xBool     minimized;
   int       height;
   char     *title;
   xBool     border;
   xBool     vScroll;
   xBool     hScroll;
   char     *status;
   Menu    **menus;
   int       menuCount;
   Control **controls;
   int       count;
   int       focus;
   void     *cargo;
};

struct App
{
   Window     *main;
   Window    **windows;
   int         windowCount;
   Window    **trash;
   int         trashCount;
   Window     *active;
   int         cycle;
   Control    *focused;
   App        *parent;
   xBool       running;
   int         result;
   xBool       dirty;
   int         rows;
   int         cols;
   AppKeyBlock onKey;
   void       *cargo;
};

void       *appGrab( size_t size );
char       *appDup( const char *text );
void        appSet( char **target, const char *text );
void       *appAppend( void *list, int *count, void *element );
int         appBytes( const char *text );
int         appLength( const char *text );
const char *appAt( const char *text, int position );

void appClip( int top, int left, int bottom, int right );
void appClipOff( void );
void appOut( int row, int col, const char *text, int width, const char *color );
void appFill( int top, int left, int bottom, int right, const char *color );

int   appWindowRing( const Window *window );
void  appWindowClient( const Window *window, int *top, int *left, int *bottom, int *right );
void  appWindowFree( Window *window );
void  appDrawAll( App *app );
void  appDirty( App *app );
xBool appCovered( const Control *ctrl );
char *appKeep( const Control *ctrl );
void  appKeepEnd( char *screen );
void  appAction( App *app, Control *ctrl );
int   appInkey( void );
xBool appGadgetHeld( App *app, int row, int col, int gadget, const char *color, xBool first );
void  appQuitKey( App *app );

Control    *appControlNew( int kind, int row, int col, const char *label, int key, const ControlOpts *opts );
const char *appControlColor( const Control *ctrl, const char *color );
void        appChange( Control *ctrl );

xBool       appGadgetPictures( void );
const char *appGadget( int gadget );
int         appGadgetWidth( int gadget );

int      appMenuRow( const Window *window );
void     appMenuBarDraw( const Window *window, int selected );
int      appMenuHit( const Window *window, int row, int col );
int      appMenuKey( const Window *window, int key );
Control *appMenuItemKey( const Window *window, int key );
Control *appMenuRun( App *app, Window *window, int position );
Control *appMenuPopup( App *app, Menu *menu, int row, int col, int *last );

#endif

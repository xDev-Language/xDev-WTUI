#include "xdev-app-internal.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
   int top;
   int left;
   int bottom;
   int right;
   int labelWidth;
   int first;
} MenuBox;

static const int menuAltKeys[ 26 ] = { K_ALT_A, K_ALT_B, K_ALT_C, K_ALT_D, K_ALT_E, K_ALT_F, K_ALT_G, K_ALT_H, K_ALT_I,
                                       K_ALT_J, K_ALT_K, K_ALT_L, K_ALT_M, K_ALT_N, K_ALT_O, K_ALT_P, K_ALT_Q, K_ALT_R,
                                       K_ALT_S, K_ALT_T, K_ALT_U, K_ALT_V, K_ALT_W, K_ALT_X, K_ALT_Y, K_ALT_Z };

static int menuAltLetter( int key )
{
   for( int i = 0; i < 26; ++i )
   {
      if( menuAltKeys[ i ] == key )
         return 'a' + i;
   }

   return 0;
}

static int menuFunctionKey( int key, const char **with )
{
   static const struct
   {
      int         first;
      int         eleven;
      const char *with;
   } groups[] = {
      { 0,   -40, ""       },
      { -10, -42, "Shift+" },
      { -20, -44, "Ctrl+"  },
      { -30, -46, "Alt+"   }
   };

   *with = "";
   if( key == K_F1 )
      return 1;

   for( size_t i = 0; i < sizeof( groups ) / sizeof( groups[ 0 ] ); ++i )
   {
      *with = groups[ i ].with;
      if( key <= groups[ i ].first && key > groups[ i ].first - 10 && !( i == 0 && key == 0 ) )
         return groups[ i ].first - key + 1;

      if( key == groups[ i ].eleven || key == groups[ i ].eleven - 1 )
         return groups[ i ].eleven - key + 11;
   }

   return 0;
}

const char *AppKeyName( int key )
{
   static char name[ 32 ];

   static const struct
   {
      int         key;
      const char *name;
   } named[] = {
      { K_ENTER,      "Enter"          },
      { K_ESC,        "Esc"            },
      { K_TAB,        "Tab"            },
      { K_SH_TAB,     "Shift+Tab"      },
      { K_SPACE,      "Space"          },
      { K_INS,        "Ins"            },
      { K_DEL,        "Del"            },
      { K_BS,         "Backspace"      },
      { K_HOME,       "Home"           },
      { K_END,        "End"            },
      { K_PGUP,       "PgUp"           },
      { K_PGDN,       "PgDn"           },
      { K_UP,         "Up"             },
      { K_DOWN,       "Down"           },
      { K_LEFT,       "Left"           },
      { K_RIGHT,      "Right"          },
      { K_CTRL_ENTER, "Ctrl+Enter"     },
      { K_ALT_ENTER,  "Alt+Enter"      },
      { K_CTRL_INS,   "Ctrl+Ins"       },
      { K_CTRL_DEL,   "Ctrl+Del"       },
      { K_CTRL_BS,    "Ctrl+Backspace" },
      { K_ALT_BS,     "Alt+Backspace"  },
      { K_ALT_INS,    "Alt+Ins"        },
      { K_ALT_DEL,    "Alt+Del"        },
      { K_CTRL_TAB,   "Ctrl+Tab"       },
      { K_CTRL_HOME,  "Ctrl+Home"      },
      { K_CTRL_END,   "Ctrl+End"       },
      { K_CTRL_PGUP,  "Ctrl+PgUp"      },
      { K_CTRL_PGDN,  "Ctrl+PgDn"      },
      { K_CTRL_LEFT,  "Ctrl+Left"      },
      { K_CTRL_RIGHT, "Ctrl+Right"     },
      { K_CTRL_UP,    "Ctrl+Up"        },
      { K_CTRL_DOWN,  "Ctrl+Down"      },
      { AK_SH_INS,    "Shift+Ins"      },
      { AK_SH_DEL,    "Shift+Del"      }
   };

   const char *with;
   const char *text;
   int         number;

   name[ 0 ] = '\0';
   if( !key )
      return name;

   for( size_t i = 0; i < sizeof( named ) / sizeof( named[ 0 ] ); ++i )
   {
      if( named[ i ].key == key )
         return named[ i ].name;
   }

   if( ( number = menuFunctionKey( key, &with ) ) != 0 )
      snprintf( name, sizeof( name ), "%sF%d", with, number );
   else if( ( number = menuAltLetter( key ) ) != 0 )
      snprintf( name, sizeof( name ), "Alt+%c", toupper( number ) );
   else if( key >= K_ALT_1 && key <= K_ALT_0 )
      snprintf( name, sizeof( name ), "Alt+%d", ( key - K_ALT_1 + 1 ) % 10 );
   else if( key >= 1 && key <= 26 )
      snprintf( name, sizeof( name ), "Ctrl+%c", 'A' + key - 1 );
   else if( *( text = GtKeyChar( key ) ) )
      snprintf( name, sizeof( name ), "%s", IIF( key < 127, Upper( text ), text ) );

   return name;
}

static int menuFind( const char *label, int letter )
{
   int position = 0;

   for( ; *label; label += appBytes( label ), ++position )
   {
      if( letter && tolower( ( unsigned char )*label ) == letter )
         return position;
   }

   return -1;
}

static int menuItemHot( const Menu *menu, int position )
{
   xBool used[ 256 ] = { F };
   int   hot         = -1;

   for( int i = 0; i <= position; ++i )
   {
      const char *label = menu->items[ i ]->label;
      int         at    = 0;

      hot = -1;
      if( menu->items[ i ]->kind != CK_ITEM )
         continue;

      for( ; *label && hot < 0; label += appBytes( label ), ++at )
      {
         int letter = tolower( ( unsigned char )*label );

         if( letter < 128 && isalnum( letter ) && !used[ letter ] )
         {
            used[ letter ] = T;
            hot            = at;
         }
      }
   }

   return hot;
}

static int menuLetter( const char *label, int hot )
{
   return IIF( hot < 0, 0, tolower( ( unsigned char )*appAt( label, hot ) ) );
}

int appMenuRow( const Window *window )
{
   return window->top + IIF( window->title || window->border, 1, 0 );
}

static int appMenuBarEnd( const Window *window )
{
   return window->right - appWindowRing( window ) - IIF( window->vScroll, appGadgetWidth( GD_UP ), 0 );
}

void appMenuBarDraw( const Window *window, int selected )
{
   int row  = appMenuRow( window );
   int ring = appWindowRing( window );
   int col  = window->left + ring + 1;
   int end  = appMenuBarEnd( window );

   appOut( row, window->left + ring, "", end - window->left - ring + 1, APP_CLR_MENU );
   for( int i = 0; i < window->menuCount; ++i )
   {
      Menu       *menu   = window->menus[ i ];
      const char *label  = menu->head->label;
      int         length = appLength( label );
      int         hot    = menuFind( label, menuAltLetter( menu->head->key ) );
      const char *color  = IIF( i == selected, APP_CLR_MENU_SEL, IIF( menu->head->enabled, APP_CLR_MENU, APP_CLR_MENU_OFF ) );
      int         room   = end - col;

      menu->col = col;
      if( room >= 0 )
         appOut( row, col, "", IIF( length + 2 <= room, length + 2, room + 1 ), color );

      if( room > 0 )
         appOut( row, col + 1, label, IIF( length < room, length, room ), color );

      if( i != selected && menu->head->enabled && hot >= 0 && hot < room )
         appOut( row, col + 1 + hot, appAt( label, hot ), 1, APP_CLR_MENU_HOT );

      col += length + 2;
   }
}

int appMenuHit( const Window *window, int row, int col )
{
   if( row != appMenuRow( window ) || col > appMenuBarEnd( window ) )
      return -1;

   for( int i = 0; i < window->menuCount; ++i )
   {
      Menu *menu = window->menus[ i ];

      if( menu->head->enabled && col >= menu->col && col <= menu->col + appLength( menu->head->label ) + 1 )
         return i;
   }

   return -1;
}

int appMenuKey( const Window *window, int key )
{
   for( int i = 0; key && i < window->menuCount; ++i )
   {
      if( window->menus[ i ]->head->key == key && window->menus[ i ]->head->enabled )
         return i;
   }

   return -1;
}

Control *appMenuItemKey( const Window *window, int key )
{
   for( int i = 0; key && i < window->menuCount; ++i )
   {
      Menu *menu = window->menus[ i ];

      for( int j = 0; menu->head->enabled && j < menu->count; ++j )
      {
         if( menu->items[ j ]->key == key && menu->items[ j ]->enabled && menu->items[ j ]->kind == CK_ITEM )
            return menu->items[ j ];
      }
   }

   return NULL;
}

static xBool menuCanChoose( const Menu *menu, int position )
{
   return position >= 0 && position < menu->count && menu->items[ position ]->kind == CK_ITEM && menu->items[ position ]->enabled;
}

static int menuStep( const Menu *menu, int from, int step )
{
   int position = from;

   for( int i = 0; i < menu->count; ++i )
   {
      position += step;
      position = IIF( position < 0, menu->count - 1, IIF( position >= menu->count, 0, position ) );
      if( menuCanChoose( menu, position ) )
         return position;
   }

   return -1;
}

static int menuNext( const Window *window, int from, int step )
{
   int position = from;

   for( int i = 0; i < window->menuCount; ++i )
   {
      position += step;
      position = IIF( position < 0, window->menuCount - 1, IIF( position >= window->menuCount, 0, position ) );
      if( window->menus[ position ]->head->enabled )
         return position;
   }

   return from;
}

static void menuPlace( const Menu *menu, int row, MenuBox *box )
{
   int keyWidth = 0;
   int inner;

   box->labelWidth = 0;
   for( int i = 0; i < menu->count; ++i )
   {
      int length    = appLength( menu->items[ i ]->label );
      int keyLength = appLength( AppKeyName( menu->items[ i ]->key ) );

      box->labelWidth = IIF( length > box->labelWidth, length, box->labelWidth );
      keyWidth        = IIF( keyLength > keyWidth, keyLength, keyWidth );
   }

   inner       = box->labelWidth + IIF( keyWidth, keyWidth + 2, 0 ) + 2;
   box->top    = row + 1;
   box->left   = IIF( menu->col + inner + 1 > MaxCol(), MaxCol() - inner - 1, menu->col );
   box->left   = IIF( box->left < 0, 0, box->left );
   box->bottom = box->top + menu->count + 1;
   box->right  = box->left + inner + 1;
}

static void menuCut( const Menu *menu, int current, MenuBox *box )
{
   int rows;

   box->bottom = IIF( box->bottom > MaxRow(), MaxRow(), box->bottom );
   box->bottom = IIF( box->bottom < box->top + 2, box->top + 2, box->bottom );
   rows        = box->bottom - box->top - 1;
   if( current >= box->first + rows )
      box->first = current - rows + 1;

   if( current >= 0 && current < box->first )
      box->first = current;

   box->first = IIF( box->first > menu->count - rows, menu->count - rows, box->first );
   box->first = IIF( box->first < 0, 0, box->first );
}

static int menuItemAt( const Menu *menu, const MenuBox *box, int row, int col )
{
   int   item   = box->first + row - box->top - 1;
   xBool inside = row > box->top && row < box->bottom && col > box->left && col < box->right;

   return IIF( inside && menuCanChoose( menu, item ), item, -1 );
}

static void menuDraw( const Menu *menu, const MenuBox *box, int current )
{
   int inner = box->right - box->left - 1;
   int end   = box->first + box->bottom - box->top - 1;

   DispBox( box->top, box->left, box->bottom, box->right, B_SINGLE, APP_CLR_MENU );
   if( box->first > 0 )
      appOut( box->top, box->right - 1, "▲", 1, APP_CLR_MENU );

   if( end < menu->count )
      appOut( box->bottom, box->right - 1, "▼", 1, APP_CLR_MENU );

   for( int i = box->first; i < end && i < menu->count; ++i )
   {
      const Control *item    = menu->items[ i ];
      const char    *color   = IIF( i == current, APP_CLR_MENU_SEL, IIF( item->enabled, APP_CLR_MENU, APP_CLR_MENU_OFF ) );
      const char    *keyName = AppKeyName( item->key );
      int            row     = box->top + 1 + i - box->first;
      int            hot     = menuItemHot( menu, i );

      if( item->kind == CK_LINE )
      {
         appOut( row, box->left, "├", 1, APP_CLR_MENU );
         appOut( row, box->left + 1, Replicate( "─", inner ), inner, APP_CLR_MENU );
         appOut( row, box->right, "┤", 1, APP_CLR_MENU );
         continue;
      }

      appOut( row, box->left + 1, "", inner, color );
      appOut( row, box->left + 2, item->label, box->labelWidth, color );
      appOut( row, box->right - 1 - appLength( keyName ), keyName, -1, color );
      if( i != current && item->enabled && hot >= 0 )
         appOut( row, box->left + 2 + hot, appAt( item->label, hot ), 1, APP_CLR_MENU_HOT );
   }
}

static Control *menuLoop( App *app, Window *window, int position, Menu *menu, int row, int *last )
{
   Control *chosen  = NULL;
   MenuBox  box     = { 0 };
   xBool    open    = menu->count > 0;
   xBool    draw    = T;
   int      current = menuStep( menu, -1, 1 );
   int      key     = 0;

   while( open )
   {
      int before = position;
      int was    = current;
      int item;
      int hit;

      if( draw )
      {
         DispBegin();
         appDrawAll( app );
         if( window )
            appMenuBarDraw( window, position );

         if( menu->count )
         {
            menuPlace( menu, IIF( window, appMenuRow( window ), row ), &box );
            if( !window && box.bottom > MaxRow() && row > menu->count + 1 )
            {
               box.bottom = row - 1;
               box.top    = box.bottom - menu->count - 1;
            }

            menuCut( menu, current, &box );
            menuDraw( menu, &box, current );
         }

         DispEnd();
         SetCursor( SC_NONE );
      }

      key  = appInkey();
      item = menuItemAt( menu, &box, MRow(), MCol() );
      switch( key )
      {
      case K_ESC:
         open = F;
         break;

      case K_CLOSE:
         appQuitKey( app );
         open = F;
         break;

      case K_LEFT:
      case K_RIGHT:
         if( window )
            position = menuNext( window, position, IIF( key == K_LEFT, -1, 1 ) );

         break;

      case K_UP:
      case K_MWFORWARD:
         current = menuStep( menu, current, -1 );
         break;

      case K_DOWN:
      case K_MWBACKWARD:
         current = menuStep( menu, current, 1 );
         break;

      case K_HOME:
         current = menuStep( menu, -1, 1 );
         break;

      case K_END:
         current = menuStep( menu, menu->count, -1 );
         break;

      case K_ENTER:
         chosen = IIF( menu->count, IIF( menuCanChoose( menu, current ), menu->items[ current ], NULL ), menu->head );
         open   = F;
         break;

      case K_LBUTTONDOWN:
      case K_LDBLCLK:
         hit = IIF( window, appMenuHit( window, MRow(), MCol() ), -1 );
         if( hit >= 0 )
         {
            position = hit;
            if( !window->menus[ hit ]->count )
            {
               chosen = window->menus[ hit ]->head;
               open   = F;
            }
         }
         else if( item >= 0 )
         {
            chosen = menu->items[ item ];
            open   = F;
         }
         else if( !menu->count || MRow() < box.top || MRow() > box.bottom || MCol() < box.left || MCol() > box.right )
            open = F;

         break;

      case K_MOUSEMOVE:
         if( item >= 0 )
            current = item;

         break;

      default:
         hit = IIF( window, appMenuKey( window, key ), -1 );
         if( hit >= 0 )
         {
            position = hit;
            break;
         }

         chosen = IIF( window, appMenuItemKey( window, key ), NULL );
         for( int i = 0; !chosen && key >= 32 && key < 127 && i < menu->count; ++i )
         {
            if( menuCanChoose( menu, i ) && menuLetter( menu->items[ i ]->label, menuItemHot( menu, i ) ) == tolower( key ) )
               chosen = menu->items[ i ];
         }

         open = !chosen;
         break;
      }

      if( position != before )
      {
         menu      = window->menus[ position ];
         current   = menuStep( menu, -1, 1 );
         box.first = 0;
      }

      draw = position != before || current != was || key == K_RESIZE;
   }

   if( last )
      *last = key;

   return chosen;
}

Control *appMenuRun( App *app, Window *window, int position )
{
   if( position < 0 || position >= window->menuCount || !window->menus[ position ]->head->enabled )
      return NULL;

   if( !window->menus[ position ]->count )
      return window->menus[ position ]->head;

   if( window->minimized )
      return NULL;

   return menuLoop( app, window, position, window->menus[ position ], 0, NULL );
}

Control *appMenuPopup( App *app, Menu *menu, int row, int col, int *last )
{
   menu->col = col;

   return menuLoop( app, NULL, 0, menu, row, last );
}

Control *MenuAdd( Menu *menu, const char *label, int key, const ControlOpts *opts )
{
   Control *item;

   if( !menu )
      return NULL;

   item        = appControlNew( CK_ITEM, 0, 0, label, key, opts );
   item->menu  = menu;
   menu->items = appAppend( menu->items, &menu->count, item );
   appDirty( ControlGetApp( item ) );

   return item;
}

void MenuAddLine( Menu *menu )
{
   Control *item;

   if( !menu )
      return;

   item          = appControlNew( CK_LINE, 0, 0, "", 0, NULL );
   item->menu    = menu;
   item->enabled = F;
   menu->items   = appAppend( menu->items, &menu->count, item );
}

void MenuFree( Menu *menu )
{
   if( !menu || menu->window )
      return;

   for( int i = 0; i < menu->count; ++i )
   {
      menu->items[ i ]->menu = NULL;
      ControlFree( menu->items[ i ] );
   }

   menu->head->menu = NULL;
   ControlFree( menu->head );
   free( menu->items );
   free( menu );
}

Menu *MenuNew( const char *label, int key, const ControlOpts *opts )
{
   Menu *menu = appGrab( sizeof( Menu ) );

   menu->head       = appControlNew( CK_MENU, 0, 0, label, key, opts );
   menu->head->menu = menu;

   return menu;
}

/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-menusys.c
 *
 */

/* The menu system of xBase: MenuModal() and IsShortCut() */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-setcursor.h"

/* The most menus open at a time: the top bar and its submenus */
#define MENUSYS_LEVELS 16

/* The state of one MenuModal(): a local variable, so a block may call MenuModal() again */
typedef struct
{
   TopBarMenu *topBar;                         /* level 1 */
   PopUpMenu  *popUps[ MENUSYS_LEVELS + 1 ];   /* the open submenus at levels 2 to level */
   int         level;                          /* the level of the active menu */
   xBool       msgFlag;                        /* T: msgRow, msgLeft and msgRight given */
   xBool       msgShown;                       /* T: a message is on the message line */
   int         msgRow;
   int         msgLeft;
   int         msgRight;
   char        msgColor[ CLRSTR_LEN ];
   char       *msgScreen;                      /* the screen under the message line */
   int         oldRow;                         /* the cursor before MenuModal() */
   int         oldCol;
   int         oldCursor;
} MenuSys;

/* ---------------------------------------------------------------------------------------------
   MenuSys: shortcut keys
   --------------------------------------------------------------------------------------------- */

// Call the block of item and give its id in id (may be NULL)
static void menusysRun( MenuItem *item, int *id )
{
   if( item->block )
      item->block( item );

   if( id )
      *id = item->id;
}

// The shortcut key in popUp and, when no item of popUp has it, in the submenus of its enabled
// items; an enabled item with the key that opens no submenu is selected, its block called and
// its id given in id; T when that happened
static xBool menusysIsQuick( PopUpMenu *popUp, int key, int *id )
{
   int       shortcut = PopUpGetShortct( popUp, key );
   MenuItem *item;

   if( shortcut == 0 )
   {
      for( int position = 1; position <= popUp->itemCount; ++position )
      {
         item = popUp->items[ position - 1 ];
         if( item->enabled && item->popUp && menusysIsQuick( item->popUp, key, id ) )
            return T;
      }

      return F;
   }

   item = popUp->items[ shortcut - 1 ];
   if( item->popUp || !item->enabled )
      return F;

   PopUpSelect( popUp, shortcut );
   menusysRun( item, id );

   return T;
}

// The shortcut key in the menu: an enabled item of topBar with the key that opens no submenu, or
// else an item with the key in the submenus of the enabled items, searched from the current item
// of topBar around; the item is selected, its block called and its id given in id (may be NULL);
// T when that happened
xBool IsShortCut( TopBarMenu *topBar, int key, int *id )
{
   int       shortcut;
   int       position;
   MenuItem *item;

   if( !topBar || key == 0 )
      return F;

   shortcut = TopBarGetShortct( topBar, key );
   if( shortcut > 0 )
   {
      item = topBar->items[ shortcut - 1 ];
      if( !item->enabled || item->popUp )
         return F;

      TopBarSelect( topBar, shortcut );
      menusysRun( item, id );

      return T;
   }

   position = IIF( topBar->current == 0, 1, topBar->current );
   for( int i = 1; i <= topBar->itemCount; ++i )
   {
      item = topBar->items[ position - 1 ];
      if( item->enabled && item->popUp && menusysIsQuick( item->popUp, key, id ) )
         return T;

      position = IIF( position == topBar->itemCount, 1, position + 1 );
   }

   return F;
}

/* ---------------------------------------------------------------------------------------------
   MenuSys: the active menu
   --------------------------------------------------------------------------------------------- */

// The current item, from 1, of the menu at level; 0: none
static int menusysCurrent( const MenuSys *ms, int level )
{
   return level == 1 ? ms->topBar->current : ms->popUps[ level ]->current;
}

// The item at position, from 1, of the menu at level; NULL: none
static MenuItem *menusysItem( const MenuSys *ms, int level, int position )
{
   return level == 1 ? TopBarGetItem( ms->topBar, position ) : PopUpGetItem( ms->popUps[ level ], position );
}

// Select the item at position, from 1 (0: none), of the active menu and draw the menu
static void menusysSelect( MenuSys *ms, int position )
{
   if( ms->level == 1 )
   {
      TopBarSelect( ms->topBar, position );
      TopBarDisplay( ms->topBar );
   }
   else
   {
      PopUpSelect( ms->popUps[ ms->level ], position );
      PopUpDisplay( ms->popUps[ ms->level ] );
   }
}

// The next (step 1) or previous (step -1) selectable item of the active menu, around the ends;
// step 0 gives the first one; 0 when there is none
static int menusysMove( const MenuSys *ms, int step )
{
   int position;

   if( ms->level == 1 )
   {
      const TopBarMenu *topBar = ms->topBar;

      position = IIF( step > 0, TopBarGetNext( topBar ), IIF( step < 0, TopBarGetPrev( topBar ), 0 ) );
      if( position == 0 )
         position = IIF( step < 0, TopBarGetLast( topBar ), TopBarGetFirst( topBar ) );
   }
   else
   {
      const PopUpMenu *popUp = ms->popUps[ ms->level ];

      position = IIF( step > 0, PopUpGetNext( popUp ), IIF( step < 0, PopUpGetPrev( popUp ), 0 ) );
      if( position == 0 )
         position = IIF( step < 0, PopUpGetLast( popUp ), PopUpGetFirst( popUp ) );
   }

   return position;
}

/* ---------------------------------------------------------------------------------------------
   MenuSys: opening and closing the levels
   --------------------------------------------------------------------------------------------- */

// Open the submenu of the current item of the active menu as the new active menu, with its first
// selectable item selected (select T) or none; F when the current item opens no submenu
static xBool menusysPush( MenuSys *ms, xBool select )
{
   MenuItem  *item = menusysItem( ms, ms->level, menusysCurrent( ms, ms->level ) );
   PopUpMenu *popUp;

   if( !item || !item->popUp || ms->level >= MENUSYS_LEVELS )
      return F;

   popUp = item->popUp;
   ms->popUps[ ++ms->level ] = popUp;
   PopUpSelect( popUp, IIF( select, PopUpGetFirst( popUp ), 0 ) );
   if( PopUpIsOpen( popUp ) )
      PopUpDisplay( popUp );
   else
      PopUpOpen( popUp );

   return T;
}

// Close the active submenu and make the menu above it active; F on the top bar
static xBool menusysPop( MenuSys *ms )
{
   if( ms->level <= 1 )
      return F;

   PopUpSelect( ms->popUps[ ms->level ], 0 );
   PopUpClose( ms->popUps[ ms->level ], T );
   ms->popUps[ ms->level-- ] = NULL;

   return T;
}

// Make the menu at level (not above the active one) active and close the open submenu of its
// current item with all the submenus below it; F when the current item has no submenu
static xBool menusysPopChild( MenuSys *ms, int level )
{
   MenuItem *item = menusysItem( ms, level, menusysCurrent( ms, level ) );
   xBool     closed = item && item->popUp;

   if( closed )
      PopUpClose( item->popUp, T );

   for( int i = level + 1; i <= ms->level; ++i )
      ms->popUps[ i ] = NULL;

   ms->level = level;

   return closed;
}

// Close all the submenus and make the top bar active
static void menusysPopAll( MenuSys *ms )
{
   if( ms->level >= 2 )
      PopUpClose( ms->popUps[ 2 ], T );

   for( int i = 2; i <= ms->level; ++i )
      ms->popUps[ i ] = NULL;

   ms->level = 1;
}

// Run the current item of the active menu when it opens no submenu: the cursor of the caller
// comes back while its block runs, then the active submenu closes; its id, or 0 when nothing ran
static int menusysExecute( MenuSys *ms )
{
   MenuItem *item = menusysItem( ms, ms->level, menusysCurrent( ms, ms->level ) );

   if( !item || item->popUp )
      return 0;

   SetPos( ms->oldRow, ms->oldCol );
   SetCursor( ms->oldCursor );
   if( item->block )
      item->block( item );

   SetCursor( SC_NONE );
   menusysPop( ms );

   return item->id;
}

// Where the mouse is: the deepest open menu (level) and its enabled item (position) under the
// mouse; F on a border, a separator, a disabled item or outside the menus
static xBool menusysHitTest( const MenuSys *ms, int *level, int *position )
{
   int row = MRow();
   int col = MCol();
   int hit;

   for( *level = ms->level; *level >= 1; --*level )
   {
      hit = IIF( *level == 1, TopBarHitTest( ms->topBar, row, col ), PopUpHitTest( ms->popUps[ *level ], row, col ) );
      if( hit < 0 )
         return F;

      if( hit > 0 && menusysItem( ms, *level, hit )->enabled )
      {
         *position = hit;
         return T;
      }
   }

   return F;
}

// T: the mouse is outside the top bar and the open submenus
static xBool menusysOutside( const MenuSys *ms )
{
   int row = MRow();
   int col = MCol();

   if( TopBarHitTest( ms->topBar, row, col ) != HTNOWHERE )
      return F;

   for( int level = 2; level <= ms->level; ++level )
      if( PopUpHitTest( ms->popUps[ level ], row, col ) != HTNOWHERE )
         return F;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   MenuSys: the message line
   --------------------------------------------------------------------------------------------- */

// Erase the message line, then with show T write the message of the current item of the active
// menu centered on it, cut to the width of the line
static void menusysShowMsg( MenuSys *ms, xBool show )
{
   MenuItem *item;
   int       width = ms->msgRight - ms->msgLeft + 1;
   int       length;
   int       before;
   char     *line;
   char      letter[ 5 ];

   if( ms->msgShown && ms->msgScreen )
      RestScreen( ms->msgRow, ms->msgLeft, ms->msgRow, ms->msgRight, ms->msgScreen );

   ms->msgShown = F;
   if( !show || !ms->msgFlag || width <= 0 )
      return;

   item = menusysItem( ms, ms->level, menusysCurrent( ms, ms->level ) );
   if( !item || !*item->message )
      return;

   length = classesLength( item->message );
   length = IIF( length < width, length, width );
   before = ( width - length ) / 2;
   line = xgrab( ( size_t )width * 4 + 1 );
   memset( line, ' ', ( size_t )before );
   line[ before ] = 0;
   for( int i = 0; i < length; ++i )
   {
      classesCharAt( item->message, i, letter );
      strcat( line, letter );
   }

   for( int i = before + length; i < width; ++i )
      strcat( line, " " );

   classesWrite( ms->msgRow, ms->msgLeft, line, ms->msgColor );
   xfree( line );
   ms->msgShown = T;
}

/* ---------------------------------------------------------------------------------------------
   MenuSys: the start and the end of MenuModal()
   --------------------------------------------------------------------------------------------- */

// Start a MenuModal(): the cursor of the caller is kept and hidden; with msgRow, msgLeft and
// msgRight not NIL the message line is cleared and the screen under it kept; msgColor NULL is
// the first color of SetColor()
static void menusysStart( MenuSys *ms, TopBarMenu *topBar, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   memset( ms, 0, sizeof( MenuSys ) );
   ms->topBar = topBar;
   ms->level = 1;
   ms->oldRow = Row();
   ms->oldCol = Col();
   ms->oldCursor = SetCursor( SC_NONE );
   ms->msgFlag = msgRow != NIL && msgLeft != NIL && msgRight != NIL;
   ms->msgRow = msgRow;
   ms->msgLeft = msgLeft;
   ms->msgRight = msgRight;
   if( msgColor )
      snprintf( ms->msgColor, sizeof( ms->msgColor ), "%s", msgColor );
   else
      classesColor( SetColor( NULL ), 1, ms->msgColor, sizeof( ms->msgColor ) );

   if( ms->msgFlag )
   {
      Scroll( msgRow, msgLeft, msgRow, msgRight, 0, 0 );
      ms->msgScreen = SaveScreen( msgRow, msgLeft, msgRow, msgRight );
   }
}

// End a MenuModal(): the screen under the message line comes back, all the submenus close and
// the cursor of the caller comes back
static void menusysEnd( MenuSys *ms )
{
   if( ms->msgScreen )
      RestScreen( ms->msgRow, ms->msgLeft, ms->msgRow, ms->msgRight, ms->msgScreen );

   xfree( ms->msgScreen );
   ms->msgScreen = NULL;
   menusysPopAll( ms );
   SetPos( ms->oldRow, ms->oldCol );
   SetCursor( ms->oldCursor );
}

/* ---------------------------------------------------------------------------------------------
   MenuSys: MenuModal()
   --------------------------------------------------------------------------------------------- */

// T for an event of the window (K_RESIZE to K_MENU), not a key
static xBool menusysWindowEvent( int key )
{
   return key >= K_RESIZE && key <= K_MENU;
}

// T for K_RESIZE and K_CLOSE: they end the menu and go back to the keyboard buffer, so the
// program draws its screen for the new size or closes
static xBool menusysEnds( int key )
{
   return key == K_RESIZE || key == K_CLOSE;
}

// The item at position of the active menu was chosen: its submenu opens, or else it runs; the id
// of the item that ran, 0 when none ran or its id is 0
static int menusysChoose( MenuSys *ms, int position )
{
   int id = 0;

   menusysSelect( ms, position );
   if( !menusysPush( ms, T ) )
   {
      menusysShowMsg( ms, F );
      id = menusysExecute( ms );
   }

   return id;
}

// The left mouse button went down: on an item of the active menu it is selected and its submenu
// opens; on an item of a menu below, that menu becomes active, the submenu of its current item
// closes and the new item is selected with its submenu (the same item: its submenu stays
// closed); outside the menus the active submenu closes
static void menusysMouseDown( MenuSys *ms )
{
   int level;
   int position;

   if( !menusysHitTest( ms, &level, &position ) )
   {
      menusysPop( ms );
      return;
   }

   if( level == ms->level )
   {
      menusysSelect( ms, position );
      menusysPush( ms, T );
   }
   else
   {
      menusysPopChild( ms, level );
      if( position != menusysCurrent( ms, level ) )
      {
         menusysSelect( ms, position );
         menusysPush( ms, T );
      }
   }

   menusysShowMsg( ms, T );
}

// The mouse moved, with or without a button down: on another item of a menu below the active one,
// that menu becomes active with the new item and its submenu; on another item of the active menu,
// the submenu of the old item closes and the new item is selected with its submenu
static void menusysMouseMove( MenuSys *ms )
{
   int level;
   int position;

   if( !menusysHitTest( ms, &level, &position ) || position == menusysCurrent( ms, level ) )
      return;

   menusysPopChild( ms, level );
   menusysSelect( ms, position );
   menusysPush( ms, T );
   menusysShowMsg( ms, T );
}

// The left mouse button went up: on the current item of the active menu the item runs; its id,
// 0 when nothing ran or its id is 0
static int menusysMouseUp( MenuSys *ms )
{
   int level;
   int position;

   if( !menusysHitTest( ms, &level, &position ) || level != ms->level || position != menusysCurrent( ms, level ) )
      return 0;

   menusysShowMsg( ms, F );

   return menusysExecute( ms );
}

// The menu at work: the top bar topBar with its submenus, starting at the item selection of the
// top bar; with selection 0 the first key chooses the item: a click on it, Alt + its accelerator
// key, a shortcut key (the item runs at once and MenuModal() ends), or any other key for the
// first item. The keys: Down opens the submenu of the top bar item or moves down, Up moves up,
// Left and Right move to the previous or next top bar item with its submenu, Enter opens the
// submenu or runs the item, Esc closes the submenu or ends; the accelerator key of an item of the
// active menu, a shortcut key and Alt + the accelerator key of a top bar item choose the item.
// The mouse: moving follows the items and levels (with or without a button down; xBase follows
// them only with the left button down), the left button down selects the item and opens its
// submenu, the button up on the selected item runs it, a click outside the menus closes the
// active submenu. The message of the current item is shown on msgRow from msgLeft to msgRight
// (NIL: no message line) in msgColor (NULL: the first color of SetColor()). The id of the item
// that ran (an item with id 0 runs and the menu goes on), -1 for Esc on the top bar or when READ
// goes on with a Get, 0 when the selected item is disabled or there is no menu. With getList
// (count Gets, NULL: none) a click on a Get outside the menus or Alt + the accelerator key of a
// Get ends the menu: the active Get of READ ends with GE_MOUSEHIT or GE_SHORTCUT and that Get is
// the next one. A change of the size of the window (K_RESIZE) or its close button (K_CLOSE) ends
// the menu with -1 and the event goes back to the keyboard buffer for the program
int MenuModal( TopBarMenu *topBar, int selection, int msgRow, int msgLeft, int msgRight, const char *msgColor, Get *getList[], int count )
{
   MenuSys   ms;
   MenuItem *item;
   int       result = 0;
   int       position;
   int       key;
   xBool     subMenu;

   if( !topBar || topBar->itemCount == 0 )
      return 0;

   menusysStart( &ms, topBar, msgRow, msgLeft, msgRight, msgColor );
   TopBarSelect( topBar, selection );
   TopBarDisplay( topBar );
   if( selection <= 0 )
   {
      while( selection <= 0 )
      {
         key = Inkey( 0, INKEY_KEYBOARD | INKEY_LDOWN | INKEY_GTEVENT );
         if( menusysEnds( key ) )
         {
            menusysEnd( &ms );
            inkeyIns( key );
            return -1;
         }

         if( menusysWindowEvent( key ) )
            continue;

         if( key == K_LBUTTONDOWN || key == K_LDBLCLK )
            selection = TopBarHitTest( topBar, MRow(), MCol() );
         else if( ( selection = TopBarGetAccel( topBar, key ) ) == 0 )
         {
            if( IsShortCut( topBar, key, &result ) )
            {
               menusysEnd( &ms );
               return result;
            }

            selection = 1;
         }
      }

      TopBarSelect( topBar, selection );
      TopBarDisplay( topBar );
   }

   item = TopBarGetItem( topBar, selection );
   if( !item || !item->enabled )
   {
      menusysEnd( &ms );
      return 0;
   }

   menusysShowMsg( &ms, T );
   for( ;; )
   {
      key = Inkey( 0, INKEY_ALL | INKEY_GTEVENT );
      if( menusysEnds( key ) )
      {
         result = -1;
         break;
      }

      if( menusysWindowEvent( key ) )
         continue;

      if( key == K_MOUSEMOVE )
         menusysMouseMove( &ms );
      else if( key == K_LBUTTONDOWN || key == K_LDBLCLK )
      {
         if( menusysOutside( &ms ) && getsysMenuHit( getList, count, MRow(), MCol() ) )
         {
            result = -1;
            break;
         }

         menusysMouseDown( &ms );
      }
      else if( key == K_LBUTTONUP )
      {
         if( ( result = menusysMouseUp( &ms ) ) != 0 )
            break;
      }
      else if( key == K_DOWN )
      {
         if( ms.level > 1 )
            menusysSelect( &ms, menusysMove( &ms, 1 ) );
         else if( !menusysPush( &ms, T ) )
            continue;

         menusysShowMsg( &ms, T );
      }
      else if( key == K_UP )
      {
         if( ms.level > 1 )
         {
            menusysSelect( &ms, menusysMove( &ms, -1 ) );
            menusysShowMsg( &ms, T );
         }
      }
      else if( key == K_LEFT || key == K_RIGHT )
      {
         subMenu = ms.level > 1;
         if( subMenu )
            menusysPop( &ms );

         if( ms.level == 1 )
         {
            menusysSelect( &ms, menusysMove( &ms, IIF( key == K_LEFT, -1, 1 ) ) );
            if( subMenu )
               menusysPush( &ms, T );
         }

         menusysShowMsg( &ms, T );
      }
      else if( key == K_ENTER )
      {
         if( menusysPush( &ms, T ) )
            menusysShowMsg( &ms, T );
         else
         {
            menusysShowMsg( &ms, F );
            if( ( result = menusysExecute( &ms ) ) != 0 )
               break;
         }
      }
      else if( key == K_ESC )
      {
         if( !menusysPop( &ms ) )
         {
            result = -1;
            break;
         }

         menusysSelect( &ms, menusysCurrent( &ms, ms.level ) );
         menusysShowMsg( &ms, T );
      }
      else if( ( position = IIF( ms.level == 1, TopBarGetAccel( topBar, key ), PopUpGetAccel( ms.popUps[ ms.level ], key ) ) ) != 0 )
      {
         if( menusysItem( &ms, ms.level, position )->enabled )
         {
            if( ( result = menusysChoose( &ms, position ) ) != 0 )
               break;

            menusysShowMsg( &ms, T );
         }
      }
      else if( IsShortCut( topBar, key, &result ) )
      {
         if( result != 0 )
            break;
      }
      else if( getsysMenuAccel( getList, count, key ) )
      {
         result = -1;
         break;
      }
      else if( ( position = TopBarGetAccel( topBar, key ) ) != 0 )
      {
         if( TopBarGetItem( topBar, position )->enabled )
         {
            menusysPopAll( &ms );
            if( ( result = menusysChoose( &ms, position ) ) != 0 )
               break;

            menusysShowMsg( &ms, T );
         }
      }
   }

   menusysEnd( &ms );
   if( menusysEnds( key ) )
      inkeyIns( key );

   return result;
}

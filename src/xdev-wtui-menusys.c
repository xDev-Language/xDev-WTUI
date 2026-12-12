#include "xdev-wtui-classes-internal.h"
#include "xdev-inkey.h"
#include "xdev-setcursor.h"

#define MENUSYS_LEVELS 16

typedef struct
{
   TopBarMenu *topBar;
   PopUpMenu  *popUps[ MENUSYS_LEVELS + 1 ];
   int         level;
   xBool       msgFlag;
   xBool       msgShown;
   int         msgRow;
   int         msgLeft;
   int         msgRight;
   char        msgColor[ CLRSTR_LEN ];
   char       *msgScreen;
   int         oldRow;
   int         oldCol;
   int         oldCursor;
} MenuSys;

static void menusysRun( MenuItem *item, int *id )
{
   if( id )
      *id = item->id;

   if( item->block )
      item->block( item );
}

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

static int menusysCurrent( const MenuSys *ms, int level )
{
   return level == 1 ? ms->topBar->current : ms->popUps[ level ]->current;
}

static MenuItem *menusysItem( const MenuSys *ms, int level, int position )
{
   return level == 1 ? TopBarGetItem( ms->topBar, position ) : PopUpGetItem( ms->popUps[ level ], position );
}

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

static xBool menusysPush( MenuSys *ms, xBool select )
{
   MenuItem  *item = menusysItem( ms, ms->level, menusysCurrent( ms, ms->level ) );
   PopUpMenu *popUp;

   if( !item || !item->popUp || ms->level >= MENUSYS_LEVELS )
      return F;

   popUp                     = item->popUp;
   ms->popUps[ ++ms->level ] = popUp;
   PopUpSelect( popUp, IIF( select, PopUpGetFirst( popUp ), 0 ) );
   if( PopUpIsOpen( popUp ) )
      PopUpDisplay( popUp );
   else
      PopUpOpen( popUp );

   return T;
}

static xBool menusysPop( MenuSys *ms )
{
   if( ms->level <= 1 )
      return F;

   PopUpSelect( ms->popUps[ ms->level ], 0 );
   PopUpClose( ms->popUps[ ms->level ], T );
   ms->popUps[ ms->level-- ] = NULL;

   return T;
}

static xBool menusysPopChild( MenuSys *ms, int level )
{
   MenuItem *item   = menusysItem( ms, level, menusysCurrent( ms, level ) );
   xBool     closed = item && item->popUp;

   if( closed )
      PopUpClose( item->popUp, T );

   for( int i = level + 1; i <= ms->level; ++i )
      ms->popUps[ i ] = NULL;

   ms->level = level;

   return closed;
}

static void menusysPopAll( MenuSys *ms )
{
   if( ms->level >= 2 )
      PopUpClose( ms->popUps[ 2 ], T );

   for( int i = 2; i <= ms->level; ++i )
      ms->popUps[ i ] = NULL;

   ms->level = 1;
}

static void menusysCheck( MenuSys *ms )
{
   for( int level = 2; level <= ms->level; ++level )
   {
      int   count = IIF( level == 2, TopBarGetItemCount( ms->topBar ), PopUpGetItemCount( ms->popUps[ level - 1 ] ) );
      xBool found = F;

      for( int i = 1; i <= count && !found; ++i )
      {
         MenuItem *item = menusysItem( ms, level - 1, i );

         found = item && item->popUp == ms->popUps[ level ];
      }

      if( !found )
      {
         for( int i = level; i <= ms->level; ++i )
            ms->popUps[ i ] = NULL;

         ms->level = level - 1;
         break;
      }
   }
}

static int menusysExecute( MenuSys *ms )
{
   MenuItem *item = menusysItem( ms, ms->level, menusysCurrent( ms, ms->level ) );
   int       id;
   int       level = ms->level;

   if( !item || item->popUp )
      return 0;

   id = item->id;
   SetPos( ms->oldRow, ms->oldCol );
   SetCursor( ms->oldCursor );
   if( item->block )
      item->block( item );

   SetCursor( SC_NONE );
   menusysCheck( ms );
   if( ms->level == level )
      menusysPop( ms );

   return id;
}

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

static void menusysShowMsg( MenuSys *ms, xBool show )
{
   MenuItem *item;
   int       width = ms->msgRight - ms->msgLeft + 1;
   int       length;
   int       before;
   char     *line;
   char      letter[ 5 ];
   size_t    used;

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
   line   = xgrab( ( size_t )width * 4 + 1 );
   memset( line, ' ', ( size_t )before );
   used = ( size_t )before;
   for( int i = 0; i < length; ++i )
   {
      size_t bytes;

      classesCharAt( item->message, i, letter );
      bytes = strlen( letter );
      memcpy( line + used, letter, bytes );
      used += bytes;
   }

   memset( line + used, ' ', ( size_t )( width - before - length ) );
   used += ( size_t )( width - before - length );
   line[ used ] = 0;

   classesWrite( ms->msgRow, ms->msgLeft, line, ms->msgColor );
   xfree( line );
   ms->msgShown = T;
}

static void menusysStart( MenuSys *ms, TopBarMenu *topBar, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   memset( ms, 0, sizeof( MenuSys ) );
   ms->topBar    = topBar;
   ms->level     = 1;
   ms->oldRow    = Row();
   ms->oldCol    = Col();
   ms->oldCursor = SetCursor( SC_NONE );
   ms->msgFlag   = msgRow != NIL && msgLeft != NIL && msgRight != NIL;
   ms->msgRow    = msgRow;
   ms->msgLeft   = msgLeft;
   ms->msgRight  = msgRight;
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

static xBool menusysWindowEvent( int key )
{
   return key >= K_RESIZE && key <= K_MENU;
}

static xBool menusysEnds( int key )
{
   return key == K_RESIZE || key == K_CLOSE;
}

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

static int menusysMouseUp( MenuSys *ms )
{
   int level;
   int position;

   if( !menusysHitTest( ms, &level, &position ) || level != ms->level || position != menusysCurrent( ms, level ) )
      return 0;

   menusysShowMsg( ms, F );

   return menusysExecute( ms );
}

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
         menusysCheck( &ms );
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

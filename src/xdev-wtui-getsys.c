#include "xdev-wtui-classes-internal.h"
#include "xdev-inkey.h"

#define GETSYS_SCORE_ROW 0
#define GETSYS_SCORE_COL 60

typedef struct
{
   xBool killRead;
   xBool bumpTop;
   xBool bumpBottom;
   int   lastExitState;
   int   lastPos;
   Get  *activeGet;
   char *readVar;
   int   nextGet;
   int   hitCode;
   Get  *entered;
   int   pos;
} GetSysState;

static GetSysState     getsysCurrent;
static ReadFormatBlock getsysFormat;
static xBool           getsysUpdated;
static int             getsysMenuId;

static int getsysLength( const char *text )
{
   int length = 0;

   for( const unsigned char *p = ( const unsigned char * )text; *p; ++p )
      length += ( *p & 0xC0 ) != 0x80;

   return length;
}

static void getsysWrite( int row, int col, const char *text )
{
   int oldRow = Row();
   int oldCol = Col();

   DispBegin();
   SetPos( row, col );
   DispOut( text, NULL );
   SetPos( oldRow, oldCol );
   DispEnd();
}

static void getsysWaitKey( void )
{
   int key = Inkey( 0, NIL );

   if( key != 0 )
      inkeyIns( key );
}

static void getsysShowScoreboard( void )
{
   if( Set( _SET_SCOREBOARD, NIL ) )
      getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, IIF( Set( _SET_INSERT, NIL ), "Ins", "   " ) );
}

static void getsysDateMsg( void )
{
   if( !Set( _SET_SCOREBOARD, NIL ) )
      return;

   getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, "Invalid Date" );
   getsysWaitKey();
   getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, "            " );
}

static xBool getsysRangeMsg( const char *low, const char *high )
{
   char text[ 160 ];
   char blank[ 160 ];
   int  length;
   int  start;

   if( !Set( _SET_SCOREBOARD, NIL ) )
      return F;

   while( *low == ' ' )
      ++low;

   while( *high == ' ' )
      ++high;

   snprintf( text, sizeof( text ), "Range: %s - %s", low, high );
   length = getsysLength( text );
   start  = IIF( MaxCol() - length < GETSYS_SCORE_COL, MaxCol() - length, GETSYS_SCORE_COL );
   start  = IIF( start < 0, 0, start );
   getsysWrite( GETSYS_SCORE_ROW, start, text );
   getsysWaitKey();
   length = IIF( length < ( int )sizeof( blank ) - 1, length, ( int )sizeof( blank ) - 1 );
   memset( blank, ' ', ( size_t )length );
   blank[ length ] = 0;
   getsysWrite( GETSYS_SCORE_ROW, start, blank );

   return F;
}

static void getsysMessage( const char *message, int row, int left, int right, const char *color )
{
   int         width = right - left + 1;
   const char *text  = IIF( message, message, "" );
   char       *line;
   char       *p;
   int         length = getsysLength( text );
   int         used   = IIF( length < width, ( width - length ) / 2, 0 );

   if( width <= 0 )
      return;

   line = xgrab( strlen( text ) + ( size_t )width + 1 );
   p    = line;
   for( int i = 0; i < used; ++i )
      *p++ = ' ';

   for( ; *text && used < width; ++used )
   {
      *p++ = *text++;
      while( ( ( unsigned char )*text & 0xC0 ) == 0x80 )
         *p++ = *text++;
   }

   for( ; used < width; ++used )
      *p++ = ' ';

   *p = 0;
   SetPos( row, left );
   DispOut( line, color );
   xfree( line );
}

static const char *getsysCaption( const Get *get )
{
   const char *caption;

   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      caption = CheckBoxGetCaption( get->control );
      break;

   case GET_CONTROL_LISTBOX:
      caption = ListBoxGetCaption( get->control );
      break;

   case GET_CONTROL_PUSHBUTTON:
      caption = PushButtonGetCaption( get->control );
      break;

   case GET_CONTROL_RADIOGROUP:
      caption = RadioGroupGetCaption( get->control );
      break;

   default:
      caption = get->caption;
      break;
   }

   return IIF( caption, caption, "" );
}

static const char *getsysGetMessage( const Get *get )
{
   const char *message;

   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      message = CheckBoxGetMessage( get->control );
      break;

   case GET_CONTROL_LISTBOX:
      message = ListBoxGetMessage( get->control );
      break;

   case GET_CONTROL_PUSHBUTTON:
      message = PushButtonGetMessage( get->control );
      break;

   case GET_CONTROL_RADIOGROUP:
      message = RadioGroupGetMessage( get->control );
      break;

   case GET_CONTROL_TBROWSE:
      message = TBrowseGetMessage( get->control );
      break;

   default:
      message = get->message;
      break;
   }

   return IIF( message, message, "" );
}

static void getsysPostActiveGet( Get *get )
{
   size_t length = strlen( get->name );

   getsysCurrent.activeGet = get;
   xfree( getsysCurrent.readVar );
   getsysCurrent.readVar = xgrab( length + 1 );
   for( size_t i = 0; i <= length; ++i )
   {
      unsigned char character = ( unsigned char )get->name[ i ];

      getsysCurrent.readVar[ i ] = ( char )IIF( character < 0x80, toupper( character ), character );
   }

   getsysShowScoreboard();
}

static int getsysSettle( Get *getList[], int count, int pos, xBool init )
{
   int exitState;

   if( pos == 0 )
      exitState = GE_DOWN;
   else if( init )
      exitState = GE_NOEXIT;
   else
      exitState = getList[ pos - 1 ]->exitState;

   if( exitState == GE_ESCAPE || exitState == GE_WRITE )
      return 0;

   if( exitState != GE_WHEN )
   {
      getsysCurrent.lastPos    = pos;
      getsysCurrent.bumpTop    = F;
      getsysCurrent.bumpBottom = F;
   }
   else if( getsysCurrent.lastExitState != GE_NOEXIT )
      exitState = getsysCurrent.lastExitState;
   else
      exitState = IIF( getsysCurrent.nextGet < getsysCurrent.lastPos, GE_UP, GE_DOWN );

   switch( exitState )
   {
   case GE_UP:
      --pos;
      break;

   case GE_DOWN:
   case GE_ENTER:
      ++pos;
      break;

   case GE_TOP:
      pos                   = 1;
      getsysCurrent.bumpTop = T;
      exitState             = GE_DOWN;
      break;

   case GE_BOTTOM:
      pos                      = count;
      getsysCurrent.bumpBottom = T;
      exitState                = GE_UP;
      break;

   case GE_SHORTCUT:
   case GE_MOUSEHIT:
      return getsysCurrent.nextGet;

   default:
      break;
   }

   if( pos == 0 )
   {
      if( !ReadExit( NIL ) && !getsysCurrent.bumpBottom )
      {
         getsysCurrent.bumpTop = T;
         pos                   = getsysCurrent.lastPos;
         exitState             = GE_DOWN;
      }
   }
   else if( pos == count + 1 )
   {
      if( !ReadExit( NIL ) && exitState != GE_ENTER && !getsysCurrent.bumpTop )
      {
         getsysCurrent.bumpBottom = T;
         pos                      = getsysCurrent.lastPos;
         exitState                = GE_UP;
      }
      else
         pos = 0;
   }

   getsysCurrent.lastExitState = exitState;
   if( pos != 0 )
      getList[ pos - 1 ]->exitState = exitState;

   return pos;
}

static xBool getsysHitTest( Get *getList[], int count, int row, int col )
{
   getsysCurrent.nextGet = 0;
   for( int i = 0; i < count; ++i )
   {
      getsysCurrent.hitCode = GetHitTest( getList[ i ], row, col );
      if( getsysCurrent.hitCode != HTNOWHERE )
      {
         getsysCurrent.nextGet = i + 1;
         break;
      }
   }

   if( getsysCurrent.nextGet != 0 && !GuiPreValidate( getList[ getsysCurrent.nextGet - 1 ] ) )
      getsysCurrent.nextGet = 0;

   if( getsysCurrent.nextGet == 0 )
      getsysCurrent.hitCode = HTNOWHERE;
   else
      getsysCurrent.entered = getList[ getsysCurrent.nextGet - 1 ];

   return getsysCurrent.nextGet != 0;
}

static int getsysAccelerator( Get *getList[], int count, int key )
{
   int  start;
   int  end;
   char letter;

   letter = classesAltLetter( key );
   if( !letter )
      return 0;

   start = getsysCurrent.pos + 1;
   end   = count;
   for( int pass = 0; pass < 2; ++pass )
   {
      for( int i = start; i <= end; ++i )
      {
         const char *hot = strchr( getsysCaption( getList[ i - 1 ] ), '&' );

         if( hot && hot[ 1 ] && tolower( ( unsigned char )hot[ 1 ] ) == letter )
         {
            if( !GuiPreValidate( getList[ i - 1 ] ) )
               return 0;

            getsysCurrent.entered = getList[ i - 1 ];

            return i;
         }
      }

      start = 1;
      end   = getsysCurrent.pos - 1;
   }

   return 0;
}

xBool getsysMenuAccel( Get *getList[], int count, int key )
{
   int hot;

   if( !getList || count <= 0 || ( hot = getsysAccelerator( getList, count, key ) ) == 0 )
      return F;

   if( getsysCurrent.activeGet )
      getsysCurrent.activeGet->exitState = GE_SHORTCUT;

   getsysCurrent.nextGet = hot;

   return T;
}

xBool getsysMenuHit( Get *getList[], int count, int row, int col )
{
   if( !getList || count <= 0 || !getsysHitTest( getList, count, row, col ) )
      return F;

   if( getsysCurrent.activeGet )
      getsysCurrent.activeGet->exitState = GE_MOUSEHIT;

   return T;
}

static void getsysMenu( Get *get, TopBarMenu *menu, int position, Get *getList[], int count, int msgRow, int msgLeft, int msgRight,
                        const char *msgColor )
{
   getsysMenuId = MenuModal( menu, position, msgRow, msgLeft, msgRight, msgColor, getList, count );
   if( msgRow != NIL && msgLeft != NIL && msgRight != NIL )
      getsysMessage( getsysGetMessage( get ), msgRow, msgLeft, msgRight, msgColor );
}

static void getsysControlFocus( Get *get, xBool focus )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      if( focus )
         CheckBoxSetFocus( get->control );
      else
         CheckBoxKillFocus( get->control );
      break;

   case GET_CONTROL_LISTBOX:
      if( focus )
         ListBoxSetFocus( get->control );
      else
         ListBoxKillFocus( get->control );
      break;

   case GET_CONTROL_PUSHBUTTON:
      if( focus )
         PushButtonSetFocus( get->control );
      else
         PushButtonKillFocus( get->control );
      break;

   case GET_CONTROL_RADIOGROUP:
      if( focus )
         RadioGroupSetFocus( get->control );
      else
         RadioGroupKillFocus( get->control );
      break;

   default:
      break;
   }
}

static xBool getsysControlTypeOut( Get *get )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      return CheckBoxGetTypeOut( get->control );

   case GET_CONTROL_LISTBOX:
      return ListBoxGetTypeOut( get->control );

   case GET_CONTROL_PUSHBUTTON:
      return PushButtonGetTypeOut( get->control );

   case GET_CONTROL_RADIOGROUP:
      return RadioGroupGetTypeOut( get->control );

   default:
      return F;
   }
}

static void getsysControlSelect( Get *get )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      CheckBoxSelect( get->control, GetVarGetL( get ) );
      break;

   case GET_CONTROL_LISTBOX:
      ListBoxSelect( get->control, getControlPosition( get ) );
      break;

   case GET_CONTROL_RADIOGROUP:
      RadioGroupSelect( get->control, getControlPosition( get ) );
      break;

   default:
      break;
   }
}

static xBool getsysControlAssign( Get *get )
{
   if( get->controlType == GET_CONTROL_TBROWSE )
      return F;

   if( ( get->controlType == GET_CONTROL_LISTBOX && ListBoxGetBuffer( get->control ) < 1 ) ||
       ( get->controlType == GET_CONTROL_RADIOGROUP && RadioGroupGetBuffer( get->control ) < 1 ) )
      return F;

   if( get->type == 'C' )
   {
      const char *value =
         IIF( get->controlType == GET_CONTROL_RADIOGROUP, RadioGroupGetTextValue( get->control ), ListBoxGetTextValue( get->control ) );

      if( strcmp( GetVarGetC( get ), value ) == 0 )
         return F;

      GetVarPutC( get, value );
   }
   else if( get->type == 'L' )
   {
      xBool value = IIF( get->controlType == GET_CONTROL_CHECKBOX, CheckBoxGetBuffer( get->control ), PushButtonGetBuffer( get->control ) );

      if( IIF( GetVarGetL( get ), T, F ) == value )
         return F;

      GetVarPutL( get, value );
   }
   else
   {
      int value = IIF( get->controlType == GET_CONTROL_RADIOGROUP, RadioGroupGetBuffer( get->control ), ListBoxGetBuffer( get->control ) );

      if( GetVarGetN( get ) == value )
         return F;

      GetVarPutN( get, value );
   }

   return T;
}

static xBool getsysControlHit( Get *get, int hit )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      if( hit == HTCLIENT || hit == HTCAPTION )
         CheckBoxSelect( get->control, NIL );
      break;

   case GET_CONTROL_LISTBOX:
      if( hit > 0 )
         ListBoxSelect( get->control, hit );
      else if( hit == HTDROPBUTTON && !ListBoxGetIsOpen( get->control ) )
      {
         ListBoxOpen( get->control );
         return F;
      }
      else if( hit >= HTSCROLLBLOCKINC && hit <= HTSCROLLTHUMBDRAG )
      {
         ListBoxScroll( get->control, hit );
         return F;
      }
      break;

   case GET_CONTROL_PUSHBUTTON:
      if( hit != HTNOWHERE )
         PushButtonSelect( get->control, K_LBUTTONDOWN );
      break;

   case GET_CONTROL_RADIOGROUP:
      if( hit > 0 )
         RadioGroupSelect( get->control, hit );
      break;

   default:
      break;
   }

   return T;
}

static void getsysControlClose( Get *get )
{
   if( get->controlType == GET_CONTROL_LISTBOX && ListBoxGetDropDown( get->control ) && ListBoxGetIsOpen( get->control ) )
   {
      ListBoxClose( get->control );
      ListBoxDisplay( get->control );
   }
}

static int getsysControlKey( Get *get, int key )
{
   int position;

   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      if( key == K_SPACE )
         CheckBoxSelect( get->control, NIL );
      break;

   case GET_CONTROL_LISTBOX:
      if( key == K_UP )
      {
         ListBoxPrevItem( get->control );
         key = 0;
      }
      else if( key == K_DOWN )
      {
         ListBoxNextItem( get->control );
         key = 0;
      }
      else if( key == K_SPACE )
      {
         if( ListBoxGetDropDown( get->control ) && !ListBoxGetIsOpen( get->control ) )
         {
            ListBoxOpen( get->control );
            key = 0;
         }
      }
      else
      {
         const char *text = GtKeyChar( key );

         if( *text && ( position = ListBoxFindText( get->control, text, ListBoxGetBuffer( get->control ) + 1, F, F ) ) != 0 )
            ListBoxSelect( get->control, position );
      }
      break;

   case GET_CONTROL_PUSHBUTTON:
      if( key == K_SPACE )
         PushButtonSelect( get->control, K_SPACE );
      else if( key == K_ENTER )
      {
         PushButtonSelect( get->control, NIL );
         key = 0;
      }
      break;

   case GET_CONTROL_RADIOGROUP:
      if( key == K_UP )
      {
         RadioGroupPrevItem( get->control );
         key = 0;
      }
      else if( key == K_DOWN )
      {
         RadioGroupNextItem( get->control );
         key = 0;
      }
      else if( ( position = RadioGroupGetAccel( get->control, key ) ) != 0 )
         RadioGroupSelect( get->control, position );
      break;

   default:
      break;
   }

   return key;
}

static xBool getsysPreValidate( Get *get, xBool gui )
{
   xBool when = T;

   if( !get )
      return F;

   if( get->preBlock )
   {
      xBool saved = getsysUpdated;

      when = get->preBlock( get );
      if( gui || get->controlType == GET_CONTROL_NONE )
         GetDisplay( get );

      getsysShowScoreboard();
      getsysUpdated = saved;
   }

   if( getsysCurrent.killRead )
   {
      when           = F;
      get->exitState = GE_ESCAPE;
   }
   else if( !when )
      get->exitState = GE_WHEN;
   else
      get->exitState = GE_NOEXIT;

   return when;
}

static xBool getsysEnter( Get *get, xBool gui )
{
   if( getsysCurrent.entered == get )
   {
      getsysCurrent.entered = NULL;
      get->exitState        = GE_NOEXIT;

      return T;
   }

   return getsysPreValidate( get, gui );
}

Get *GetActive( Get *get )
{
   Get *old = getsysCurrent.activeGet;

   if( get )
      getsysCurrent.activeGet = get;

   return old;
}

xBool GetApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                   const char *msgColor )
{
   int         hot;
   SetKeyBlock block;
   void       *cargo;

   if( !get )
      return F;

   if( ( block = SetKeyGet( key, &cargo ) ) != NULL && GetDoSetKey( block, get, cargo ) )
      return T;

   if( getList && ( hot = getsysAccelerator( getList, count, key ) ) != 0 )
   {
      get->exitState        = GE_SHORTCUT;
      getsysCurrent.nextGet = hot;
   }
   else if( menu && ( hot = TopBarGetAccel( menu, key ) ) != 0 )
   {
      getsysMenu( get, menu, hot, getList, count, msgRow, msgLeft, msgRight, msgColor );
      key = 0;
   }
   else if( menu && IsShortCut( menu, key, NULL ) )
      key = 0;

   switch( key )
   {
   case K_UP:
   case K_SH_TAB:
      get->exitState = GE_UP;
      break;

   case K_DOWN:
   case K_TAB:
      get->exitState = GE_DOWN;
      break;

   case K_ENTER:
      get->exitState = GE_ENTER;
      break;

   case K_ESC:
      if( Set( _SET_ESCAPE, NIL ) )
      {
         GetUndo( get );
         get->exitState = GE_ESCAPE;
      }
      break;

   case K_PGUP:
   case K_PGDN:
   case K_CTRL_W:
      get->exitState = GE_WRITE;
      break;

   case K_CTRL_HOME:
      get->exitState = GE_TOP;
      break;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
   {
      int row = MRow();
      int col = MCol();
      int hit;

      if( menu && ( hit = TopBarHitTest( menu, row, col ) ) != HTNOWHERE )
      {
         getsysMenu( get, menu, hit, getList, count, msgRow, msgLeft, msgRight, msgColor );
         break;
      }

      hit = GetHitTest( get, row, col );
      if( hit == HTCLIENT )
      {
         while( get->col + get->pos - 1 > col )
         {
            int pos = get->pos;

            GetLeft( get );
            if( get->pos == pos )
               break;
         }

         while( get->col + get->pos - 1 < col )
         {
            int pos = get->pos;

            GetRight( get );
            if( get->pos == pos )
               break;
         }
      }
      else if( hit != HTNOWHERE )
         break;
      else if( getList && getsysHitTest( getList, count, row, col ) )
         get->exitState = GE_MOUSEHIT;
      else
         get->exitState = GE_NOEXIT;

      break;
   }

   case K_CTRL_U:
      GetUndo( get );
      break;

   case K_HOME:
      GetHome( get );
      break;

   case K_END:
      GetEnd( get );
      break;

   case K_RIGHT:
      GetRight( get );
      break;

   case K_LEFT:
      GetLeft( get );
      break;

   case K_CTRL_RIGHT:
      GetWordRight( get );
      break;

   case K_CTRL_LEFT:
      GetWordLeft( get );
      break;

   case K_BS:
      GetBackspace( get );
      break;

   case K_DEL:
      GetDelete( get );
      break;

   case K_CTRL_T:
      GetDelWordRight( get );
      break;

   case K_CTRL_Y:
      GetDelEnd( get );
      break;

   case K_CTRL_BS:
      GetDelWordLeft( get );
      break;

   case K_INS:
      Set( _SET_INSERT, !Set( _SET_INSERT, NIL ) );
      getsysShowScoreboard();
      break;

   default:
   {
      const char *text = GtKeyChar( key );

      if( !*text )
         break;

      if( get->type == 'N' && ( *text == '.' || *text == ',' ) )
         GetToDecPos( get );
      else
      {
         if( Set( _SET_INSERT, NIL ) )
            GetInsert( get, text );
         else
            GetOverStrike( get, text );

         if( get->typeOut )
         {
            if( Set( _SET_BELL, NIL ) )
               gtWriteCon( "\a", 1 );

            if( !Set( _SET_CONFIRM, NIL ) )
               get->exitState = GE_ENTER;
         }
      }

      break;
   }
   }

   return T;
}

xBool GetDoSetKey( SetKeyBlock block, Get *get, void *cargo )
{
   xBool saved;
   xBool took;

   if( !block || !get )
      return F;

   if( get->changed )
   {
      GetAssign( get );
      getsysUpdated = T;
   }

   saved = getsysUpdated;
   took  = block( ReadVar(), cargo );
   getsysShowScoreboard();
   GetUpdateBuffer( get );
   getsysUpdated = saved;
   if( getsysCurrent.killRead )
      get->exitState = GE_ESCAPE;

   return took;
}

xBool GetPostValidate( Get *get )
{
   xBool saved;
   xBool valid = T;

   if( !get || get->exitState == GE_ESCAPE )
      return T;

   if( get->badDate )
   {
      GetHome( get );
      getsysDateMsg();
      getsysShowScoreboard();
      return F;
   }

   if( get->changed )
   {
      GetAssign( get );
      getsysUpdated = T;
   }

   GetReset( get );
   if( get->postBlock )
   {
      saved = getsysUpdated;
      SetPos( get->row, get->col + getsysLength( IIF( get->buffer, get->buffer, "" ) ) );
      valid = get->postBlock( get );
      SetPos( get->row, get->col );
      getsysShowScoreboard();
      GetUpdateBuffer( get );
      getsysUpdated = saved;
      if( getsysCurrent.killRead )
      {
         get->exitState = GE_ESCAPE;
         valid          = T;
      }
   }

   return valid;
}

xBool GetPreValidate( Get *get )
{
   return getsysPreValidate( get, F );
}

void GetReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   if( !get || !getsysEnter( get, F ) )
      return;

   getsysCurrent.hitCode = 0;
   GetSetFocus( get );
   while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
   {
      if( get->typeOut )
         get->exitState = GE_ENTER;

      while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
         GetApplyKey( get, Inkey( 0, NIL ), getList, count, menu, msgRow, msgLeft, msgRight, msgColor );

      if( !GetPostValidate( get ) )
         get->exitState = GE_NOEXIT;
   }

   GetKillFocus( get );
}

xBool GuiApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                   const char *msgColor )
{
   int         hot;
   SetKeyBlock block;
   void       *cargo;

   if( !get )
      return F;

   if( get->controlType == GET_CONTROL_NONE )
      return GetApplyKey( get, key, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );

   if( ( block = SetKeyGet( key, &cargo ) ) != NULL && GetDoSetKey( block, get, cargo ) )
      return T;

   if( getList && ( hot = getsysAccelerator( getList, count, key ) ) != 0 )
   {
      get->exitState        = GE_SHORTCUT;
      getsysCurrent.nextGet = hot;
      key                   = 0;
   }
   else if( menu && ( hot = TopBarGetAccel( menu, key ) ) != 0 )
   {
      getsysMenu( get, menu, hot, getList, count, msgRow, msgLeft, msgRight, msgColor );
      key = 0;
   }
   else if( menu && IsShortCut( menu, key, NULL ) )
      key = 0;

   if( key != 0 )
      key = getsysControlKey( get, key );

   switch( key )
   {
   case K_UP:
   case K_SH_TAB:
      get->exitState = GE_UP;
      break;

   case K_DOWN:
   case K_TAB:
      get->exitState = GE_DOWN;
      break;

   case K_ENTER:
      get->exitState = GE_ENTER;
      break;

   case K_ESC:
      if( Set( _SET_ESCAPE, NIL ) )
      {
         getsysControlSelect( get );
         get->exitState = GE_ESCAPE;
      }
      break;

   case K_PGUP:
   case K_PGDN:
   case K_CTRL_W:
      get->exitState = GE_WRITE;
      break;

   case K_CTRL_HOME:
      get->exitState = GE_TOP;
      break;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
   {
      int   row = MRow();
      int   col = MCol();
      int   hit;
      xBool close = T;

      if( menu && ( hit = TopBarHitTest( menu, row, col ) ) != HTNOWHERE )
         getsysMenu( get, menu, hit, getList, count, msgRow, msgLeft, msgRight, msgColor );
      else if( ( hit = GetHitTest( get, row, col ) ) != HTNOWHERE )
         close = getsysControlHit( get, hit );
      else if( getList && getsysHitTest( getList, count, row, col ) )
         get->exitState = GE_MOUSEHIT;
      else
         get->exitState = GE_NOEXIT;

      if( close )
         getsysControlClose( get );

      break;
   }

   default:
      break;
   }

   return T;
}

xBool GuiPostValidate( Get *get )
{
   xBool valid = T;

   if( !get || get->exitState == GE_ESCAPE )
      return T;

   if( get->controlType == GET_CONTROL_NONE )
      return GetPostValidate( get );

   if( getsysControlAssign( get ) )
      getsysUpdated = T;

   if( get->postBlock )
   {
      xBool saved = getsysUpdated;

      valid = get->postBlock( get );
      SetPos( get->row, get->col );
      getsysShowScoreboard();
      getsysControlSelect( get );
      getsysUpdated = saved;
      if( getsysCurrent.killRead )
      {
         get->exitState = GE_ESCAPE;
         valid          = T;
      }
   }

   return valid;
}

xBool GuiPreValidate( Get *get )
{
   return getsysPreValidate( get, T );
}

void GuiReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   if( !get )
      return;

   if( get->controlType == GET_CONTROL_NONE )
   {
      GetReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      return;
   }

   if( get->controlType == GET_CONTROL_TBROWSE )
   {
      TBReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      return;
   }

   if( !getsysEnter( get, T ) )
      return;

   getsysControlSelect( get );
   getsysControlFocus( get, T );
   if( getsysCurrent.hitCode != HTNOWHERE )
      getsysControlHit( get, getsysCurrent.hitCode );

   getsysCurrent.hitCode = HTNOWHERE;
   while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
   {
      if( getsysControlTypeOut( get ) )
         get->exitState = GE_ENTER;

      while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
         GuiApplyKey( get, Inkey( 0, NIL ), getList, count, menu, msgRow, msgLeft, msgRight, msgColor );

      if( !GuiPostValidate( get ) )
         get->exitState = GE_NOEXIT;
   }

   getsysControlFocus( get, F );
}

xBool TBApplyKey( Get *get, TBrowse *browse, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight,
                  const char *msgColor )
{
   int         hot;
   SetKeyBlock block;
   void       *cargo;

   if( !get || !browse )
      return F;

   if( ( block = SetKeyGet( key, &cargo ) ) != NULL && GetDoSetKey( block, get, cargo ) )
      return T;

   if( getList && ( hot = getsysAccelerator( getList, count, key ) ) != 0 )
   {
      get->exitState        = GE_SHORTCUT;
      getsysCurrent.nextGet = hot;
   }
   else if( menu && ( hot = TopBarGetAccel( menu, key ) ) != 0 )
   {
      getsysMenu( get, menu, hot, getList, count, msgRow, msgLeft, msgRight, msgColor );
      key = 0;
   }
   else if( menu && IsShortCut( menu, key, NULL ) )
      key = 0;

   switch( key )
   {
   case K_TAB:
      get->exitState = GE_DOWN;
      break;

   case K_SH_TAB:
      get->exitState = GE_UP;
      break;

   case K_ENTER:
      get->exitState = GE_ENTER;
      break;

   case K_ESC:
      if( Set( _SET_ESCAPE, NIL ) )
         get->exitState = GE_ESCAPE;
      break;

   case K_CTRL_W:
      get->exitState = GE_WRITE;
      break;

   case K_LBUTTONDOWN:
   case K_LDBLCLK:
   {
      int row = MRow();
      int col = MCol();
      int hit;

      if( menu && ( hit = TopBarHitTest( menu, row, col ) ) != HTNOWHERE )
         getsysMenu( get, menu, hit, getList, count, msgRow, msgLeft, msgRight, msgColor );
      else if( TBrowseHitTest( browse, row, col ) == HTNOWHERE )
         get->exitState = IIF( getList && getsysHitTest( getList, count, row, col ), GE_MOUSEHIT, GE_NOEXIT );

      break;
   }

   default:
      break;
   }

   return T;
}

void TBReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   TBrowse *browse;
   xBool    autoLite;
   xBool    message = msgRow != NIL && msgLeft != NIL && msgRight != NIL;
   int      cursor;
   int      key;
   int      processed;

   if( !get )
      return;

   if( get->controlType != GET_CONTROL_TBROWSE )
   {
      GuiReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      return;
   }

   if( !getsysEnter( get, F ) )
      return;

   cursor   = SetCursor( SC_NONE );
   browse   = get->control;
   autoLite = TBrowseGetAutoLite( browse );
   TBrowseSetAutoLite( browse, T );
   TBrowseHilite( browse );

   if( get->exitState == GE_NOEXIT && getsysCurrent.hitCode == HTCELL )
   {
      TBrowseSetRowPos( browse, TBrowseGetMRowPos( browse ) );
      TBrowseSetColPos( browse, TBrowseGetMColPos( browse ) );
      TBrowseInvalidate( browse );
   }

   getsysCurrent.hitCode = HTNOWHERE;
   while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
   {
      while( get->exitState == GE_NOEXIT && !getsysCurrent.killRead )
      {
         key = 0;
         while( !TBrowseStabilize( browse ) && key == 0 )
            key = Inkey( NIL, NIL );

         if( key == 0 )
            key = Inkey( 0, NIL );

         processed = TBrowseApplyKey( browse, key );
         if( processed == TBR_EXIT )
         {
            get->exitState = GE_ESCAPE;
            break;
         }

         if( processed == TBR_EXCEPTION )
         {
            TBApplyKey( get, browse, key, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
            if( message )
               getsysMessage( getsysGetMessage( get ), msgRow, msgLeft, msgRight, msgColor );
         }
      }

      if( get->exitState != GE_SHORTCUT && get->exitState != GE_MOUSEHIT && !GetPostValidate( get ) )
         get->exitState = GE_NOEXIT;
   }

   TBrowseSetAutoLite( browse, autoLite );
   TBrowseDeHilite( browse );
   SetCursor( cursor );
}

xBool RangeCheckC( Get *get, const char *low, const char *high )
{
   const char *value;

   if( !get || !get->changed )
      return T;

   value = GetVarGetC( get );
   if( value && low && high && strcmp( value, low ) >= 0 && strcmp( value, high ) <= 0 )
      return T;

   return getsysRangeMsg( IIF( low, low, "" ), IIF( high, high, "" ) );
}

xBool RangeCheckD( Get *get, int low, int high )
{
   int  value;
   char lowText[ 64 ];

   if( !get || !get->changed )
      return T;

   value = GetVarGetD( get );
   if( value >= low && value <= high )
      return T;

   snprintf( lowText, sizeof( lowText ), "%s", TransformD( low, NULL ) );

   return getsysRangeMsg( lowText, TransformD( high, NULL ) );
}

xBool RangeCheckN( Get *get, double low, double high )
{
   double value;
   char   lowText[ 64 ];

   if( !get || !get->changed )
      return T;

   value = GetVarGetN( get );
   if( value >= low && value <= high )
      return T;

   snprintf( lowText, sizeof( lowText ), "%s", TransformN( low, NULL ) );

   return getsysRangeMsg( lowText, TransformN( high, NULL ) );
}

xBool ReadExit( int toggle )
{
   return Set( _SET_EXIT, toggle ) != 0;
}

ReadFormatBlock ReadFormat( ReadFormatBlock block )
{
   ReadFormatBlock old = getsysFormat;

   if( block )
      getsysFormat = block;

   return old;
}

xBool ReadInsert( int toggle )
{
   return Set( _SET_INSERT, toggle ) != 0;
}

xBool ReadKill( int toggle )
{
   xBool old = getsysCurrent.killRead;

   if( toggle != NIL )
      getsysCurrent.killRead = IIF( toggle, T, F );

   return old;
}

int ReadMenuId( void )
{
   return getsysMenuId;
}

xBool ReadModal( Get *getList[], int count, int pos, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   GetSysState saved      = getsysCurrent;
   xBool       message    = msgRow != NIL && msgLeft != NIL && msgRight != NIL;
   char       *oldMessage = NULL;

   if( getsysFormat )
      getsysFormat();

   if( !getList || count <= 0 )
   {
      SetPos( MaxRow() - 1, 0 );
      return F;
   }

   memset( &getsysCurrent, 0, sizeof( getsysCurrent ) );
   getsysUpdated     = F;
   getsysMenuId      = 0;
   pos               = IIF( pos == NIL || pos < 0 || pos > count, 0, pos );
   getsysCurrent.pos = getsysSettle( getList, count, pos, T );
   if( message )
      oldMessage = SaveScreen( msgRow, msgLeft, msgRow, msgRight );

   while( getsysCurrent.pos != 0 )
   {
      Get *get = getList[ getsysCurrent.pos - 1 ];

      getsysPostActiveGet( get );
      if( message )
         getsysMessage( getsysGetMessage( get ), msgRow, msgLeft, msgRight, msgColor );

      if( get->reader )
         get->reader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      else if( get->controlType == GET_CONTROL_TBROWSE )
         TBReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      else if( get->controlType != GET_CONTROL_NONE )
         GuiReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );
      else
         GetReader( get, getList, count, menu, msgRow, msgLeft, msgRight, msgColor );

      if( get->exitState != GE_MOUSEHIT )
         getsysCurrent.hitCode = HTNOWHERE;

      if( get->exitState != GE_MOUSEHIT && get->exitState != GE_SHORTCUT )
         getsysCurrent.entered = NULL;

      getsysCurrent.pos = getsysSettle( getList, count, getsysCurrent.pos, F );
   }

   if( message )
   {
      RestScreen( msgRow, msgLeft, msgRow, msgRight, oldMessage );
      xfree( oldMessage );
   }

   xfree( getsysCurrent.readVar );
   getsysCurrent = saved;
   SetPos( MaxRow() - 1, 0 );

   return getsysUpdated;
}

xBool ReadUpdated( int toggle )
{
   xBool old = getsysUpdated;

   if( toggle != NIL )
      getsysUpdated = IIF( toggle, T, F );

   return old;
}

const char *ReadVar( void )
{
   return IIF( getsysCurrent.readVar, getsysCurrent.readVar, "" );
}

xBool classesSetKey( int key )
{
   void       *cargo;
   SetKeyBlock block = SetKeyGet( key, &cargo );

   return block ? block( ReadVar(), cargo ) : F;
}

xBool Updated( void )
{
   return getsysUpdated;
}

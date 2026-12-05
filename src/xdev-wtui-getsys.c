/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-getsys.c
 *
 */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"

/* The place of the scoreboard: "Ins", "Invalid Date" and "Range: ..." */
#define GETSYS_SCORE_ROW 0
#define GETSYS_SCORE_COL 60

/* The state of the READ in progress; ReadModal() saves and restores it, so a READ can run inside
   a block of another */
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
   Get  *entered;  /* the Get that a click or an accelerator key chose, its preBlock already run */
   int   pos;
} GetSysState;

static GetSysState     getsysCurrent;
static ReadFormatBlock getsysFormat;
static xBool           getsysUpdated;
static int             getsysMenuId;   /* the result of the last MenuModal() of READ; kept after it */

/* ---------------------------------------------------------------------------------------------
   GetSys: the scoreboard and the message row
   --------------------------------------------------------------------------------------------- */

// The number of characters of a UTF-8 text
static int getsysLength( const char *text )
{
   int length = 0;

   for( const unsigned char *p = ( const unsigned char * )text; *p; ++p )
      length += ( *p & 0xC0 ) != 0x80;

   return length;
}

// Write text at row, col with the current color; the cursor stays where it is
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

// Wait for a key and leave it in the keyboard buffer
static void getsysWaitKey( void )
{
   int key = Inkey( 0, NIL );

   if( key != 0 )
      inkeyIns( key );
}

// Show "Ins" on the scoreboard when Set( _SET_INSERT ) is on
static void getsysShowScoreboard( void )
{
   if( Set( _SET_SCOREBOARD, NIL ) )
      getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, IIF( Set( _SET_INSERT, NIL ), "Ins", "   " ) );
}

// Show "Invalid Date" on the scoreboard until a key is pressed
static void getsysDateMsg( void )
{
   if( !Set( _SET_SCOREBOARD, NIL ) )
      return;

   getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, "Invalid Date" );
   getsysWaitKey();
   getsysWrite( GETSYS_SCORE_ROW, GETSYS_SCORE_COL, "            " );
}

// Show "Range: low - high" on the scoreboard until a key is pressed; always F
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
   start = IIF( MaxCol() - length < GETSYS_SCORE_COL, MaxCol() - length, GETSYS_SCORE_COL );
   start = IIF( start < 0, 0, start );
   getsysWrite( GETSYS_SCORE_ROW, start, text );
   getsysWaitKey();
   length = IIF( length < ( int )sizeof( blank ) - 1, length, ( int )sizeof( blank ) - 1 );
   memset( blank, ' ', ( size_t )length );
   blank[ length ] = 0;
   getsysWrite( GETSYS_SCORE_ROW, start, blank );

   return F;
}

// Show message centered on the message row in color (NULL: the current color)
static void getsysMessage( const char *message, int row, int left, int right, const char *color )
{
   int         width = right - left + 1;
   const char *text = IIF( message, message, "" );
   char       *line;
   char       *p;
   int         length = getsysLength( text );
   int         used = IIF( length < width, ( width - length ) / 2, 0 );

   if( width <= 0 )
      return;

   line = xgrab( strlen( text ) + ( size_t )width + 1 );
   p = line;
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

/* ---------------------------------------------------------------------------------------------
   GetSys: moving between the Gets
   --------------------------------------------------------------------------------------------- */

// The caption of get, with its accelerator letter; of a Get with a control the caption of the
// control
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

// The message of get for the message row; of a Get with a control the message of the control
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

// Make get the active Get of the READ: ReadVar() gives its name in upper case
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

// The next Get to read (from 1) after the Get at pos was left, from its exitState; 0 ends the
// READ; init: the first Get of the READ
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
      getsysCurrent.lastPos = pos;
      getsysCurrent.bumpTop = F;
      getsysCurrent.bumpBottom = F;
   }
   else
      exitState = getsysCurrent.lastExitState;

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
      pos = 1;
      getsysCurrent.bumpTop = T;
      exitState = GE_DOWN;
      break;

   case GE_BOTTOM:
      pos = count;
      getsysCurrent.bumpBottom = T;
      exitState = GE_UP;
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
         pos = getsysCurrent.lastPos;
         exitState = GE_DOWN;
      }
   }
   else if( pos == count + 1 )
   {
      if( !ReadExit( NIL ) && exitState != GE_ENTER && !getsysCurrent.bumpTop )
      {
         getsysCurrent.bumpBottom = T;
         pos = getsysCurrent.lastPos;
         exitState = GE_UP;
      }
      else
         pos = 0;
   }

   getsysCurrent.lastExitState = exitState;
   if( pos != 0 )
      getList[ pos - 1 ]->exitState = exitState;

   return pos;
}

// T: the screen position row, col is on a Get of the list that can be entered; nextGet is that
// Get, from 1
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

   /* GuiPreValidate() checks a Get without a control as GetPreValidate() does */
   if( getsysCurrent.nextGet != 0 && !GuiPreValidate( getList[ getsysCurrent.nextGet - 1 ] ) )
      getsysCurrent.nextGet = 0;

   if( getsysCurrent.nextGet == 0 )
      getsysCurrent.hitCode = HTNOWHERE;
   else
      getsysCurrent.entered = getList[ getsysCurrent.nextGet - 1 ];

   return getsysCurrent.nextGet != 0;
}

// The Get (from 1) whose caption (of a Get with a control: the caption of the control) has the
// accelerator letter of the Alt key, searched from the Get after the active one; 0: none, or its
// preBlock refuses
static int getsysAccelerator( Get *getList[], int count, int key )
{
   int  start;
   int  end;
   char letter;

   letter = classesAltLetter( key );
   if( !letter )
      return 0;

   start = getsysCurrent.pos + 1;
   end = count;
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
      end = getsysCurrent.pos - 1;
   }

   return 0;
}

// For MenuModal(): key is the accelerator key of a Get of the list; the active Get ends with
// GE_SHORTCUT and that Get is the next one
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

// For MenuModal(): the screen position row, col is on a Get of the list that can be entered;
// the active Get ends with GE_MOUSEHIT and that Get is the next one
xBool getsysMenuHit( Get *getList[], int count, int row, int col )
{
   if( !getList || count <= 0 || !getsysHitTest( getList, count, row, col ) )
      return F;

   if( getsysCurrent.activeGet )
      getsysCurrent.activeGet->exitState = GE_MOUSEHIT;

   return T;
}

// The menu of READ from the item position of the top bar menu, with the Gets of the list; its
// result is kept for the READ; the message of the active Get comes back on the message line
static void getsysMenu( Get *get, TopBarMenu *menu, int position, Get *getList[], int count, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   getsysMenuId = MenuModal( menu, position, msgRow, msgLeft, msgRight, msgColor, getList, count );
   if( msgRow != NIL && msgLeft != NIL && msgRight != NIL )
      getsysMessage( getsysGetMessage( get ), msgRow, msgLeft, msgRight, msgColor );
}

/* ---------------------------------------------------------------------------------------------
   GetSys: the control of a Get
   --------------------------------------------------------------------------------------------- */

// The number variable of get as a position, from 1; 0 when it is not one
static int getsysPosition( Get *get )
{
   double value = GetVarGetN( get );

   return IIF( value >= 1 && value <= INT_MAX, ( int )value, 0 );
}

// Give the control of get the input focus (T) or take it away (F)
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

// T when the control of get has nothing to choose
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

// Show the variable of get in its control: the check box is checked or not, the radio button or
// the item at that position is selected; a push button has nothing to show
static void getsysControlSelect( Get *get )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      CheckBoxSelect( get->control, GetVarGetL( get ) );
      break;

   case GET_CONTROL_LISTBOX:
      ListBoxSelect( get->control, getsysPosition( get ) );
      break;

   case GET_CONTROL_RADIOGROUP:
      RadioGroupSelect( get->control, getsysPosition( get ) );
      break;

   default:
      break;
   }
}

// Put the value of the control of get into its variable: the state of the check box or the push
// button, the position of the selected radio button or item; T when the variable changed; a
// browse has no value
static xBool getsysControlAssign( Get *get )
{
   if( get->controlType == GET_CONTROL_TBROWSE )
      return F;

   if( get->type == 'L' )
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

// Apply a click on the control of get with the hit code of its HitTest(): the check box changes,
// the push button is pushed, the radio button or the item is selected, the button of a closed
// drop-down list opens it, the scroll bar scrolls the list; F when a drop-down list stays open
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

// Close the drop-down list of get when it is open
static void getsysControlClose( Get *get )
{
   if( get->controlType == GET_CONTROL_LISTBOX && ListBoxGetDropDown( get->control ) && ListBoxGetIsOpen( get->control ) )
   {
      ListBoxClose( get->control );
      ListBoxDisplay( get->control );
   }
}

// Apply a key to the control of get: Space changes the check box, Space or Enter pushes the push
// button, Up and Down move in the radio group or the list box, a letter selects the radio button
// of that accelerator letter or the next item that starts with it, Space opens a closed drop-down
// list; the key that is left for READ, 0 when the control used it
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

// The preBlock (when) of get decides if it may be entered; then a Get without a control is drawn,
// with gui the control of a Get with one; exitState is GE_WHEN when it refuses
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
      when = F;
      get->exitState = GE_ESCAPE;
   }
   else if( !when )
      get->exitState = GE_WHEN;
   else
      get->exitState = GE_NOEXIT;

   return when;
}

// T: get may be entered; its preBlock runs (with gui as GuiPreValidate()), but not again when a
// click or an accelerator key chose the Get and its preBlock let it in then
static xBool getsysEnter( Get *get, xBool gui )
{
   if( getsysCurrent.entered == get )
   {
      getsysCurrent.entered = NULL;
      get->exitState = GE_NOEXIT;

      return T;
   }

   return getsysPreValidate( get, gui );
}

/* ---------------------------------------------------------------------------------------------
   GetSys: READ
   --------------------------------------------------------------------------------------------- */

// The active Get of the READ; get not NULL makes it the active one; the old one
Get *GetActive( Get *get )
{
   Get *old = getsysCurrent.activeGet;

   if( get )
      getsysCurrent.activeGet = get;

   return old;
}

// Apply a key to the Get that has the focus, as READ does: a key with a block of SetKey() runs
// it (GetDoSetKey()); the keys of movement set exitState, the keys of editing change the buffer,
// a character is typed; with the top bar menu, Alt + the accelerator key of its item or a click
// on its item runs MenuModal() from that item, and a shortcut key of the menu runs its item
xBool GetApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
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
      get->exitState = GE_SHORTCUT;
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

// Run the block of SetKey() (with its cargo) for a key pressed in the Get: a changed buffer goes
// into the variable first, the block gets ReadVar(), then the buffer shows the variable again;
// ReadUpdated() stays as before the block; ReadKill() in the block ends the READ; T when the
// block took the key, F lets the Get use it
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
   took = block( ReadVar(), cargo );
   getsysShowScoreboard();
   GetUpdateBuffer( get );
   getsysUpdated = saved;
   if( getsysCurrent.killRead )
      get->exitState = GE_ESCAPE;

   return took;
}

// Check the Get when it is left: a wrong date stays, a changed buffer goes into the variable,
// then the postBlock (valid) decides; T: the Get may be left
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
         valid = T;
      }
   }

   return valid;
}

// Check the Get before it is entered: the preBlock (when) decides; exitState is GE_WHEN when it
// refuses; T: the Get may be entered; a Get with a control is not drawn, GuiPreValidate() draws
// its control
xBool GetPreValidate( Get *get )
{
   return getsysPreValidate( get, F );
}

// Read one Get: preBlock, the focus, the keys until the Get is left, postBlock; the reader that
// ReadModal() uses for a Get with no reader and no control of its own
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

// Apply a key to the Get with a control, as READ does: a key with a block of SetKey(), the
// accelerator keys of the Gets and the top bar menu work as in GetApplyKey(); Space changes a
// check box, Space or Enter pushes a push button, Up and Down move in a radio group or a list
// box, a letter selects the radio button of that accelerator letter or the next item that starts
// with it, Space opens a drop-down list, a click works on the control; the other keys of movement
// set exitState; Esc shows the variable in the control again; a Get without a control goes to
// GetApplyKey()
xBool GuiApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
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
      get->exitState = GE_SHORTCUT;
      getsysCurrent.nextGet = hot;
      key = 0;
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

// Check the Get with a control when it is left: a changed value of the control goes into the
// variable, then the postBlock (valid) decides and the control shows the variable again; T: the
// Get may be left; a Get without a control goes to GetPostValidate()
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
         valid = T;
      }
   }

   return valid;
}

// Check the Get with a control before it is entered: the preBlock (when) decides, then the
// control is drawn; exitState is GE_WHEN when it refuses; T: the Get may be entered; a Get
// without a control is checked as GetPreValidate() does
xBool GuiPreValidate( Get *get )
{
   return getsysPreValidate( get, T );
}

// Read one Get with a control: preBlock, the variable shown in the control, the focus, the click
// that chose the Get, the keys until the Get is left, postBlock; the reader that ReadModal() uses
// for a Get with a control and no reader of its own; a Get without a control goes to GetReader(),
// a Get with a browse to TBReader()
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

// Apply a key that the browse did not take to the Get with a browse, as READ does: a key with a
// block of SetKey(), the accelerator keys of the Gets and the top bar menu work as in
// GetApplyKey(); Tab and Shift+Tab go to the next and the previous Get, Enter leaves the Get, Esc
// (with Set( _SET_ESCAPE ) on) and Ctrl+W end the READ; a click on the top bar menu opens it, a
// click outside the browse on another Get goes to that Get; F for a NULL Get or browse
xBool TBApplyKey( Get *get, TBrowse *browse, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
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
      get->exitState = GE_SHORTCUT;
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

// Read one Get with a browse, as READ does: preBlock, the browse highlighted with autoLite on and
// the cursor hidden, the cell of the click that chose the Get; each key goes to TBrowseApplyKey()
// and the ones it does not take to TBApplyKey(), TBR_EXIT leaves with GE_ESCAPE; postBlock, unless
// an accelerator key or a click left the Get; then autoLite and the cursor as they were; the
// reader that ReadModal() uses for a Get with a browse and no reader of its own; a Get without a
// browse goes to GuiReader()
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

   cursor = SetCursor( SC_NONE );
   browse = get->control;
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

// T when the text variable of a changed Get is between low and high; otherwise "Range" is shown
// on the scoreboard; for a postBlock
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

// T when the date variable of a changed Get is between low and high; otherwise "Range" is shown on
// the scoreboard; for a postBlock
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

// T when the number variable of a changed Get is between low and high; otherwise "Range" is shown
// on the scoreboard; for a postBlock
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

// Set( _SET_EXIT ): T lets Up and Down leave the READ at the first and the last Get; the old value
xBool ReadExit( int toggle )
{
   return Set( _SET_EXIT, toggle ) != 0;
}

// The block that ReadModal() calls before the READ (a format file of xBase); block not NULL sets
// it; the old one
ReadFormatBlock ReadFormat( ReadFormatBlock block )
{
   ReadFormatBlock old = getsysFormat;

   if( block )
      getsysFormat = block;

   return old;
}

// Set( _SET_INSERT ): the insert mode of READ; the old value
xBool ReadInsert( int toggle )
{
   return Set( _SET_INSERT, toggle ) != 0;
}

// T ends the READ in progress at the next Get; the old value
xBool ReadKill( int toggle )
{
   xBool old = getsysCurrent.killRead;

   if( toggle != NIL )
      getsysCurrent.killRead = IIF( toggle, T, F );

   return old;
}

// The id of the item that the last MenuModal() of READ gave (-1: Esc or a Get chosen in the menu);
// 0 when the menu did not run since the READ started; it stays after the READ
int ReadMenuId( void )
{
   return getsysMenuId;
}

// READ: edit the count Gets of getList, from the Get pos (from 1; 0 or NIL: the first), until the
// last one is left, Esc, PgUp, PgDn or Ctrl+W; with msgRow, msgLeft and msgRight the message of
// each Get is shown on that row; with the top bar menu (NULL: none) Alt + the accelerator key of
// its item or a click on its item runs MenuModal(), its shortcut keys run their items; a Get
// without a reader of its own is read by GetReader(), with a control by GuiReader(), with a
// browse by TBReader(); T when a variable was changed
xBool ReadModal( Get *getList[], int count, int pos, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor )
{
   GetSysState saved = getsysCurrent;
   xBool       message = msgRow != NIL && msgLeft != NIL && msgRight != NIL;
   char       *oldMessage = NULL;

   if( getsysFormat )
      getsysFormat();

   if( !getList || count <= 0 )
   {
      SetPos( MaxRow() - 1, 0 );
      return F;
   }

   memset( &getsysCurrent, 0, sizeof( getsysCurrent ) );
   getsysUpdated = F;
   getsysMenuId = 0;
   pos = IIF( pos == NIL || pos < 0 || pos > count, 0, pos );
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

      /* the hit code of a click and the preBlock already run are for the Get that the click or the
         accelerator key chose */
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

// T when a variable was changed by the last READ; toggle not NIL sets it; the old value
xBool ReadUpdated( int toggle )
{
   xBool old = getsysUpdated;

   if( toggle != NIL )
      getsysUpdated = IIF( toggle, T, F );

   return old;
}

// The name of the active Get in upper case; "" outside READ
const char *ReadVar( void )
{
   return IIF( getsysCurrent.readVar, getsysCurrent.readVar, "" );
}

// T when a variable was changed by the last READ
xBool Updated( void )
{
   return getsysUpdated;
}

#include "xdev-app-internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_CLR_SPIN "N/W"

typedef struct
{
   int *value;
   int  choice;
} RadioData;

typedef struct
{
   int *value;
   int  low;
   int  high;
   int  digits;
} SpinData;

Control *appControlNew( int kind, int row, int col, const char *label, int key, const ControlOpts *opts )
{
   Control *ctrl = appGrab( sizeof( Control ) );

   ctrl->kind    = kind;
   ctrl->row     = row;
   ctrl->col     = col;
   ctrl->height  = 1;
   ctrl->label   = appDup( IIF( label, label, "" ) );
   ctrl->width   = appLength( ctrl->label );
   ctrl->key     = key;
   ctrl->enabled = T;
   if( opts )
   {
      ctrl->action  = opts->action;
      ctrl->change  = opts->change;
      ctrl->closes  = opts->close;
      ctrl->result  = opts->result;
      ctrl->cargo   = opts->cargo;
      ctrl->enabled = !opts->disabled;
      appSet( &ctrl->color, opts->color );
   }

   return ctrl;
}

const char *appControlColor( const Control *ctrl, const char *color )
{
   return IIF( ctrl->color, ctrl->color, color );
}

void appChange( Control *ctrl )
{
   App *app = ControlGetApp( ctrl );

   if( app && ctrl->change )
      ctrl->change( app, ctrl );

   appDirty( app );
}

static void controlFit( Control *ctrl )
{
   int length = appLength( ctrl->label );

   if( ctrl->kind == CK_LABEL || ctrl->kind == CK_CUSTOM )
      ctrl->width = IIF( length, length, 1 );
   else if( ctrl->kind == CK_BUTTON )
      ctrl->width = length + 4;
   else if( ctrl->kind == CK_CHECK || ctrl->kind == CK_RADIO )
      ctrl->width = length + 2;
}

void ControlFree( Control *ctrl )
{
   if( !ctrl || ctrl->window || ctrl->menu )
      return;

   if( ctrl->release )
      ctrl->release( ctrl );

   free( ctrl->label );
   free( ctrl->color );
   free( ctrl );
}

AppAction ControlGetAction( const Control *ctrl )
{
   return IIF( ctrl, ctrl->action, NULL );
}

App *ControlGetApp( const Control *ctrl )
{
   if( ctrl && ctrl->window )
      return ctrl->window->app;

   return IIF( ctrl && ctrl->menu && ctrl->menu->window, ctrl->menu->window->app, NULL );
}

void *ControlGetCargo( const Control *ctrl )
{
   return IIF( ctrl, ctrl->cargo, NULL );
}

int ControlGetCol( const Control *ctrl )
{
   return IIF( ctrl, ctrl->col, 0 );
}

const char *ControlGetColor( const Control *ctrl )
{
   return IIF( ctrl, ctrl->color, NULL );
}

xBool ControlGetEnabled( const Control *ctrl )
{
   return IIF( ctrl, ctrl->enabled, F );
}

xBool ControlGetHasFocus( const Control *ctrl )
{
   return IIF( ctrl, ctrl->hasFocus, F );
}

int ControlGetHeight( const Control *ctrl )
{
   return IIF( ctrl, ctrl->bottom - ctrl->top + 1, 0 );
}

int ControlGetKey( const Control *ctrl )
{
   return IIF( ctrl, ctrl->key, 0 );
}

const char *ControlGetLabel( const Control *ctrl )
{
   return IIF( ctrl, ctrl->label, NULL );
}

int ControlGetLeft( const Control *ctrl )
{
   return IIF( ctrl, ctrl->left, 0 );
}

int ControlGetRow( const Control *ctrl )
{
   return IIF( ctrl, ctrl->row, 0 );
}

int ControlGetTop( const Control *ctrl )
{
   return IIF( ctrl, ctrl->top, 0 );
}

int ControlGetWidth( const Control *ctrl )
{
   return IIF( ctrl, ctrl->right - ctrl->left + 1, 0 );
}

Window *ControlGetWindow( const Control *ctrl )
{
   return IIF( ctrl, ctrl->window, NULL );
}

static void customDisplay( Control *ctrl )
{
   appOut( ctrl->top, ctrl->left, ctrl->label, ctrl->right - ctrl->left + 1, appControlColor( ctrl, APP_CLR_LABEL ) );
}

static void customClick( Control *ctrl, int row, int col, xBool twice )
{
   UNUSED( row );
   UNUSED( col );
   if( ctrl->event )
      ctrl->event( ctrl, IIF( twice, K_LDBLCLK, K_LBUTTONDOWN ) );
}

Control *ControlNew( int row, int col, const char *label, int key, const ControlOpts *opts )
{
   Control *ctrl = appControlNew( CK_CUSTOM, row, col, label, key, opts );

   controlFit( ctrl );
   ctrl->display = customDisplay;
   ctrl->click   = customClick;
   if( opts )
   {
      ctrl->display  = IIF( opts->display, opts->display, customDisplay );
      ctrl->event    = opts->event;
      ctrl->canFocus = opts->event != NULL;
      ctrl->height   = IIF( opts->height, opts->height, 1 );
      ctrl->width    = IIF( opts->width, opts->width, ctrl->width );
   }

   return ctrl;
}

void ControlRefresh( Control *ctrl )
{
   appDirty( ControlGetApp( ctrl ) );
}

xBool ControlSetAction( Control *ctrl, AppAction action )
{
   if( !ctrl )
      return F;

   ctrl->action = action;

   return T;
}

xBool ControlSetCargo( Control *ctrl, void *cargo )
{
   if( !ctrl )
      return F;

   ctrl->cargo = cargo;

   return T;
}

xBool ControlSetColor( Control *ctrl, const char *color )
{
   if( !ctrl )
      return F;

   appSet( &ctrl->color, color );
   if( ctrl->kind == CK_FIELD )
      GetSetColorSpec( ctrl->data, appControlColor( ctrl, APP_CLR_FIELD ) );
   else if( ctrl->kind == CK_BROWSE )
      TBrowseSetColorSpec( BrowseGetTBrowse( ctrl ), appControlColor( ctrl, APP_CLR_BROWSE ) );

   ControlRefresh( ctrl );

   return T;
}

xBool ControlSetEnabled( Control *ctrl, xBool enabled )
{
   if( !ctrl )
      return F;

   ctrl->enabled = enabled;
   ControlRefresh( ctrl );

   return T;
}

xBool ControlSetKey( Control *ctrl, int key )
{
   if( !ctrl )
      return F;

   ctrl->key = key;
   ControlRefresh( ctrl );

   return T;
}

xBool ControlSetLabel( Control *ctrl, const char *label )
{
   if( !ctrl )
      return F;

   appSet( &ctrl->label, IIF( label, label, "" ) );
   controlFit( ctrl );
   ControlRefresh( ctrl );

   return T;
}

static void controlRelease( Control *ctrl )
{
   free( ctrl->data );
}

static void controlCursor( Control *ctrl )
{
   SetPos( ctrl->top, ctrl->left );
   SetCursor( SC_NORMAL );
}

static void labelDisplay( Control *ctrl )
{
   appOut( ctrl->top, ctrl->left, ctrl->label, ctrl->right - ctrl->left + 1,
           IIF( ctrl->enabled, appControlColor( ctrl, APP_CLR_LABEL ), APP_CLR_OFF ) );
}

Control *LabelNew( int row, int col, const char *text, const ControlOpts *opts )
{
   Control *ctrl = appControlNew( CK_LABEL, row, col, text, 0, opts );

   controlFit( ctrl );
   ctrl->display = labelDisplay;

   return ctrl;
}

static void buttonDisplay( Control *ctrl )
{
   const char *color = appControlColor( ctrl, APP_CLR_BUTTON );

   color = IIF( !ctrl->enabled, APP_CLR_BUTTON_OFF, IIF( ctrl->hasFocus, APP_CLR_BUTTON_ON, color ) );
   appOut( ctrl->top, ctrl->left, "", ctrl->right - ctrl->left + 1, color );
   appOut( ctrl->top, ctrl->left + 2, ctrl->label, -1, color );
}

static void buttonPress( Control *ctrl )
{
   appAction( ControlGetApp( ctrl ), ctrl );
}

static void buttonClick( Control *ctrl, int row, int col, xBool twice )
{
   UNUSED( row );
   UNUSED( col );
   if( !twice )
      buttonPress( ctrl );
}

static int buttonEvent( Control *ctrl, int key )
{
   switch( key )
   {
   case K_ENTER:
   case K_SPACE:
      buttonPress( ctrl );
      return CE_HANDLED;

   case K_LEFT:
      return CE_PREV;

   case K_RIGHT:
      return CE_NEXT;

   default:
      return CE_IGNORED;
   }
}

Control *ButtonNew( int row, int col, const char *label, int key, const ControlOpts *opts )
{
   Control *ctrl = appControlNew( CK_BUTTON, row, col, label, key, opts );

   controlFit( ctrl );
   ctrl->canFocus = T;
   ctrl->display  = buttonDisplay;
   ctrl->event    = buttonEvent;
   ctrl->press    = buttonPress;
   ctrl->click    = buttonClick;

   return ctrl;
}

static void checkDisplay( Control *ctrl )
{
   const char *color = IIF( ctrl->enabled, appControlColor( ctrl, APP_CLR_LABEL ), APP_CLR_OFF );
   xBool      *value = ctrl->data;

   appOut( ctrl->top, ctrl->left, appGadget( IIF( *value, GD_CHECK_ON, GD_CHECK_OFF ) ), 2, color );
   appOut( ctrl->top, ctrl->left + 2, ctrl->label, ctrl->right - ctrl->left - 1, color );
}

static void checkPress( Control *ctrl )
{
   xBool *value = ctrl->data;

   *value = !*value;
   appChange( ctrl );
}

static void checkClick( Control *ctrl, int row, int col, xBool twice )
{
   UNUSED( row );
   UNUSED( col );
   UNUSED( twice );
   checkPress( ctrl );
}

static int checkEvent( Control *ctrl, int key )
{
   if( key != K_SPACE )
      return CE_IGNORED;

   checkPress( ctrl );

   return CE_HANDLED;
}

Control *CheckNew( int row, int col, const char *label, int key, xBool *value, const ControlOpts *opts )
{
   Control *ctrl;

   if( !value )
      return NULL;

   ctrl = appControlNew( CK_CHECK, row, col, label, key, opts );
   controlFit( ctrl );
   ctrl->data     = value;
   ctrl->canFocus = T;
   ctrl->display  = checkDisplay;
   ctrl->event    = checkEvent;
   ctrl->press    = checkPress;
   ctrl->click    = checkClick;
   ctrl->cursor   = controlCursor;

   return ctrl;
}

static void radioDisplay( Control *ctrl )
{
   const char *color = IIF( ctrl->enabled, appControlColor( ctrl, APP_CLR_LABEL ), APP_CLR_OFF );
   RadioData  *radio = ctrl->data;

   appOut( ctrl->top, ctrl->left, appGadget( IIF( *radio->value == radio->choice, GD_RADIO_ON, GD_RADIO_OFF ) ), 2, color );
   appOut( ctrl->top, ctrl->left + 2, ctrl->label, ctrl->right - ctrl->left - 1, color );
}

static void radioPress( Control *ctrl )
{
   RadioData *radio = ctrl->data;

   if( *radio->value != radio->choice )
   {
      *radio->value = radio->choice;
      appChange( ctrl );
   }
}

static void radioClick( Control *ctrl, int row, int col, xBool twice )
{
   UNUSED( row );
   UNUSED( col );
   UNUSED( twice );
   radioPress( ctrl );
}

static int radioEvent( Control *ctrl, int key )
{
   switch( key )
   {
   case K_SPACE:
      radioPress( ctrl );
      return CE_HANDLED;

   case K_LEFT:
      return CE_PREV;

   case K_RIGHT:
      return CE_NEXT;

   default:
      return CE_IGNORED;
   }
}

Control *RadioNew( int row, int col, const char *label, int key, int *value, int choice, const ControlOpts *opts )
{
   Control   *ctrl;
   RadioData *radio;

   if( !value )
      return NULL;

   ctrl = appControlNew( CK_RADIO, row, col, label, key, opts );
   controlFit( ctrl );
   radio          = appGrab( sizeof( RadioData ) );
   radio->value   = value;
   radio->choice  = choice;
   ctrl->data     = radio;
   ctrl->canFocus = T;
   ctrl->display  = radioDisplay;
   ctrl->event    = radioEvent;
   ctrl->press    = radioPress;
   ctrl->click    = radioClick;
   ctrl->cursor   = controlCursor;
   ctrl->release  = controlRelease;

   return ctrl;
}

static void spinDisplay( Control *ctrl )
{
   SpinData *spin = ctrl->data;
   char      text[ 32 ];
   int       arrow = appGadgetWidth( GD_SPIN_DOWN );

   snprintf( text, sizeof( text ), "%*d", spin->digits, *spin->value );
   appOut( ctrl->top, ctrl->left, text, spin->digits, IIF( ctrl->enabled, appControlColor( ctrl, APP_CLR_SPIN ), APP_CLR_BUTTON_OFF ) );
   appOut( ctrl->top, ctrl->left + spin->digits, appGadget( GD_SPIN_DOWN ), arrow, APP_CLR_BUTTON );
   appOut( ctrl->top, ctrl->left + spin->digits + arrow, appGadget( GD_SPIN_UP ), arrow, APP_CLR_BUTTON );
}

static void spinStep( Control *ctrl, int step )
{
   SpinData *spin = ctrl->data;
   long long sum  = ( long long )*spin->value + step;
   int       value;

   value = ( int )IIF( sum < spin->low, spin->low, IIF( sum > spin->high, spin->high, sum ) );
   if( value != *spin->value )
   {
      *spin->value = value;
      appChange( ctrl );
   }
}

static int spinEvent( Control *ctrl, int key )
{
   if( key == K_UP || key == '+' )
      spinStep( ctrl, 1 );
   else if( key == K_DOWN || key == '-' )
      spinStep( ctrl, -1 );
   else
      return CE_IGNORED;

   return CE_HANDLED;
}

static void spinClick( Control *ctrl, int row, int col, xBool twice )
{
   SpinData *spin  = ctrl->data;
   int       arrow = appGadgetWidth( GD_SPIN_DOWN );
   int       left  = ctrl->left + spin->digits;
   xBool     down  = col < left + arrow;
   xBool     held  = col >= left;

   UNUSED( row );
   UNUSED( twice );
   for( int i = 0; held; ++i )
   {
      spinStep( ctrl, IIF( down, -1, 1 ) );
      held = appGadgetHeld( ControlGetApp( ctrl ), ctrl->top, left + IIF( down, 0, arrow ), IIF( down, GD_SPIN_DOWN, GD_SPIN_UP ),
                            APP_CLR_BUTTON, i == 0 );
   }
}

static void spinCursor( Control *ctrl )
{
   SpinData *spin = ctrl->data;

   SetPos( ctrl->top, ctrl->left + spin->digits - 1 );
   SetCursor( SC_NORMAL );
}

Control *SpinNew( int row, int col, int *value, int low, int high, const ControlOpts *opts )
{
   Control  *ctrl;
   SpinData *spin;
   char      text[ 32 ];

   if( !value || low > high )
      return NULL;

   ctrl         = appControlNew( CK_SPIN, row, col, "", 0, opts );
   spin         = appGrab( sizeof( SpinData ) );
   spin->value  = value;
   spin->low    = low;
   spin->high   = high;
   spin->digits = snprintf( text, sizeof( text ), "%d", low );
   if( snprintf( text, sizeof( text ), "%d", high ) > spin->digits )
      spin->digits = ( int )strlen( text );

   ctrl->data     = spin;
   ctrl->width    = spin->digits + appGadgetWidth( GD_SPIN_DOWN ) + appGadgetWidth( GD_SPIN_UP );
   ctrl->canFocus = T;
   ctrl->display  = spinDisplay;
   ctrl->event    = spinEvent;
   ctrl->click    = spinClick;
   ctrl->cursor   = spinCursor;
   ctrl->release  = controlRelease;

   return ctrl;
}

static int fieldWidth( const char *buffer, int size, const char *picture )
{
   const char *scroll;
   int         width;

   if( !picture || !*picture )
      return size - 1;

   if( *picture == '@' )
   {
      for( scroll = picture + 1; *scroll && *scroll != ' '; ++scroll )
      {
         if( ( *scroll == 'S' || *scroll == 's' ) && ( width = atoi( scroll + 1 ) ) > 0 )
            return width;
      }
   }

   width = Len( TransformC( PadR( buffer, size - 1, NULL ), picture ) );

   return IIF( width > 0, width, size - 1 );
}

static void fieldDisplay( Control *ctrl )
{
   GetDisplay( ctrl->data );
}

static void fieldPlace( Control *ctrl )
{
   GetSetRow( ctrl->data, ctrl->top );
   GetSetCol( ctrl->data, ctrl->left );
}

static void fieldTrim( Control *ctrl )
{
   size_t length = strlen( ctrl->buffer );

   while( length > 0 && ctrl->buffer[ length - 1 ] == ' ' )
      ctrl->buffer[ --length ] = '\0';
}

static xBool fieldStore( Control *ctrl )
{
   Get  *get = ctrl->data;
   char *before;
   xBool changed;

   if( !GetGetHasFocus( get ) || !GetGetChanged( get ) )
      return F;

   before = appDup( ctrl->buffer );
   GetAssign( get );
   fieldTrim( ctrl );
   changed = strcmp( before, ctrl->buffer ) != 0;
   free( before );

   return changed;
}

static void fieldFocus( Control *ctrl, xBool on )
{
   Get *get = ctrl->data;

   if( on )
   {
      GetSetExitState( get, GE_NOEXIT );
      GetSetFocus( get );
   }
   else if( GetGetHasFocus( get ) )
   {
      xBool changed = fieldStore( ctrl );

      GetKillFocus( get );
      if( changed )
         appChange( ctrl );
   }
}

static void fieldCommit( Control *ctrl )
{
   if( fieldStore( ctrl ) )
      appChange( ctrl );
}

static void fieldCancel( Control *ctrl )
{
   Get  *get = ctrl->data;
   char *before;
   xBool changed;

   if( !GetGetHasFocus( get ) )
      return;

   before = appDup( ctrl->buffer );
   GetUndo( get );
   changed = strcmp( before, ctrl->buffer ) != 0;
   free( before );
   if( changed )
      appChange( ctrl );
}

static void fieldReload( Control *ctrl )
{
   Get *get = ctrl->data;

   if( GetGetHasFocus( get ) )
      GetUpdateBuffer( get );
}

static void fieldCursor( Control *ctrl )
{
   Get *get = ctrl->data;

   if( GetGetHasFocus( get ) )
   {
      char *screen = appKeep( ctrl );

      GetDisplay( get );
      appKeepEnd( screen );
      SetCursor( IIF( Set( _SET_INSERT, NIL ), SC_INSERT, SC_NORMAL ) );
   }
}

static void fieldClick( Control *ctrl, int row, int col, xBool twice )
{
   Get *get = ctrl->data;

   UNUSED( row );
   UNUSED( col );
   UNUSED( twice );
   if( GetGetHasFocus( get ) )
   {
      GetApplyKey( get, K_LBUTTONDOWN, NULL, 0, NULL, NIL, NIL, NIL, NULL );
      GetSetExitState( get, GE_NOEXIT );
   }
}

static xBool fieldIsKey( int key )
{
   static const int keys[] = { K_UP,  K_SH_TAB, K_DOWN, K_TAB,        K_ENTER,     K_ESC, K_PGUP, K_PGDN,   K_CTRL_W, K_CTRL_U,  K_HOME,
                               K_END, K_RIGHT,  K_LEFT, K_CTRL_RIGHT, K_CTRL_LEFT, K_BS,  K_DEL,  K_CTRL_T, K_CTRL_Y, K_CTRL_BS, K_INS };

   for( size_t i = 0; i < sizeof( keys ) / sizeof( keys[ 0 ] ); ++i )
   {
      if( keys[ i ] == key )
         return T;
   }

   return F;
}

static void fieldPaste( Get *get )
{
   const char *text = GtGetClipboard();
   char        one[ 5 ];

   for( ; text && *text; text += appBytes( text ) )
   {
      int bytes = appBytes( text );

      if( ( unsigned char )*text < 32 )
         continue;

      memcpy( one, text, ( size_t )bytes );
      one[ bytes ] = '\0';
      if( Set( _SET_INSERT, NIL ) )
         GetInsert( get, one );
      else
         GetOverStrike( get, one );
   }
}

static int fieldEvent( Control *ctrl, int key )
{
   Get *get = ctrl->data;
   int  exitState;

   if( !GetGetHasFocus( get ) )
      return CE_IGNORED;

   if( appCovered( ctrl ) )
      ControlRefresh( ctrl );

   if( key == AK_SH_INS )
   {
      fieldPaste( get );
      return CE_HANDLED;
   }

   if( key == K_ESC )
      return CE_CANCEL;

   key = IIF( key == AK_SH_DEL, K_DEL, key );
   if( !*GtKeyChar( key ) && !fieldIsKey( key ) )
      return CE_IGNORED;

   GetApplyKey( get, key, NULL, 0, NULL, NIL, NIL, NIL, NULL );
   exitState = GetGetExitState( get );
   GetSetExitState( get, GE_NOEXIT );
   switch( exitState )
   {
   case GE_UP:
      return CE_PREV;

   case GE_DOWN:
      return CE_NEXT;

   case GE_ENTER:
      return CE_ENTER;

   case GE_WRITE:
      return CE_WRITE;

   case GE_ESCAPE:
      return CE_CANCEL;

   default:
      return CE_HANDLED;
   }
}

static void fieldRelease( Control *ctrl )
{
   GetFree( ctrl->data );
}

Control *FieldNew( int row, int col, char *buffer, int size, const char *picture, const ControlOpts *opts )
{
   GetInstance instance = { 0 };
   Control    *ctrl;

   if( !buffer || size < 2 )
      return NULL;

   ctrl               = appControlNew( CK_FIELD, row, col, "", 0, opts );
   instance.picture   = picture;
   instance.colorSpec = appControlColor( ctrl, APP_CLR_FIELD );
   ctrl->data         = GetNewC( row, col, buffer, size, "field", &instance );
   ctrl->buffer       = buffer;
   ctrl->width        = fieldWidth( buffer, size, picture );
   ctrl->canFocus     = T;
   ctrl->display      = fieldDisplay;
   ctrl->event        = fieldEvent;
   ctrl->focus        = fieldFocus;
   ctrl->cursor       = fieldCursor;
   ctrl->commit       = fieldCommit;
   ctrl->cancel       = fieldCancel;
   ctrl->reload       = fieldReload;
   ctrl->place        = fieldPlace;
   ctrl->click        = fieldClick;
   ctrl->release      = fieldRelease;

   return ctrl;
}

struct Get *FieldGetGet( const Control *field )
{
   return IIF( field && field->kind == CK_FIELD, field->data, NULL );
}

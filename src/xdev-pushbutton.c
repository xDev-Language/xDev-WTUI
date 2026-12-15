#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-pushbutton.h"

#define PUSHBUTTON_COLOR "W/N,N/W,W+/N,W+/N"
#define PUSHBUTTON_STYLE "<>"

static const int pushbuttonParts[ 4 ] = { 5, 2, 2, 4 };

struct PushButton
{
   int             row;
   int             col;
   char           *caption;
   char           *colorSpec;
   char           *message;
   char           *style;
   xBool           buffer;
   xBool           hasFocus;
   xBool           typeOut;
   PushButtonBlock fBlock;
   PushButtonBlock sBlock;
   void           *cargo;
   int             cursor;
};

static xBool pushbuttonStyleValid( const char *style )
{
   int length = classesLength( style );

   return IIF( length == 0 || length == 2 || length == 8, T, F );
}

void PushButtonFree( PushButton *pushButton )
{
   if( !pushButton )
      return;

   xfree( pushButton->caption );
   xfree( pushButton->colorSpec );
   xfree( pushButton->message );
   xfree( pushButton->style );
   xfree( pushButton );
}

PushButton *PushButtonNew( int row, int col, const char *caption, const PushButtonInstance *instance )
{
   static const PushButtonInstance standard;
   PushButton                     *pushButton;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   pushButton          = xgrabz( sizeof( PushButton ) );
   pushButton->row     = row;
   pushButton->col     = col;
   pushButton->caption = xstrdup( IIF( caption, caption, "" ) );
   pushButton->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   pushButton->style   = xstrdup( IIF( instance->style && pushbuttonStyleValid( instance->style ), instance->style, PUSHBUTTON_STYLE ) );
   pushButton->colorSpec =
      IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( PUSHBUTTON_COLOR, pushbuttonParts, 4 ) );
   pushButton->fBlock = instance->fBlock;
   pushButton->sBlock = instance->sBlock;
   pushButton->cargo  = instance->cargo;

   return pushButton;
}

xBool PushButtonGetBuffer( const PushButton *pushButton )
{
   return pushButton ? pushButton->buffer : F;
}

const char *PushButtonGetCaption( const PushButton *pushButton )
{
   return pushButton ? pushButton->caption : NULL;
}

void *PushButtonGetCargo( const PushButton *pushButton )
{
   return pushButton ? pushButton->cargo : NULL;
}

int PushButtonGetCol( const PushButton *pushButton )
{
   return pushButton ? pushButton->col : 0;
}

const char *PushButtonGetColorSpec( const PushButton *pushButton )
{
   return pushButton ? pushButton->colorSpec : NULL;
}

PushButtonBlock PushButtonGetFBlock( const PushButton *pushButton )
{
   return pushButton ? pushButton->fBlock : NULL;
}

xBool PushButtonGetHasFocus( const PushButton *pushButton )
{
   return pushButton ? pushButton->hasFocus : F;
}

const char *PushButtonGetMessage( const PushButton *pushButton )
{
   return pushButton ? pushButton->message : NULL;
}

int PushButtonGetRow( const PushButton *pushButton )
{
   return pushButton ? pushButton->row : 0;
}

PushButtonBlock PushButtonGetSBlock( const PushButton *pushButton )
{
   return pushButton ? pushButton->sBlock : NULL;
}

const char *PushButtonGetStyle( const PushButton *pushButton )
{
   return pushButton ? pushButton->style : NULL;
}

xBool PushButtonGetTypeOut( const PushButton *pushButton )
{
   ( void )pushButton;

   return F;
}

xBool PushButtonSetCaption( PushButton *pushButton, const char *caption )
{
   if( !pushButton )
      return F;

   classesText( &pushButton->caption, caption, "" );

   return T;
}

xBool PushButtonSetCargo( PushButton *pushButton, void *cargo )
{
   if( !pushButton )
      return F;

   pushButton->cargo = cargo;

   return T;
}

xBool PushButtonSetCol( PushButton *pushButton, int col )
{
   if( !pushButton )
      return F;

   pushButton->col = col;

   return T;
}

xBool PushButtonSetColorSpec( PushButton *pushButton, const char *colorSpec )
{
   if( !pushButton )
      return F;

   if( colorSpec )
      classesText( &pushButton->colorSpec, colorSpec, NULL );
   else
   {
      xfree( pushButton->colorSpec );
      pushButton->colorSpec = classesDefaultColor( PUSHBUTTON_COLOR, pushbuttonParts, 4 );
   }

   return T;
}

xBool PushButtonSetFBlock( PushButton *pushButton, PushButtonBlock fBlock )
{
   if( !pushButton )
      return F;

   pushButton->fBlock = fBlock;

   return T;
}

xBool PushButtonSetMessage( PushButton *pushButton, const char *message )
{
   if( !pushButton )
      return F;

   classesText( &pushButton->message, message, "" );

   return T;
}

xBool PushButtonSetRow( PushButton *pushButton, int row )
{
   if( !pushButton )
      return F;

   pushButton->row = row;

   return T;
}

xBool PushButtonSetSBlock( PushButton *pushButton, PushButtonBlock sBlock )
{
   if( !pushButton )
      return F;

   pushButton->sBlock = sBlock;

   return T;
}

xBool PushButtonSetStyle( PushButton *pushButton, const char *style )
{
   if( !pushButton || ( style && !pushbuttonStyleValid( style ) ) )
      return F;

   classesText( &pushButton->style, style, PUSHBUTTON_STYLE );

   return T;
}

static int pushbuttonWidth( const PushButton *pushButton )
{
   return classesCaptionLength( pushButton->caption ) + IIF( *pushButton->style, 2, 0 );
}

static void pushbuttonWaitRelease( int key )
{
   double wait = 0.4;
   int    next;

   if( key == K_SPACE )
   {
      while( ( next = Inkey( wait, INKEY_KEYBOARD ) ) == K_SPACE )
         wait = 0.1;

      if( next != 0 )
         inkeyIns( next );
   }
   else if( key == K_LBUTTONDOWN || key == K_LDBLCLK )
   {
      while( MLeftDown() )
      {
         next = Inkey( 0.05, INKEY_ALL );
         if( next == K_LBUTTONUP )
            break;

         if( next != 0 && ( next < K_MOUSEMOVE || next > K_MWBACKWARD ) )
         {
            inkeyIns( next );
            break;
         }
      }
   }
}

xBool PushButtonDisplay( PushButton *pushButton )
{
   char color[ CLRSTR_LEN ];
   char accel[ CLRSTR_LEN ];
   char left[ 5 ];
   char right[ 5 ];
   int  styleLength;
   int  width;
   int  row;
   int  col;

   if( !pushButton )
      return F;

   classesColor( pushButton->colorSpec, IIF( pushButton->buffer, 3, IIF( pushButton->hasFocus, 2, 1 ) ), color, sizeof( color ) );
   classesColor( pushButton->colorSpec, 4, accel, sizeof( accel ) );
   styleLength = classesLength( pushButton->style );
   width       = pushbuttonWidth( pushButton );
   row         = pushButton->row;
   col         = pushButton->col;

   DispBegin();
   if( styleLength == 2 )
   {
      classesCharAt( pushButton->style, 0, left );
      classesCharAt( pushButton->style, 1, right );
      classesWrite( row, col, left, color );
      classesWrite( row, col + width - 1, right, color );
      ++col;
   }
   else if( styleLength == 8 )
   {
      DispBox( row, col, row + 2, col + width - 1, pushButton->style, color );
      ++row;
      ++col;
   }

   if( *pushButton->caption )
      classesDrawCaption( row, col, pushButton->caption, color, accel );

   SetPos( row, col );
   DispEnd();

   return T;
}

int PushButtonHitTest( PushButton *pushButton, int row, int col )
{
   int width;
   int bottom;
   int right;

   if( !pushButton )
      return HTNOWHERE;

   width  = pushbuttonWidth( pushButton );
   right  = pushButton->col + width - 1;
   bottom = pushButton->row + IIF( classesLength( pushButton->style ) == 8, 2, 0 );
   if( width == 0 || row < pushButton->row || row > bottom || col < pushButton->col || col > right )
      return HTNOWHERE;

   if( bottom > pushButton->row )
   {
      int hit = classesFrameHit( pushButton->row, pushButton->col, bottom, right, row, col );

      if( hit != HTNOWHERE )
         return hit;
   }

   return HTCLIENT;
}

xBool PushButtonKillFocus( PushButton *pushButton )
{
   if( !pushButton )
      return F;

   if( !pushButton->hasFocus )
      return T;

   pushButton->hasFocus = F;
   if( pushButton->fBlock )
      pushButton->fBlock( pushButton );

   PushButtonDisplay( pushButton );
   SetCursor( pushButton->cursor );

   return T;
}

xBool PushButtonSelect( PushButton *pushButton, int key )
{
   if( !pushButton )
      return F;

   if( !pushButton->hasFocus )
      return T;

   pushButton->buffer = T;
   PushButtonDisplay( pushButton );
   if( key != NIL )
      pushbuttonWaitRelease( key );

   if( pushButton->sBlock )
      pushButton->sBlock( pushButton );

   pushButton->buffer = F;
   PushButtonDisplay( pushButton );

   return T;
}

xBool PushButtonSetFocus( PushButton *pushButton )
{
   if( !pushButton )
      return F;

   if( pushButton->hasFocus )
      return T;

   pushButton->cursor   = SetCursor( SC_NONE );
   pushButton->hasFocus = T;
   PushButtonDisplay( pushButton );
   if( pushButton->fBlock )
      pushButton->fBlock( pushButton );

   return T;
}

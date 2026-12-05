/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-pushbutton.c
 *
 */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-inkey.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected, enhanced, enhanced, background), and the style */
#define PUSHBUTTON_COLOR "W/N,N/W,W+/N,W+/N"
#define PUSHBUTTON_STYLE "<>"

static const int pushbuttonParts[ 4 ] = { 5, 2, 2, 4 };

/* ---------------------------------------------------------------------------------------------
   PushButton: creating and freeing
   --------------------------------------------------------------------------------------------- */

// T when the style has 0, 2 or 8 characters
static xBool pushbuttonStyleValid( const char *style )
{
   int length = classesLength( style );

   return IIF( length == 0 || length == 2 || length == 8, T, F );
}

// Release a PushButton object and its texts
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

// Create a new PushButton object at row, col with the caption; instance NULL, or its NULL texts
// and blocks, keep the defaults (the caption between "<" and ">"; a style not of 0, 2 or 8
// characters gives the default style); NULL when row or col is NIL
PushButton *PushButtonNew( int row, int col, const char *caption, const PushButtonInstance *instance )
{
   static const PushButtonInstance standard;
   PushButton                     *pushButton;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   pushButton = xgrabz( sizeof( PushButton ) );
   pushButton->row = row;
   pushButton->col = col;
   pushButton->caption = xstrdup( IIF( caption, caption, "" ) );
   pushButton->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   pushButton->style = xstrdup( IIF( instance->style && pushbuttonStyleValid( instance->style ), instance->style, PUSHBUTTON_STYLE ) );
   pushButton->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( PUSHBUTTON_COLOR, pushbuttonParts, 4 ) );
   pushButton->fBlock = instance->fBlock;
   pushButton->sBlock = instance->sBlock;
   pushButton->cargo = instance->cargo;

   return pushButton;
}

/* ---------------------------------------------------------------------------------------------
   PushButton: instance variables
   --------------------------------------------------------------------------------------------- */

// T while the push button is being pushed
xBool PushButtonGetBuffer( const PushButton *pushButton )
{
   return pushButton ? pushButton->buffer : F;
}

// The caption of the push button; '&' marks the accelerator key
const char *PushButtonGetCaption( const PushButton *pushButton )
{
   return pushButton ? pushButton->caption : NULL;
}

// The cargo of the push button, a slot of the program
void *PushButtonGetCargo( const PushButton *pushButton )
{
   return pushButton ? pushButton->cargo : NULL;
}

// The screen column of the push button; 0 with no push button
int PushButtonGetCol( const PushButton *pushButton )
{
   return pushButton ? pushButton->col : 0;
}

// The colors of the push button: unselected, enhanced, pushed, accelerator
const char *PushButtonGetColorSpec( const PushButton *pushButton )
{
   return pushButton ? pushButton->colorSpec : NULL;
}

// The block called when the push button gets or loses the input focus
PushButtonBlock PushButtonGetFBlock( const PushButton *pushButton )
{
   return pushButton ? pushButton->fBlock : NULL;
}

// T when the push button has the input focus
xBool PushButtonGetHasFocus( const PushButton *pushButton )
{
   return pushButton ? pushButton->hasFocus : F;
}

// The text shown on the message row of READ while the push button has the focus
const char *PushButtonGetMessage( const PushButton *pushButton )
{
   return pushButton ? pushButton->message : NULL;
}

// The screen row of the push button; 0 with no push button
int PushButtonGetRow( const PushButton *pushButton )
{
   return pushButton ? pushButton->row : 0;
}

// The block called when the push button is pushed
PushButtonBlock PushButtonGetSBlock( const PushButton *pushButton )
{
   return pushButton ? pushButton->sBlock : NULL;
}

// The delimiters of the push button: "" none, 2 characters left and right, 8 characters a box
const char *PushButtonGetStyle( const PushButton *pushButton )
{
   return pushButton ? pushButton->style : NULL;
}

// Always F; kept for the READ, as in xBase
xBool PushButtonGetTypeOut( const PushButton *pushButton )
{
   ( void )pushButton;

   return F;
}

// Set the caption; NULL: ""
xBool PushButtonSetCaption( PushButton *pushButton, const char *caption )
{
   if( !pushButton )
      return F;

   classesText( &pushButton->caption, caption, "" );

   return T;
}

// Set the cargo of the push button
xBool PushButtonSetCargo( PushButton *pushButton, void *cargo )
{
   if( !pushButton )
      return F;

   pushButton->cargo = cargo;

   return T;
}

// Set the screen column of the push button
xBool PushButtonSetCol( PushButton *pushButton, int col )
{
   if( !pushButton )
      return F;

   pushButton->col = col;

   return T;
}

// Set the colors of the push button; NULL: the default from SetColor()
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

// Set the block called when the push button gets or loses the input focus; NULL: none
xBool PushButtonSetFBlock( PushButton *pushButton, PushButtonBlock fBlock )
{
   if( !pushButton )
      return F;

   pushButton->fBlock = fBlock;

   return T;
}

// Set the text of the message row; NULL: ""
xBool PushButtonSetMessage( PushButton *pushButton, const char *message )
{
   if( !pushButton )
      return F;

   classesText( &pushButton->message, message, "" );

   return T;
}

// Set the screen row of the push button
xBool PushButtonSetRow( PushButton *pushButton, int row )
{
   if( !pushButton )
      return F;

   pushButton->row = row;

   return T;
}

// Set the block called when the push button is pushed; NULL: none
xBool PushButtonSetSBlock( PushButton *pushButton, PushButtonBlock sBlock )
{
   if( !pushButton )
      return F;

   pushButton->sBlock = sBlock;

   return T;
}

// Set the delimiters: "" none, 2 characters left and right, 8 characters a box of 3 rows (the
// characters of B_SINGLE, B_DOUBLE...); NULL: "<>"; F when the style has another length
xBool PushButtonSetStyle( PushButton *pushButton, const char *style )
{
   if( !pushButton || ( style && !pushbuttonStyleValid( style ) ) )
      return F;

   classesText( &pushButton->style, style, PUSHBUTTON_STYLE );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   PushButton: methods
   --------------------------------------------------------------------------------------------- */

// The width of the push button: the caption without '&', with the delimiters or the box
static int pushbuttonWidth( const PushButton *pushButton )
{
   return classesCaptionLength( pushButton->caption ) + IIF( *pushButton->style, 2, 0 );
}

// Wait until the key that pushed the button is released: a held Space key repeats, so the repeats
// are swallowed until no Space comes for a moment; the left mouse button is waited for until it
// goes up. Another key stops the wait and stays in the keyboard buffer.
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

// Draw the push button: in the pushed color while it is pushed, otherwise in the enhanced color
// with the focus or the unselected one without; a style of 2 characters puts the delimiters
// around the caption, a style of 8 characters a box of 3 rows; the accelerator letter is in its
// own color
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
   width = pushbuttonWidth( pushButton );
   row = pushButton->row;
   col = pushButton->col;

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

// Where the screen position row, col is on the push button: with a box the border gives
// HTTOPLEFT, HTTOP... HTLEFT, the rest HTCLIENT; otherwise HTNOWHERE
int PushButtonHitTest( PushButton *pushButton, int row, int col )
{
   int width;
   int bottom;
   int right;

   if( !pushButton )
      return HTNOWHERE;

   width = pushbuttonWidth( pushButton );
   right = pushButton->col + width - 1;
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

// Take the input focus away: fBlock is called, the push button is drawn and the cursor shape comes
// back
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

// Push the button, only with the input focus: buffer is T and the button is drawn pushed; with a
// key (not NIL) the button waits until that key is released; then sBlock is called, buffer is F
// and the button is drawn again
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

// Give the input focus: the cursor is hidden, the push button is drawn in the enhanced color and
// fBlock is called
xBool PushButtonSetFocus( PushButton *pushButton )
{
   if( !pushButton )
      return F;

   if( pushButton->hasFocus )
      return T;

   pushButton->cursor = SetCursor( SC_NONE );
   pushButton->hasFocus = T;
   PushButtonDisplay( pushButton );
   if( pushButton->fBlock )
      pushButton->fBlock( pushButton );

   return T;
}

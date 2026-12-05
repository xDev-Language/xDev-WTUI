/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-radiobutto.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected, unselected, enhanced, enhanced, standard, standard, background), and the
   style */
#define RADIOBUTTO_COLOR "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N"
#define RADIOBUTTO_STYLE "(* )"

static const int radiobuttoParts[ 7 ] = { 5, 5, 2, 2, 1, 1, 4 };

/* ---------------------------------------------------------------------------------------------
   RadioButto: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a RadioButto object and its texts
void RadioButtoFree( RadioButto *radioButto )
{
   if( !radioButto )
      return;

   xfree( radioButto->caption );
   xfree( radioButto->colorSpec );
   xfree( radioButto->style );
   xfree( radioButto );
}

// Create a new RadioButto object at row, col, unselected; the caption goes right of the button;
// instance NULL, or its NULL texts and blocks, keep the defaults (a style not of 4 characters
// gives the default style); NULL when row or col is NIL
RadioButto *RadioButtoNew( int row, int col, const char *caption, const RadioButtoInstance *instance )
{
   static const RadioButtoInstance standard;
   RadioButto                     *radioButto;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   radioButto = xgrabz( sizeof( RadioButto ) );
   radioButto->row = row;
   radioButto->col = col;
   radioButto->caption = xstrdup( IIF( caption, caption, "" ) );
   radioButto->capRow = row;
   radioButto->capCol = col + 3 + 1;
   radioButto->style = xstrdup( IIF( instance->style && classesLength( instance->style ) == 4, instance->style, RADIOBUTTO_STYLE ) );
   radioButto->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( RADIOBUTTO_COLOR, radiobuttoParts, 7 ) );
   radioButto->fBlock = instance->fBlock;
   radioButto->sBlock = instance->sBlock;
   radioButto->cargo = instance->cargo;

   return radioButto;
}

/* ---------------------------------------------------------------------------------------------
   RadioButto: instance variables
   --------------------------------------------------------------------------------------------- */

// T when the radio button is selected
xBool RadioButtoGetBuffer( const RadioButto *radioButto )
{
   return radioButto ? radioButto->buffer : F;
}

// The screen column of the caption; 0 with no radio button
int RadioButtoGetCapCol( const RadioButto *radioButto )
{
   return radioButto ? radioButto->capCol : 0;
}

// The screen row of the caption; 0 with no radio button
int RadioButtoGetCapRow( const RadioButto *radioButto )
{
   return radioButto ? radioButto->capRow : 0;
}

// The caption of the radio button; '&' marks the accelerator key
const char *RadioButtoGetCaption( const RadioButto *radioButto )
{
   return radioButto ? radioButto->caption : NULL;
}

// The cargo of the radio button, a slot of the program
void *RadioButtoGetCargo( const RadioButto *radioButto )
{
   return radioButto ? radioButto->cargo : NULL;
}

// The screen column of the button; 0 with no radio button
int RadioButtoGetCol( const RadioButto *radioButto )
{
   return radioButto ? radioButto->col : 0;
}

// The colors of the radio button: unselected, selected, unselected with focus, selected with
// focus, caption, accelerator, accelerator with focus
const char *RadioButtoGetColorSpec( const RadioButto *radioButto )
{
   return radioButto ? radioButto->colorSpec : NULL;
}

// The block called when the radio button gets or loses the input focus
RadioButtoBlock RadioButtoGetFBlock( const RadioButto *radioButto )
{
   return radioButto ? radioButto->fBlock : NULL;
}

// T when the radio button has the input focus
xBool RadioButtoGetHasFocus( const RadioButto *radioButto )
{
   return radioButto ? radioButto->hasFocus : F;
}

// The screen row of the button; 0 with no radio button
int RadioButtoGetRow( const RadioButto *radioButto )
{
   return radioButto ? radioButto->row : 0;
}

// The block called when the state of the radio button changes
RadioButtoBlock RadioButtoGetSBlock( const RadioButto *radioButto )
{
   return radioButto ? radioButto->sBlock : NULL;
}

// The four characters of the button: left delimiter, selected, unselected, right delimiter
const char *RadioButtoGetStyle( const RadioButto *radioButto )
{
   return radioButto ? radioButto->style : NULL;
}

// Set the screen column of the caption
xBool RadioButtoSetCapCol( RadioButto *radioButto, int capCol )
{
   if( !radioButto )
      return F;

   radioButto->capCol = capCol;

   return T;
}

// Set the screen row of the caption
xBool RadioButtoSetCapRow( RadioButto *radioButto, int capRow )
{
   if( !radioButto )
      return F;

   radioButto->capRow = capRow;

   return T;
}

// Set the caption; NULL: ""
xBool RadioButtoSetCaption( RadioButto *radioButto, const char *caption )
{
   if( !radioButto )
      return F;

   classesText( &radioButto->caption, caption, "" );

   return T;
}

// Set the cargo of the radio button
xBool RadioButtoSetCargo( RadioButto *radioButto, void *cargo )
{
   if( !radioButto )
      return F;

   radioButto->cargo = cargo;

   return T;
}

// Set the screen column of the button
xBool RadioButtoSetCol( RadioButto *radioButto, int col )
{
   if( !radioButto )
      return F;

   radioButto->col = col;

   return T;
}

// Set the colors of the radio button; NULL: the default from SetColor()
xBool RadioButtoSetColorSpec( RadioButto *radioButto, const char *colorSpec )
{
   if( !radioButto )
      return F;

   if( colorSpec )
      classesText( &radioButto->colorSpec, colorSpec, NULL );
   else
   {
      xfree( radioButto->colorSpec );
      radioButto->colorSpec = classesDefaultColor( RADIOBUTTO_COLOR, radiobuttoParts, 7 );
   }

   return T;
}

// Set the block called when the radio button gets or loses the input focus; NULL: none
xBool RadioButtoSetFBlock( RadioButto *radioButto, RadioButtoBlock fBlock )
{
   if( !radioButto )
      return F;

   radioButto->fBlock = fBlock;

   return T;
}

// Set the screen row of the button
xBool RadioButtoSetRow( RadioButto *radioButto, int row )
{
   if( !radioButto )
      return F;

   radioButto->row = row;

   return T;
}

// Set the block called when the state of the radio button changes; NULL: none
xBool RadioButtoSetSBlock( RadioButto *radioButto, RadioButtoBlock sBlock )
{
   if( !radioButto )
      return F;

   radioButto->sBlock = sBlock;

   return T;
}

// Set the four characters of the button; NULL: "(* )"; F when the style does not have four
// characters
xBool RadioButtoSetStyle( RadioButto *radioButto, const char *style )
{
   if( !radioButto || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &radioButto->style, style, RADIOBUTTO_STYLE );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   RadioButto: methods
   --------------------------------------------------------------------------------------------- */

// Draw the radio button: the delimiters and the mark in color 1 to 4 by the state and the focus,
// then the caption in color 5 with its accelerator letter in color 6, or 7 with the focus
xBool RadioButtoDisplay( RadioButto *radioButto )
{
   char text[ 16 ];
   char mark[ 5 ];
   char color[ CLRSTR_LEN ];
   char accel[ CLRSTR_LEN ];

   if( !radioButto )
      return F;

   classesCharAt( radioButto->style, 0, text );
   classesCharAt( radioButto->style, IIF( radioButto->buffer, 1, 2 ), mark );
   strcat( text, mark );
   classesCharAt( radioButto->style, 3, mark );
   strcat( text, mark );

   DispBegin();
   classesWrite( radioButto->row, radioButto->col, text,
                 classesColor( radioButto->colorSpec, 1 + IIF( radioButto->buffer, 1, 0 ) + IIF( radioButto->hasFocus, 2, 0 ), color, sizeof( color ) ) );
   if( *radioButto->caption )
      classesDrawCaption( radioButto->capRow, radioButto->capCol, radioButto->caption,
                          classesColor( radioButto->colorSpec, 5, color, sizeof( color ) ),
                          classesColor( radioButto->colorSpec, IIF( radioButto->hasFocus, 7, 6 ), accel, sizeof( accel ) ) );

   SetPos( radioButto->row, radioButto->col + 1 );
   DispEnd();

   return T;
}

// Where the screen position row, col is on the radio button: HTCLIENT on the button, HTCAPTION
// on the caption, otherwise HTNOWHERE
int RadioButtoHitTest( RadioButto *radioButto, int row, int col )
{
   if( !radioButto )
      return HTNOWHERE;

   if( row == radioButto->row && col >= radioButto->col && col < radioButto->col + 3 )
      return HTCLIENT;

   if( classesCaptionHit( radioButto->caption, radioButto->capRow, radioButto->capCol, row, col ) )
      return HTCAPTION;

   return HTNOWHERE;
}

// T when the key is the accelerator letter of the caption, upper or lower case
xBool RadioButtoIsAccel( RadioButto *radioButto, int key )
{
   return radioButto ? classesIsAccel( radioButto->caption, key ) : F;
}

// Take the input focus away: fBlock is called and the radio button is drawn
xBool RadioButtoKillFocus( RadioButto *radioButto )
{
   if( !radioButto )
      return F;

   if( !radioButto->hasFocus )
      return T;

   radioButto->hasFocus = F;
   if( radioButto->fBlock )
      radioButto->fBlock( radioButto );

   RadioButtoDisplay( radioButto );

   return T;
}

// Select (T) or unselect (F) the radio button, or change its state with NIL; when the state
// changes, sBlock is called; the button is not drawn, the RadioGroup draws it
xBool RadioButtoSelect( RadioButto *radioButto, int newState )
{
   xBool old;

   if( !radioButto )
      return F;

   old = radioButto->buffer;
   radioButto->buffer = IIF( newState == NIL, !radioButto->buffer, newState != F );
   if( old != radioButto->buffer && radioButto->sBlock )
      radioButto->sBlock( radioButto );

   return T;
}

// Give the input focus: the radio button is drawn with the focus colors and fBlock is called
xBool RadioButtoSetFocus( RadioButto *radioButto )
{
   if( !radioButto )
      return F;

   if( radioButto->hasFocus )
      return T;

   radioButto->hasFocus = T;
   RadioButtoDisplay( radioButto );
   if( radioButto->fBlock )
      radioButto->fBlock( radioButto );

   return T;
}

/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-checkbox.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (unselected, enhanced, standard, background), and the style */
#define CHECKBOX_COLOR "W/N,W+/N,W/N,W+/N"
#define CHECKBOX_STYLE "[√ ]"

static const int checkboxParts[ 4 ] = { 5, 2, 1, 4 };

/* ---------------------------------------------------------------------------------------------
   CheckBox: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a CheckBox object and its texts
void CheckBoxFree( CheckBox *checkBox )
{
   if( !checkBox )
      return;

   xfree( checkBox->caption );
   xfree( checkBox->colorSpec );
   xfree( checkBox->message );
   xfree( checkBox->style );
   xfree( checkBox );
}

// Create a new CheckBox object at row, col; the caption goes right of the box; instance NULL, or
// its NULL texts and blocks and F, keep the defaults (unchecked; a style not of 4 characters gives
// the default style); NULL when row or col is NIL
CheckBox *CheckBoxNew( int row, int col, const char *caption, const CheckBoxInstance *instance )
{
   static const CheckBoxInstance standard;
   CheckBox                     *checkBox;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   checkBox = xgrabz( sizeof( CheckBox ) );
   checkBox->row = row;
   checkBox->col = col;
   checkBox->caption = xstrdup( IIF( caption, caption, "" ) );
   checkBox->capRow = row;
   checkBox->capCol = col + 3 + 1;
   checkBox->buffer = IIF( instance->buffer, T, F );
   checkBox->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   checkBox->style = xstrdup( IIF( instance->style && classesLength( instance->style ) == 4, instance->style, CHECKBOX_STYLE ) );
   checkBox->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( CHECKBOX_COLOR, checkboxParts, 4 ) );
   checkBox->fBlock = instance->fBlock;
   checkBox->sBlock = instance->sBlock;
   checkBox->cargo = instance->cargo;

   return checkBox;
}

/* ---------------------------------------------------------------------------------------------
   CheckBox: instance variables
   --------------------------------------------------------------------------------------------- */

// T when the check box is checked
xBool CheckBoxGetBuffer( const CheckBox *checkBox )
{
   return checkBox ? checkBox->buffer : F;
}

// The screen column of the caption; 0 with no check box
int CheckBoxGetCapCol( const CheckBox *checkBox )
{
   return checkBox ? checkBox->capCol : 0;
}

// The screen row of the caption; 0 with no check box
int CheckBoxGetCapRow( const CheckBox *checkBox )
{
   return checkBox ? checkBox->capRow : 0;
}

// The caption of the check box; '&' marks the accelerator key
const char *CheckBoxGetCaption( const CheckBox *checkBox )
{
   return checkBox ? checkBox->caption : NULL;
}

// The cargo of the check box, a slot of the program
void *CheckBoxGetCargo( const CheckBox *checkBox )
{
   return checkBox ? checkBox->cargo : NULL;
}

// The screen column of the box; 0 with no check box
int CheckBoxGetCol( const CheckBox *checkBox )
{
   return checkBox ? checkBox->col : 0;
}

// The colors of the check box: unselected, enhanced, caption, accelerator
const char *CheckBoxGetColorSpec( const CheckBox *checkBox )
{
   return checkBox ? checkBox->colorSpec : NULL;
}

// The block called when the check box gets or loses the input focus
CheckBoxBlock CheckBoxGetFBlock( const CheckBox *checkBox )
{
   return checkBox ? checkBox->fBlock : NULL;
}

// T when the check box has the input focus
xBool CheckBoxGetHasFocus( const CheckBox *checkBox )
{
   return checkBox ? checkBox->hasFocus : F;
}

// The text shown on the message row of READ while the check box has the focus
const char *CheckBoxGetMessage( const CheckBox *checkBox )
{
   return checkBox ? checkBox->message : NULL;
}

// The screen row of the box; 0 with no check box
int CheckBoxGetRow( const CheckBox *checkBox )
{
   return checkBox ? checkBox->row : 0;
}

// The block called when the state of the check box changes
CheckBoxBlock CheckBoxGetSBlock( const CheckBox *checkBox )
{
   return checkBox ? checkBox->sBlock : NULL;
}

// The four characters of the box: left delimiter, checked, unchecked, right delimiter
const char *CheckBoxGetStyle( const CheckBox *checkBox )
{
   return checkBox ? checkBox->style : NULL;
}

// Always F; kept for the READ, as in xBase
xBool CheckBoxGetTypeOut( const CheckBox *checkBox )
{
   ( void )checkBox;

   return F;
}

// Set the screen column of the caption
xBool CheckBoxSetCapCol( CheckBox *checkBox, int capCol )
{
   if( !checkBox )
      return F;

   checkBox->capCol = capCol;

   return T;
}

// Set the screen row of the caption
xBool CheckBoxSetCapRow( CheckBox *checkBox, int capRow )
{
   if( !checkBox )
      return F;

   checkBox->capRow = capRow;

   return T;
}

// Set the caption; NULL: ""
xBool CheckBoxSetCaption( CheckBox *checkBox, const char *caption )
{
   if( !checkBox )
      return F;

   classesText( &checkBox->caption, caption, "" );

   return T;
}

// Set the cargo of the check box
xBool CheckBoxSetCargo( CheckBox *checkBox, void *cargo )
{
   if( !checkBox )
      return F;

   checkBox->cargo = cargo;

   return T;
}

// Set the screen column of the box
xBool CheckBoxSetCol( CheckBox *checkBox, int col )
{
   if( !checkBox )
      return F;

   checkBox->col = col;

   return T;
}

// Set the colors of the check box; NULL: the default from SetColor()
xBool CheckBoxSetColorSpec( CheckBox *checkBox, const char *colorSpec )
{
   if( !checkBox )
      return F;

   if( colorSpec )
      classesText( &checkBox->colorSpec, colorSpec, NULL );
   else
   {
      xfree( checkBox->colorSpec );
      checkBox->colorSpec = classesDefaultColor( CHECKBOX_COLOR, checkboxParts, 4 );
   }

   return T;
}

// Set the block called when the check box gets or loses the input focus; NULL: none
xBool CheckBoxSetFBlock( CheckBox *checkBox, CheckBoxBlock fBlock )
{
   if( !checkBox )
      return F;

   checkBox->fBlock = fBlock;

   return T;
}

// Set the text of the message row; NULL: ""
xBool CheckBoxSetMessage( CheckBox *checkBox, const char *message )
{
   if( !checkBox )
      return F;

   classesText( &checkBox->message, message, "" );

   return T;
}

// Set the screen row of the box
xBool CheckBoxSetRow( CheckBox *checkBox, int row )
{
   if( !checkBox )
      return F;

   checkBox->row = row;

   return T;
}

// Set the block called when the state of the check box changes; NULL: none
xBool CheckBoxSetSBlock( CheckBox *checkBox, CheckBoxBlock sBlock )
{
   if( !checkBox )
      return F;

   checkBox->sBlock = sBlock;

   return T;
}

// Set the four characters of the box; NULL: "[√ ]"; F when the style does not have four characters
xBool CheckBoxSetStyle( CheckBox *checkBox, const char *style )
{
   if( !checkBox || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &checkBox->style, style, CHECKBOX_STYLE );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   CheckBox: methods
   --------------------------------------------------------------------------------------------- */

// Draw the check box: the delimiters in the caption color, the mark in the unselected or the
// enhanced color, then the caption with its accelerator letter; with the focus the caption is in
// the accelerator color
xBool CheckBoxDisplay( CheckBox *checkBox )
{
   char mark[ 5 ];
   char left[ 5 ];
   char right[ 5 ];
   char color[ CLRSTR_LEN ];
   char other[ CLRSTR_LEN ];

   if( !checkBox )
      return F;

   classesCharAt( checkBox->style, 0, left );
   classesCharAt( checkBox->style, IIF( checkBox->buffer, 1, 2 ), mark );
   classesCharAt( checkBox->style, 3, right );
   DispBegin();
   classesWrite( checkBox->row, checkBox->col, left, classesColor( checkBox->colorSpec, 3, color, sizeof( color ) ) );
   classesWrite( checkBox->row, checkBox->col + 2, right, color );
   classesWrite( checkBox->row, checkBox->col + 1, mark, classesColor( checkBox->colorSpec, IIF( checkBox->hasFocus, 2, 1 ), other, sizeof( other ) ) );
   if( *checkBox->caption )
   {
      if( checkBox->hasFocus )
         classesDrawCaption( checkBox->capRow, checkBox->capCol, checkBox->caption, classesColor( checkBox->colorSpec, 4, other, sizeof( other ) ), NULL );
      else
         classesDrawCaption( checkBox->capRow, checkBox->capCol, checkBox->caption, color, classesColor( checkBox->colorSpec, 4, other, sizeof( other ) ) );
   }

   SetPos( checkBox->row, checkBox->col + 1 );
   DispEnd();

   return T;
}

// Where the screen position row, col is on the check box: HTCLIENT on the box, HTCAPTION on the
// caption, otherwise HTNOWHERE
int CheckBoxHitTest( CheckBox *checkBox, int row, int col )
{
   if( !checkBox )
      return HTNOWHERE;

   if( row == checkBox->row && col >= checkBox->col && col < checkBox->col + 3 )
      return HTCLIENT;

   if( classesCaptionHit( checkBox->caption, checkBox->capRow, checkBox->capCol, row, col ) )
      return HTCAPTION;

   return HTNOWHERE;
}

// Take the input focus away: fBlock is called, the check box is drawn and the cursor shape comes
// back
xBool CheckBoxKillFocus( CheckBox *checkBox )
{
   if( !checkBox )
      return F;

   if( !checkBox->hasFocus )
      return T;

   checkBox->hasFocus = F;
   if( checkBox->fBlock )
      checkBox->fBlock( checkBox );

   CheckBoxDisplay( checkBox );
   SetCursor( checkBox->cursor );

   return T;
}

// Check (T) or uncheck (F) the check box, or change its state with NIL; when the state changes,
// the check box is drawn and sBlock is called
xBool CheckBoxSelect( CheckBox *checkBox, int newState )
{
   xBool old;

   if( !checkBox )
      return F;

   old = checkBox->buffer;
   checkBox->buffer = IIF( newState == NIL, !checkBox->buffer, newState != F );
   if( old != checkBox->buffer )
   {
      CheckBoxDisplay( checkBox );
      if( checkBox->sBlock )
         checkBox->sBlock( checkBox );
   }

   return T;
}

// Give the input focus: the cursor is hidden, the check box is drawn in the enhanced color and
// fBlock is called
xBool CheckBoxSetFocus( CheckBox *checkBox )
{
   if( !checkBox )
      return F;

   if( checkBox->hasFocus )
      return T;

   checkBox->cursor = SetCursor( SC_NONE );
   checkBox->hasFocus = T;
   CheckBoxDisplay( checkBox );
   if( checkBox->fBlock )
      checkBox->fBlock( checkBox );

   return T;
}

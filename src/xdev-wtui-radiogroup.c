/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-radiogroup.c
 *
 */

#include "xdev-wtui-classes-internal.h"
#include "xdev-wtui-box.h"

/* The defaults of xBase: the colors with the first colors of SetColor(), the parts of SetColor()
   otherwise (border, standard, background) */
#define RADIOGROUP_COLOR "W/N,W/N,W+/N"

static const int radiogroupParts[ 3 ] = { 3, 1, 4 };

/* ---------------------------------------------------------------------------------------------
   RadioGroup: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Release a RadioGroup object, its texts and its radio buttons
void RadioGroupFree( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return;

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoFree( radioGroup->items[ i ] );

   xfree( radioGroup->items );
   xfree( radioGroup->caption );
   xfree( radioGroup->coldBox );
   xfree( radioGroup->colorSpec );
   xfree( radioGroup->hotBox );
   xfree( radioGroup->message );
   xfree( radioGroup );
}

// Create a new RadioGroup object with the box top, left, bottom, right and no radio buttons;
// instance NULL, or its NULL texts and blocks, keep the defaults (a box not of 0, 8 or 9
// characters gives the default box); NULL when a coordinate is NIL
RadioGroup *RadioGroupNew( int top, int left, int bottom, int right, const RadioGroupInstance *instance )
{
   static const RadioGroupInstance standard;
   RadioGroup                     *radioGroup;

   if( top == NIL || left == NIL || bottom == NIL || right == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   radioGroup = xgrabz( sizeof( RadioGroup ) );
   radioGroup->top = top;
   radioGroup->left = left;
   radioGroup->bottom = bottom;
   radioGroup->right = right;
   radioGroup->caption = xstrdup( IIF( instance->caption, instance->caption, "" ) );
   radioGroup->capRow = top;
   radioGroup->capCol = left + 2;
   radioGroup->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   radioGroup->coldBox = xstrdup( IIF( instance->coldBox && classesBoxValid( instance->coldBox ), instance->coldBox, B_SINGLE ) );
   radioGroup->hotBox = xstrdup( IIF( instance->hotBox && classesBoxValid( instance->hotBox ), instance->hotBox, B_DOUBLE ) );
   radioGroup->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( RADIOGROUP_COLOR, radiogroupParts, 3 ) );
   radioGroup->fBlock = instance->fBlock;
   radioGroup->cargo = instance->cargo;
   radioGroup->typeOut = T;

   return radioGroup;
}

/* ---------------------------------------------------------------------------------------------
   RadioGroup: instance variables
   --------------------------------------------------------------------------------------------- */

// The bottom row of the radio group; 0 with no radio group
int RadioGroupGetBottom( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->bottom : 0;
}

// The selected radio button, from 1; 0: none
int RadioGroupGetBuffer( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->buffer : 0;
}

// The screen column of the caption; 0 with no radio group
int RadioGroupGetCapCol( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->capCol : 0;
}

// The screen row of the caption; 0 with no radio group
int RadioGroupGetCapRow( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->capRow : 0;
}

// The caption of the radio group; '&' marks the accelerator key
const char *RadioGroupGetCaption( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->caption : NULL;
}

// The cargo of the radio group, a slot of the program
void *RadioGroupGetCargo( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->cargo : NULL;
}

// The box drawn around the radio group without the input focus
const char *RadioGroupGetColdBox( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->coldBox : NULL;
}

// The colors of the radio group: border, caption, accelerator
const char *RadioGroupGetColorSpec( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->colorSpec : NULL;
}

// The block called when the radio group gets or loses the input focus
RadioGroupBlock RadioGroupGetFBlock( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->fBlock : NULL;
}

// T when the radio group has the input focus
xBool RadioGroupGetHasFocus( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->hasFocus : F;
}

// The box drawn around the radio group with the input focus
const char *RadioGroupGetHotBox( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->hotBox : NULL;
}

// The number of radio buttons in the radio group
int RadioGroupGetItemCount( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->itemCount : 0;
}

// The left column of the radio group; 0 with no radio group
int RadioGroupGetLeft( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->left : 0;
}

// The text shown on the message row of READ while the radio group has the focus
const char *RadioGroupGetMessage( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->message : NULL;
}

// The right column of the radio group; 0 with no radio group
int RadioGroupGetRight( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->right : 0;
}

// The top row of the radio group; 0 with no radio group
int RadioGroupGetTop( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->top : 0;
}

// T when the radio group has no radio buttons, or no valid one is selected
xBool RadioGroupGetTypeOut( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->typeOut : F;
}

// Set the bottom row of the radio group
xBool RadioGroupSetBottom( RadioGroup *radioGroup, int bottom )
{
   if( !radioGroup )
      return F;

   radioGroup->bottom = bottom;

   return T;
}

// Set the screen column of the caption
xBool RadioGroupSetCapCol( RadioGroup *radioGroup, int capCol )
{
   if( !radioGroup )
      return F;

   radioGroup->capCol = capCol;

   return T;
}

// Set the screen row of the caption
xBool RadioGroupSetCapRow( RadioGroup *radioGroup, int capRow )
{
   if( !radioGroup )
      return F;

   radioGroup->capRow = capRow;

   return T;
}

// Set the caption; NULL: ""
xBool RadioGroupSetCaption( RadioGroup *radioGroup, const char *caption )
{
   if( !radioGroup )
      return F;

   classesText( &radioGroup->caption, caption, "" );

   return T;
}

// Set the cargo of the radio group
xBool RadioGroupSetCargo( RadioGroup *radioGroup, void *cargo )
{
   if( !radioGroup )
      return F;

   radioGroup->cargo = cargo;

   return T;
}

// Set the box without the focus: "" none, 8 or 9 characters; NULL: B_SINGLE; F with another length
xBool RadioGroupSetColdBox( RadioGroup *radioGroup, const char *coldBox )
{
   if( !radioGroup || ( coldBox && !classesBoxValid( coldBox ) ) )
      return F;

   classesText( &radioGroup->coldBox, coldBox, B_SINGLE );

   return T;
}

// Set the colors of the radio group; NULL: the default from SetColor()
xBool RadioGroupSetColorSpec( RadioGroup *radioGroup, const char *colorSpec )
{
   if( !radioGroup )
      return F;

   if( colorSpec )
      classesText( &radioGroup->colorSpec, colorSpec, NULL );
   else
   {
      xfree( radioGroup->colorSpec );
      radioGroup->colorSpec = classesDefaultColor( RADIOGROUP_COLOR, radiogroupParts, 3 );
   }

   return T;
}

// Set the block called when the radio group gets or loses the input focus; NULL: none
xBool RadioGroupSetFBlock( RadioGroup *radioGroup, RadioGroupBlock fBlock )
{
   if( !radioGroup )
      return F;

   radioGroup->fBlock = fBlock;

   return T;
}

// Set the box with the focus: "" none, 8 or 9 characters; NULL: B_DOUBLE; F with another length
xBool RadioGroupSetHotBox( RadioGroup *radioGroup, const char *hotBox )
{
   if( !radioGroup || ( hotBox && !classesBoxValid( hotBox ) ) )
      return F;

   classesText( &radioGroup->hotBox, hotBox, B_DOUBLE );

   return T;
}

// Set the left column of the radio group
xBool RadioGroupSetLeft( RadioGroup *radioGroup, int left )
{
   if( !radioGroup )
      return F;

   radioGroup->left = left;

   return T;
}

// Set the text of the message row; NULL: ""
xBool RadioGroupSetMessage( RadioGroup *radioGroup, const char *message )
{
   if( !radioGroup )
      return F;

   classesText( &radioGroup->message, message, "" );

   return T;
}

// Set the right column of the radio group
xBool RadioGroupSetRight( RadioGroup *radioGroup, int right )
{
   if( !radioGroup )
      return F;

   radioGroup->right = right;

   return T;
}

// Set the top row of the radio group
xBool RadioGroupSetTop( RadioGroup *radioGroup, int top )
{
   if( !radioGroup )
      return F;

   radioGroup->top = top;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   RadioGroup: the radio buttons
   --------------------------------------------------------------------------------------------- */

// typeOut is T when there are no radio buttons or the selected one is past them
static void radiogroupTypeOut( RadioGroup *radioGroup )
{
   radioGroup->typeOut = radioGroup->itemCount == 0 || radioGroup->buffer > radioGroup->itemCount;
}

// Put radioButto into the items at index, from 0; the items grow when they are full
static void radiogroupInsert( RadioGroup *radioGroup, int index, RadioButto *radioButto )
{
   if( radioGroup->itemCount >= radioGroup->capacity )
   {
      radioGroup->capacity += 8;
      radioGroup->items = xrealloc( radioGroup->items, ( size_t )radioGroup->capacity * sizeof( RadioButto * ) );
   }

   memmove( &radioGroup->items[ index + 1 ], &radioGroup->items[ index ], ( size_t )( radioGroup->itemCount - index ) * sizeof( RadioButto * ) );
   radioGroup->items[ index ] = radioButto;
   ++radioGroup->itemCount;
   radiogroupTypeOut( radioGroup );
}

// Append a radio button to the radio group; from now on the radio group owns it and
// RadioGroupFree() releases it; F when radioButto is NULL
xBool RadioGroupAddItem( RadioGroup *radioGroup, RadioButto *radioButto )
{
   if( !radioGroup || !radioButto )
      return F;

   radiogroupInsert( radioGroup, radioGroup->itemCount, radioButto );

   return T;
}

// Remove the radio button at position, from 1, and release it; the selected one after it moves
// up, the selected one itself leaves the radio group without a selection; F when position is not
// in the radio group
xBool RadioGroupDelItem( RadioGroup *radioGroup, int position )
{
   if( !radioGroup || position < 1 || position > radioGroup->itemCount )
      return F;

   RadioButtoFree( radioGroup->items[ position - 1 ] );
   memmove( &radioGroup->items[ position - 1 ], &radioGroup->items[ position ], ( size_t )( radioGroup->itemCount - position ) * sizeof( RadioButto * ) );
   --radioGroup->itemCount;
   if( position < radioGroup->buffer )
      --radioGroup->buffer;
   else if( position == radioGroup->buffer )
      radioGroup->buffer = 0;

   radiogroupTypeOut( radioGroup );

   return T;
}

// The radio button at position, from 1; NULL when position is not in the radio group
RadioButto *RadioGroupGetItem( const RadioGroup *radioGroup, int position )
{
   if( !radioGroup || position < 1 || position > radioGroup->itemCount )
      return NULL;

   return radioGroup->items[ position - 1 ];
}

// Insert a radio button at position, from 1 to itemCount; the radio buttons from there move down
// and the radio group owns the new one; F when radioButto is NULL or position is not in the
// radio group, then the radio button stays with the caller
xBool RadioGroupInsItem( RadioGroup *radioGroup, int position, RadioButto *radioButto )
{
   if( !radioGroup || !radioButto || position < 1 || position > radioGroup->itemCount )
      return F;

   radiogroupInsert( radioGroup, position - 1, radioButto );
   if( position <= radioGroup->buffer )
      ++radioGroup->buffer;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   RadioGroup: methods
   --------------------------------------------------------------------------------------------- */

// Move the selection from the radio button unselect to select, both from 1 (0: none), and draw
// the two radio buttons
static void radiogroupChange( RadioGroup *radioGroup, int unselect, int select )
{
   if( unselect == select )
      return;

   DispBegin();
   if( unselect >= 1 && unselect <= radioGroup->itemCount )
   {
      RadioButtoSelect( radioGroup->items[ unselect - 1 ], F );
      RadioButtoDisplay( radioGroup->items[ unselect - 1 ] );
   }

   if( select >= 1 && select <= radioGroup->itemCount )
   {
      RadioButtoSelect( radioGroup->items[ select - 1 ], T );
      RadioButtoDisplay( radioGroup->items[ select - 1 ] );
   }

   DispEnd();
   radioGroup->buffer = select;
   radiogroupTypeOut( radioGroup );
}

// Draw the radio group: the hotBox with the focus or the coldBox without it (the other one when
// that one is ""), in color 1, the caption in color 2 with its accelerator letter in color 3,
// then the radio buttons
xBool RadioGroupDisplay( RadioGroup *radioGroup )
{
   const char *box;
   char        color[ CLRSTR_LEN ];
   char        accel[ CLRSTR_LEN ];

   if( !radioGroup )
      return F;

   box = IIF( radioGroup->hasFocus, radioGroup->hotBox, radioGroup->coldBox );
   if( !*box )
      box = IIF( radioGroup->hasFocus, radioGroup->coldBox, radioGroup->hotBox );

   DispBegin();
   if( *box )
      DispBox( radioGroup->top, radioGroup->left, radioGroup->bottom, radioGroup->right, box,
               classesColor( radioGroup->colorSpec, 1, color, sizeof( color ) ) );

   if( *radioGroup->caption )
      classesDrawCaption( radioGroup->capRow, radioGroup->capCol, radioGroup->caption,
                          classesColor( radioGroup->colorSpec, 2, color, sizeof( color ) ),
                          classesColor( radioGroup->colorSpec, 3, accel, sizeof( accel ) ) );

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoDisplay( radioGroup->items[ i ] );

   DispEnd();

   return T;
}

// The position, from 1, of the first radio button whose accelerator letter is the key; 0: none
int RadioGroupGetAccel( const RadioGroup *radioGroup, int key )
{
   if( !radioGroup )
      return 0;

   for( int i = 0; i < radioGroup->itemCount; ++i )
   {
      if( RadioButtoIsAccel( radioGroup->items[ i ], key ) )
         return i + 1;
   }

   return 0;
}

// Where the screen position row, col is on the radio group: HTCAPTION on the caption (it is drawn
// over the border), the border values HTTOPLEFT... HTLEFT when there is a box, the position of a
// radio button (> 0) on it, HTCLIENT elsewhere inside the box, otherwise HTNOWHERE
int RadioGroupHitTest( const RadioGroup *radioGroup, int row, int col )
{
   int hit;

   if( !radioGroup )
      return HTNOWHERE;

   if( classesCaptionHit( radioGroup->caption, radioGroup->capRow, radioGroup->capCol, row, col ) )
      return HTCAPTION;

   if( *radioGroup->coldBox || *radioGroup->hotBox )
   {
      hit = classesFrameHit( radioGroup->top, radioGroup->left, radioGroup->bottom, radioGroup->right, row, col );
      if( hit != HTNOWHERE )
         return hit;
   }

   if( row < radioGroup->top || row > radioGroup->bottom || col < radioGroup->left || col > radioGroup->right )
      return HTNOWHERE;

   for( int i = 0; i < radioGroup->itemCount; ++i )
   {
      if( RadioButtoHitTest( radioGroup->items[ i ], row, col ) != HTNOWHERE )
         return i + 1;
   }

   return HTCLIENT;
}

// Take the input focus away: fBlock is called, the radio buttons lose the focus, the radio group
// is drawn with the coldBox and the cursor shape comes back
xBool RadioGroupKillFocus( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return F;

   if( !radioGroup->hasFocus )
      return T;

   radioGroup->hasFocus = F;
   if( radioGroup->fBlock )
      radioGroup->fBlock( radioGroup );

   DispBegin();
   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoKillFocus( radioGroup->items[ i ] );

   RadioGroupDisplay( radioGroup );
   DispEnd();
   SetCursor( radioGroup->cursor );

   return T;
}

// Select the radio button after the selected one, the first one after the last; only with the
// input focus
xBool RadioGroupNextItem( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return F;

   if( radioGroup->hasFocus && radioGroup->itemCount > 0 )
      radiogroupChange( radioGroup, radioGroup->buffer, IIF( radioGroup->buffer >= radioGroup->itemCount, 1, radioGroup->buffer + 1 ) );

   return T;
}

// Select the radio button before the selected one, the last one before the first, the first one
// when none is selected; only with the input focus
xBool RadioGroupPrevItem( RadioGroup *radioGroup )
{
   int position;

   if( !radioGroup )
      return F;

   if( !radioGroup->hasFocus || radioGroup->itemCount == 0 )
      return T;

   if( radioGroup->buffer < 1 || radioGroup->buffer > radioGroup->itemCount )
      position = 1;
   else if( radioGroup->buffer == 1 )
      position = radioGroup->itemCount;
   else
      position = radioGroup->buffer - 1;

   radiogroupChange( radioGroup, radioGroup->buffer, position );

   return T;
}

// Select the radio button at position, from 1, and unselect the one selected before; it works
// without the focus too, so a READ can start with a selection; F when position is not in the
// radio group
xBool RadioGroupSelect( RadioGroup *radioGroup, int position )
{
   if( !radioGroup || position < 1 || position > radioGroup->itemCount )
      return F;

   radiogroupChange( radioGroup, radioGroup->buffer, position );

   return T;
}

// Set the colors of every radio button of the radio group; NULL: their default from SetColor()
xBool RadioGroupSetColor( RadioGroup *radioGroup, const char *colorSpec )
{
   if( !radioGroup )
      return F;

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoSetColorSpec( radioGroup->items[ i ], colorSpec );

   return T;
}

// Give the input focus: the cursor is hidden, the radio buttons get the focus, the radio group is
// drawn with the hotBox and fBlock is called
xBool RadioGroupSetFocus( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return F;

   if( radioGroup->hasFocus )
      return T;

   radioGroup->cursor = SetCursor( SC_NONE );
   radioGroup->hasFocus = T;
   DispBegin();
   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoSetFocus( radioGroup->items[ i ] );

   RadioGroupDisplay( radioGroup );
   DispEnd();
   if( radioGroup->fBlock )
      radioGroup->fBlock( radioGroup );

   return T;
}

// Set the style of every radio button of the radio group: 4 characters, NULL: "(* )"; F when the
// style does not have four characters, then nothing changes
xBool RadioGroupSetStyle( RadioGroup *radioGroup, const char *style )
{
   if( !radioGroup || ( style && classesLength( style ) != 4 ) )
      return F;

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoSetStyle( radioGroup->items[ i ], style );

   return T;
}

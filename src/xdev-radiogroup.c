#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-radiogroup.h"

#define RADIOGROUP_COLOR "W/N,W/N,W+/N"

static const int radiogroupParts[ 3 ] = { 3, 1, 4 };

struct RadioGroup
{
   int             top;
   int             left;
   int             bottom;
   int             right;
   char           *caption;
   int             capRow;
   int             capCol;
   char           *colorSpec;
   char           *coldBox;
   char           *hotBox;
   char           *message;
   int             buffer;
   xBool           hasFocus;
   xBool           typeOut;
   RadioGroupBlock fBlock;
   void           *cargo;
   RadioButto    **items;
   int             itemCount;
   int             capacity;
   int             cursor;
   char           *textValue;
};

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
   xfree( radioGroup->textValue );
   xfree( radioGroup );
}

RadioGroup *RadioGroupNew( int top, int left, int bottom, int right, const RadioGroupInstance *instance )
{
   static const RadioGroupInstance standard;
   RadioGroup                     *radioGroup;

   if( top == NIL || left == NIL || bottom == NIL || right == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   radioGroup          = xgrabz( sizeof( RadioGroup ) );
   radioGroup->top     = top;
   radioGroup->left    = left;
   radioGroup->bottom  = bottom;
   radioGroup->right   = right;
   radioGroup->caption = xstrdup( IIF( instance->caption, instance->caption, "" ) );
   radioGroup->capRow  = top;
   radioGroup->capCol  = left + 2;
   radioGroup->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   radioGroup->coldBox = xstrdup( IIF( instance->coldBox && classesBoxValid( instance->coldBox ), instance->coldBox, B_SINGLE ) );
   radioGroup->hotBox  = xstrdup( IIF( instance->hotBox && classesBoxValid( instance->hotBox ), instance->hotBox, B_DOUBLE ) );
   radioGroup->colorSpec =
      IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( RADIOGROUP_COLOR, radiogroupParts, 3 ) );
   radioGroup->fBlock  = instance->fBlock;
   radioGroup->cargo   = instance->cargo;
   radioGroup->typeOut = T;

   return radioGroup;
}

int RadioGroupGetBottom( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->bottom : 0;
}

int RadioGroupGetBuffer( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->buffer : 0;
}

int RadioGroupGetCapCol( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->capCol : 0;
}

int RadioGroupGetCapRow( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->capRow : 0;
}

const char *RadioGroupGetCaption( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->caption : NULL;
}

void *RadioGroupGetCargo( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->cargo : NULL;
}

const char *RadioGroupGetColdBox( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->coldBox : NULL;
}

const char *RadioGroupGetColorSpec( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->colorSpec : NULL;
}

RadioGroupBlock RadioGroupGetFBlock( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->fBlock : NULL;
}

xBool RadioGroupGetHasFocus( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->hasFocus : F;
}

const char *RadioGroupGetHotBox( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->hotBox : NULL;
}

int RadioGroupGetItemCount( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->itemCount : 0;
}

int RadioGroupGetLeft( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->left : 0;
}

const char *RadioGroupGetMessage( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->message : NULL;
}

int RadioGroupGetRight( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->right : 0;
}

int RadioGroupGetTop( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->top : 0;
}

const char *RadioGroupGetTextValue( const RadioGroup *radioGroup )
{
   RadioGroup       *group = ( RadioGroup * )radioGroup;
   const RadioButto *radioButto;
   char             *text;
   char             *accel;

   if( !radioGroup || radioGroup->buffer < 1 || radioGroup->buffer > radioGroup->itemCount )
      return "";

   radioButto = radioGroup->items[ radioGroup->buffer - 1 ];
   if( RadioButtoGetData( radioButto ) )
      return RadioButtoGetData( radioButto );

   text = xstrdup( RadioButtoGetCaption( radioButto ) );
   if( ( accel = strchr( text, '&' ) ) != NULL )
      memmove( accel, accel + 1, strlen( accel ) );

   if( group->textValue && strcmp( group->textValue, text ) == 0 )
      xfree( text );
   else
   {
      xfree( group->textValue );
      group->textValue = text;
   }

   return group->textValue;
}

xBool RadioGroupGetTypeOut( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->typeOut : F;
}

int RadioGroupGetValue( const RadioGroup *radioGroup )
{
   return radioGroup ? radioGroup->buffer : 0;
}

xBool RadioGroupSetBottom( RadioGroup *radioGroup, int bottom )
{
   if( !radioGroup )
      return F;

   radioGroup->bottom = bottom;

   return T;
}

xBool RadioGroupSetCapCol( RadioGroup *radioGroup, int capCol )
{
   if( !radioGroup )
      return F;

   radioGroup->capCol = capCol;

   return T;
}

xBool RadioGroupSetCapRow( RadioGroup *radioGroup, int capRow )
{
   if( !radioGroup )
      return F;

   radioGroup->capRow = capRow;

   return T;
}

xBool RadioGroupSetCaption( RadioGroup *radioGroup, const char *caption )
{
   if( !radioGroup )
      return F;

   classesText( &radioGroup->caption, caption, "" );

   return T;
}

xBool RadioGroupSetCargo( RadioGroup *radioGroup, void *cargo )
{
   if( !radioGroup )
      return F;

   radioGroup->cargo = cargo;

   return T;
}

xBool RadioGroupSetColdBox( RadioGroup *radioGroup, const char *coldBox )
{
   if( !radioGroup || ( coldBox && !classesBoxValid( coldBox ) ) )
      return F;

   classesText( &radioGroup->coldBox, coldBox, B_SINGLE );

   return T;
}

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

xBool RadioGroupSetFBlock( RadioGroup *radioGroup, RadioGroupBlock fBlock )
{
   if( !radioGroup )
      return F;

   radioGroup->fBlock = fBlock;

   return T;
}

xBool RadioGroupSetHotBox( RadioGroup *radioGroup, const char *hotBox )
{
   if( !radioGroup || ( hotBox && !classesBoxValid( hotBox ) ) )
      return F;

   classesText( &radioGroup->hotBox, hotBox, B_DOUBLE );

   return T;
}

xBool RadioGroupSetLeft( RadioGroup *radioGroup, int left )
{
   if( !radioGroup )
      return F;

   radioGroup->left = left;

   return T;
}

xBool RadioGroupSetMessage( RadioGroup *radioGroup, const char *message )
{
   if( !radioGroup )
      return F;

   classesText( &radioGroup->message, message, "" );

   return T;
}

xBool RadioGroupSetRight( RadioGroup *radioGroup, int right )
{
   if( !radioGroup )
      return F;

   radioGroup->right = right;

   return T;
}

xBool RadioGroupSetTop( RadioGroup *radioGroup, int top )
{
   if( !radioGroup )
      return F;

   radioGroup->top = top;

   return T;
}

static void radiogroupTypeOut( RadioGroup *radioGroup )
{
   radioGroup->typeOut = radioGroup->itemCount == 0 || radioGroup->buffer > radioGroup->itemCount;
}

static void radiogroupInsert( RadioGroup *radioGroup, int index, RadioButto *radioButto )
{
   if( radioGroup->itemCount >= radioGroup->capacity )
   {
      radioGroup->capacity += 8;
      radioGroup->items = xrealloc( radioGroup->items, ( size_t )radioGroup->capacity * sizeof( RadioButto * ) );
   }

   memmove( &radioGroup->items[ index + 1 ], &radioGroup->items[ index ],
            ( size_t )( radioGroup->itemCount - index ) * sizeof( RadioButto * ) );
   radioGroup->items[ index ] = radioButto;
   ++radioGroup->itemCount;
   radiogroupTypeOut( radioGroup );
}

xBool RadioGroupAddItem( RadioGroup *radioGroup, RadioButto *radioButto )
{
   if( !radioGroup || !radioButto )
      return F;

   radiogroupInsert( radioGroup, radioGroup->itemCount, radioButto );

   return T;
}

xBool RadioGroupDelItem( RadioGroup *radioGroup, int position )
{
   RadioButto *radioButto = RadioGroupRemoveItem( radioGroup, position );

   if( !radioButto )
      return F;

   RadioButtoFree( radioButto );

   return T;
}

RadioButto *RadioGroupRemoveItem( RadioGroup *radioGroup, int position )
{
   RadioButto *radioButto;

   if( !radioGroup || position < 1 || position > radioGroup->itemCount )
      return NULL;

   radioButto = radioGroup->items[ position - 1 ];
   memmove( &radioGroup->items[ position - 1 ], &radioGroup->items[ position ],
            ( size_t )( radioGroup->itemCount - position ) * sizeof( RadioButto * ) );
   --radioGroup->itemCount;
   if( position < radioGroup->buffer )
      --radioGroup->buffer;
   else if( position == radioGroup->buffer )
      radioGroup->buffer = 0;

   radiogroupTypeOut( radioGroup );

   return radioButto;
}

RadioButto *RadioGroupGetItem( const RadioGroup *radioGroup, int position )
{
   if( !radioGroup || position < 1 || position > radioGroup->itemCount )
      return NULL;

   return radioGroup->items[ position - 1 ];
}

xBool RadioGroupInsItem( RadioGroup *radioGroup, int position, RadioButto *radioButto )
{
   if( !radioGroup || !radioButto || position < 1 || position > radioGroup->itemCount )
      return F;

   radiogroupInsert( radioGroup, position - 1, radioButto );
   if( position <= radioGroup->buffer )
      ++radioGroup->buffer;

   return T;
}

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

xBool RadioGroupNextItem( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return F;

   if( radioGroup->hasFocus && radioGroup->itemCount > 0 )
      radiogroupChange( radioGroup, radioGroup->buffer, IIF( radioGroup->buffer >= radioGroup->itemCount, 1, radioGroup->buffer + 1 ) );

   return T;
}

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

xBool RadioGroupSelect( RadioGroup *radioGroup, int position )
{
   if( !radioGroup || position < 0 || position > radioGroup->itemCount )
      return F;

   radiogroupChange( radioGroup, radioGroup->buffer, position );

   return T;
}

xBool RadioGroupSetColor( RadioGroup *radioGroup, const char *colorSpec )
{
   if( !radioGroup )
      return F;

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoSetColorSpec( radioGroup->items[ i ], colorSpec );

   return T;
}

xBool RadioGroupSetFocus( RadioGroup *radioGroup )
{
   if( !radioGroup )
      return F;

   if( radioGroup->hasFocus )
      return T;

   radioGroup->cursor   = SetCursor( SC_NONE );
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

xBool RadioGroupSetStyle( RadioGroup *radioGroup, const char *style )
{
   if( !radioGroup || ( style && classesLength( style ) != 4 ) )
      return F;

   for( int i = 0; i < radioGroup->itemCount; ++i )
      RadioButtoSetStyle( radioGroup->items[ i ], style );

   return T;
}

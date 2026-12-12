#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-checkbox.h"

#define CHECKBOX_COLOR "W/N,W+/N,W/N,W+/N"
#define CHECKBOX_STYLE "[√ ]"

static const int checkboxParts[ 4 ] = { 5, 2, 1, 4 };

struct CheckBox
{
   int           row;
   int           col;
   char         *caption;
   int           capRow;
   int           capCol;
   char         *colorSpec;
   char         *message;
   char         *style;
   xBool         buffer;
   xBool         hasFocus;
   xBool         typeOut;
   CheckBoxBlock fBlock;
   CheckBoxBlock sBlock;
   void         *cargo;
   int           cursor;
};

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

CheckBox *CheckBoxNew( int row, int col, const char *caption, const CheckBoxInstance *instance )
{
   static const CheckBoxInstance standard;
   CheckBox                     *checkBox;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   checkBox          = xgrabz( sizeof( CheckBox ) );
   checkBox->row     = row;
   checkBox->col     = col;
   checkBox->caption = xstrdup( IIF( caption, caption, "" ) );
   checkBox->capRow  = row;
   checkBox->capCol  = col + 3 + 1;
   checkBox->buffer  = IIF( instance->buffer, T, F );
   checkBox->message = xstrdup( IIF( instance->message, instance->message, "" ) );
   checkBox->style   = xstrdup( IIF( instance->style && classesLength( instance->style ) == 4, instance->style, CHECKBOX_STYLE ) );
   checkBox->colorSpec =
      IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( CHECKBOX_COLOR, checkboxParts, 4 ) );
   checkBox->fBlock = instance->fBlock;
   checkBox->sBlock = instance->sBlock;
   checkBox->cargo  = instance->cargo;

   return checkBox;
}

xBool CheckBoxGetBuffer( const CheckBox *checkBox )
{
   return checkBox ? checkBox->buffer : F;
}

int CheckBoxGetCapCol( const CheckBox *checkBox )
{
   return checkBox ? checkBox->capCol : 0;
}

int CheckBoxGetCapRow( const CheckBox *checkBox )
{
   return checkBox ? checkBox->capRow : 0;
}

const char *CheckBoxGetCaption( const CheckBox *checkBox )
{
   return checkBox ? checkBox->caption : NULL;
}

void *CheckBoxGetCargo( const CheckBox *checkBox )
{
   return checkBox ? checkBox->cargo : NULL;
}

int CheckBoxGetCol( const CheckBox *checkBox )
{
   return checkBox ? checkBox->col : 0;
}

const char *CheckBoxGetColorSpec( const CheckBox *checkBox )
{
   return checkBox ? checkBox->colorSpec : NULL;
}

CheckBoxBlock CheckBoxGetFBlock( const CheckBox *checkBox )
{
   return checkBox ? checkBox->fBlock : NULL;
}

xBool CheckBoxGetHasFocus( const CheckBox *checkBox )
{
   return checkBox ? checkBox->hasFocus : F;
}

const char *CheckBoxGetMessage( const CheckBox *checkBox )
{
   return checkBox ? checkBox->message : NULL;
}

int CheckBoxGetRow( const CheckBox *checkBox )
{
   return checkBox ? checkBox->row : 0;
}

CheckBoxBlock CheckBoxGetSBlock( const CheckBox *checkBox )
{
   return checkBox ? checkBox->sBlock : NULL;
}

const char *CheckBoxGetStyle( const CheckBox *checkBox )
{
   return checkBox ? checkBox->style : NULL;
}

xBool CheckBoxGetTypeOut( const CheckBox *checkBox )
{
   ( void )checkBox;

   return F;
}

xBool CheckBoxSetCapCol( CheckBox *checkBox, int capCol )
{
   if( !checkBox )
      return F;

   checkBox->capCol = capCol;

   return T;
}

xBool CheckBoxSetCapRow( CheckBox *checkBox, int capRow )
{
   if( !checkBox )
      return F;

   checkBox->capRow = capRow;

   return T;
}

xBool CheckBoxSetCaption( CheckBox *checkBox, const char *caption )
{
   if( !checkBox )
      return F;

   classesText( &checkBox->caption, caption, "" );

   return T;
}

xBool CheckBoxSetCargo( CheckBox *checkBox, void *cargo )
{
   if( !checkBox )
      return F;

   checkBox->cargo = cargo;

   return T;
}

xBool CheckBoxSetCol( CheckBox *checkBox, int col )
{
   if( !checkBox )
      return F;

   checkBox->col = col;

   return T;
}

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

xBool CheckBoxSetFBlock( CheckBox *checkBox, CheckBoxBlock fBlock )
{
   if( !checkBox )
      return F;

   checkBox->fBlock = fBlock;

   return T;
}

xBool CheckBoxSetMessage( CheckBox *checkBox, const char *message )
{
   if( !checkBox )
      return F;

   classesText( &checkBox->message, message, "" );

   return T;
}

xBool CheckBoxSetRow( CheckBox *checkBox, int row )
{
   if( !checkBox )
      return F;

   checkBox->row = row;

   return T;
}

xBool CheckBoxSetSBlock( CheckBox *checkBox, CheckBoxBlock sBlock )
{
   if( !checkBox )
      return F;

   checkBox->sBlock = sBlock;

   return T;
}

xBool CheckBoxSetStyle( CheckBox *checkBox, const char *style )
{
   if( !checkBox || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &checkBox->style, style, CHECKBOX_STYLE );

   return T;
}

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
   classesWrite( checkBox->row, checkBox->col + 1, mark,
                 classesColor( checkBox->colorSpec, IIF( checkBox->hasFocus, 2, 1 ), other, sizeof( other ) ) );
   if( *checkBox->caption )
   {
      if( checkBox->hasFocus )
         classesDrawCaption( checkBox->capRow, checkBox->capCol, checkBox->caption,
                             classesColor( checkBox->colorSpec, 4, other, sizeof( other ) ), NULL );
      else
         classesDrawCaption( checkBox->capRow, checkBox->capCol, checkBox->caption, color,
                             classesColor( checkBox->colorSpec, 4, other, sizeof( other ) ) );
   }

   SetPos( checkBox->row, checkBox->col + 1 );
   DispEnd();

   return T;
}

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

xBool CheckBoxSelect( CheckBox *checkBox, int newState )
{
   xBool old;

   if( !checkBox )
      return F;

   old              = checkBox->buffer;
   checkBox->buffer = IIF( newState == NIL, !checkBox->buffer, newState != F );
   if( old != checkBox->buffer )
   {
      CheckBoxDisplay( checkBox );
      if( checkBox->sBlock )
         checkBox->sBlock( checkBox );
   }

   return T;
}

xBool CheckBoxSetFocus( CheckBox *checkBox )
{
   if( !checkBox )
      return F;

   if( checkBox->hasFocus )
      return T;

   checkBox->cursor   = SetCursor( SC_NONE );
   checkBox->hasFocus = T;
   CheckBoxDisplay( checkBox );
   if( checkBox->fBlock )
      checkBox->fBlock( checkBox );

   return T;
}

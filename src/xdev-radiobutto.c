#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-radiobutto.h"

#define RADIOBUTTO_COLOR "W/N,W+/N,W+/N,N/W,W/N,W/N,W+/N"
#define RADIOBUTTO_STYLE "(* )"

static const int radiobuttoParts[ 7 ] = { 5, 5, 2, 2, 1, 1, 4 };

struct RadioButto
{
   int             row;
   int             col;
   char           *caption;
   int             capRow;
   int             capCol;
   char           *colorSpec;
   char           *style;
   xBool           buffer;
   xBool           hasFocus;
   RadioButtoBlock fBlock;
   RadioButtoBlock sBlock;
   void           *cargo;
   char           *data;
};

void RadioButtoFree( RadioButto *radioButto )
{
   if( !radioButto )
      return;

   xfree( radioButto->caption );
   xfree( radioButto->colorSpec );
   xfree( radioButto->style );
   xfree( radioButto->data );
   xfree( radioButto );
}

RadioButto *RadioButtoNew( int row, int col, const char *caption, const RadioButtoInstance *instance )
{
   static const RadioButtoInstance standard;
   RadioButto                     *radioButto;

   if( row == NIL || col == NIL )
      return NULL;

   if( !instance )
      instance = &standard;

   radioButto          = xgrabz( sizeof( RadioButto ) );
   radioButto->row     = row;
   radioButto->col     = col;
   radioButto->caption = xstrdup( IIF( caption, caption, "" ) );
   radioButto->capRow  = row;
   radioButto->capCol  = col + 3 + 1;
   radioButto->style   = xstrdup( IIF( instance->style && classesLength( instance->style ) == 4, instance->style, RADIOBUTTO_STYLE ) );
   radioButto->colorSpec =
      IIF( instance->colorSpec, xstrdup( instance->colorSpec ), classesDefaultColor( RADIOBUTTO_COLOR, radiobuttoParts, 7 ) );
   radioButto->fBlock = instance->fBlock;
   radioButto->sBlock = instance->sBlock;
   radioButto->cargo  = instance->cargo;

   return radioButto;
}

xBool RadioButtoGetBuffer( const RadioButto *radioButto )
{
   return radioButto ? radioButto->buffer : F;
}

int RadioButtoGetCapCol( const RadioButto *radioButto )
{
   return radioButto ? radioButto->capCol : 0;
}

int RadioButtoGetCapRow( const RadioButto *radioButto )
{
   return radioButto ? radioButto->capRow : 0;
}

const char *RadioButtoGetCaption( const RadioButto *radioButto )
{
   return radioButto ? radioButto->caption : NULL;
}

void *RadioButtoGetCargo( const RadioButto *radioButto )
{
   return radioButto ? radioButto->cargo : NULL;
}

int RadioButtoGetCol( const RadioButto *radioButto )
{
   return radioButto ? radioButto->col : 0;
}

const char *RadioButtoGetColorSpec( const RadioButto *radioButto )
{
   return radioButto ? radioButto->colorSpec : NULL;
}

const char *RadioButtoGetData( const RadioButto *radioButto )
{
   return radioButto ? radioButto->data : NULL;
}

RadioButtoBlock RadioButtoGetFBlock( const RadioButto *radioButto )
{
   return radioButto ? radioButto->fBlock : NULL;
}

xBool RadioButtoGetHasFocus( const RadioButto *radioButto )
{
   return radioButto ? radioButto->hasFocus : F;
}

int RadioButtoGetRow( const RadioButto *radioButto )
{
   return radioButto ? radioButto->row : 0;
}

RadioButtoBlock RadioButtoGetSBlock( const RadioButto *radioButto )
{
   return radioButto ? radioButto->sBlock : NULL;
}

const char *RadioButtoGetStyle( const RadioButto *radioButto )
{
   return radioButto ? radioButto->style : NULL;
}

xBool RadioButtoSetCapCol( RadioButto *radioButto, int capCol )
{
   if( !radioButto )
      return F;

   radioButto->capCol = capCol;

   return T;
}

xBool RadioButtoSetCapRow( RadioButto *radioButto, int capRow )
{
   if( !radioButto )
      return F;

   radioButto->capRow = capRow;

   return T;
}

xBool RadioButtoSetCaption( RadioButto *radioButto, const char *caption )
{
   if( !radioButto )
      return F;

   classesText( &radioButto->caption, caption, "" );

   return T;
}

xBool RadioButtoSetCargo( RadioButto *radioButto, void *cargo )
{
   if( !radioButto )
      return F;

   radioButto->cargo = cargo;

   return T;
}

xBool RadioButtoSetCol( RadioButto *radioButto, int col )
{
   if( !radioButto )
      return F;

   radioButto->col = col;

   return T;
}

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

xBool RadioButtoSetData( RadioButto *radioButto, const char *data )
{
   if( !radioButto )
      return F;

   classesText( &radioButto->data, data, NULL );

   return T;
}

xBool RadioButtoSetFBlock( RadioButto *radioButto, RadioButtoBlock fBlock )
{
   if( !radioButto )
      return F;

   radioButto->fBlock = fBlock;

   return T;
}

xBool RadioButtoSetRow( RadioButto *radioButto, int row )
{
   if( !radioButto )
      return F;

   radioButto->row = row;

   return T;
}

xBool RadioButtoSetSBlock( RadioButto *radioButto, RadioButtoBlock sBlock )
{
   if( !radioButto )
      return F;

   radioButto->sBlock = sBlock;

   return T;
}

xBool RadioButtoSetStyle( RadioButto *radioButto, const char *style )
{
   if( !radioButto || ( style && classesLength( style ) != 4 ) )
      return F;

   classesText( &radioButto->style, style, RADIOBUTTO_STYLE );

   return T;
}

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
                 classesColor( radioButto->colorSpec, 1 + IIF( radioButto->buffer, 1, 0 ) + IIF( radioButto->hasFocus, 2, 0 ), color,
                               sizeof( color ) ) );
   if( *radioButto->caption )
      classesDrawCaption( radioButto->capRow, radioButto->capCol, radioButto->caption,
                          classesColor( radioButto->colorSpec, 5, color, sizeof( color ) ),
                          classesColor( radioButto->colorSpec, IIF( radioButto->hasFocus, 7, 6 ), accel, sizeof( accel ) ) );

   SetPos( radioButto->row, radioButto->col + 1 );
   DispEnd();

   return T;
}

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

xBool RadioButtoIsAccel( RadioButto *radioButto, int key )
{
   return radioButto ? classesIsAccel( radioButto->caption, key ) : F;
}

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

xBool RadioButtoSelect( RadioButto *radioButto, int newState )
{
   xBool old;

   if( !radioButto )
      return F;

   old                = radioButto->buffer;
   radioButto->buffer = IIF( newState == NIL, !radioButto->buffer, newState != F );
   if( old != radioButto->buffer && radioButto->sBlock )
      radioButto->sBlock( radioButto );

   return T;
}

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

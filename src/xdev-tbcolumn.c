#include "xdev-core.h"
#include "xdev-classes-internal.h"
#include "xdev-tbcolumn.h"

static TBColumn *tbcolumnNew( const char *heading, char type, const TBColumnInstance *instance )
{
   static const TBColumnInstance standard;
   static const int              colors[ 4 ] = { 1, 2, 1, 1 };
   TBColumn                     *column      = xgrabz( sizeof( TBColumn ) );

   if( !instance )
      instance = &standard;

   column->type    = type;
   column->heading = xstrdup( IIF( heading, heading, "" ) );
   column->footing = xstrdup( IIF( instance->footing, instance->footing, "" ) );
   column->colSep  = IIF( instance->colSep, xstrdup( instance->colSep ), NULL );
   column->headSep = IIF( instance->headSep, xstrdup( instance->headSep ), NULL );
   column->footSep = IIF( instance->footSep, xstrdup( instance->footSep ), NULL );
   column->picture = IIF( instance->picture, xstrdup( instance->picture ), NULL );
   column->width   = IIF( instance->width < 1, NIL, instance->width );
   for( int i = 0; i < 4; ++i )
      column->defColor[ i ] = IIF( instance->defColor[ i ] == 0, colors[ i ], instance->defColor[ i ] );
   column->colorBlock = instance->colorBlock;
   column->preBlock   = instance->preBlock;
   column->postBlock  = instance->postBlock;
   column->cargo      = instance->cargo;

   return column;
}

void TBColumnFree( TBColumn *column )
{
   if( !column )
      return;

   xfree( column->heading );
   xfree( column->footing );
   xfree( column->colSep );
   xfree( column->headSep );
   xfree( column->footSep );
   xfree( column->picture );
   xfree( column->styles );
   xfree( column );
}

TBColumn *TBColumnNewC( const char *heading, TBColumnBlockC block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'C', instance );

   column->block.c = block;

   return column;
}

TBColumn *TBColumnNewD( const char *heading, TBColumnBlockD block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'D', instance );

   column->block.d = block;

   return column;
}

TBColumn *TBColumnNewL( const char *heading, TBColumnBlockL block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'L', instance );

   column->block.l = block;

   return column;
}

TBColumn *TBColumnNewN( const char *heading, TBColumnBlockN block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'N', instance );

   column->block.n = block;

   return column;
}

static void tbcolumnText( char **field, const char *text, const char *standard )
{
   const char *source = IIF( text, text, standard );
   char       *copy   = source ? xstrdup( source ) : NULL;

   xfree( *field );
   *field = copy;
}

TBColumnBlockC TBColumnGetBlockC( const TBColumn *column )
{
   return IIF( column && column->type == 'C', column->block.c, NULL );
}

TBColumnBlockD TBColumnGetBlockD( const TBColumn *column )
{
   return IIF( column && column->type == 'D', column->block.d, NULL );
}

TBColumnBlockL TBColumnGetBlockL( const TBColumn *column )
{
   return IIF( column && column->type == 'L', column->block.l, NULL );
}

TBColumnBlockN TBColumnGetBlockN( const TBColumn *column )
{
   return IIF( column && column->type == 'N', column->block.n, NULL );
}

void *TBColumnGetCargo( const TBColumn *column )
{
   return IIF( column, column->cargo, NULL );
}

TBColumnColorBlock TBColumnGetColorBlock( const TBColumn *column )
{
   return IIF( column, column->colorBlock, NULL );
}

const char *TBColumnGetColSep( const TBColumn *column )
{
   return IIF( column, column->colSep, NULL );
}

xBool TBColumnGetDefColor( const TBColumn *column, int colors[ 4 ] )
{
   if( !column || !colors )
      return F;

   memcpy( colors, column->defColor, sizeof( column->defColor ) );

   return T;
}

const char *TBColumnGetFooting( const TBColumn *column )
{
   return IIF( column, column->footing, NULL );
}

const char *TBColumnGetFootSep( const TBColumn *column )
{
   return IIF( column, column->footSep, NULL );
}

const char *TBColumnGetHeading( const TBColumn *column )
{
   return IIF( column, column->heading, NULL );
}

const char *TBColumnGetHeadSep( const TBColumn *column )
{
   return IIF( column, column->headSep, NULL );
}

const char *TBColumnGetPicture( const TBColumn *column )
{
   return IIF( column, column->picture, NULL );
}

GetBlock TBColumnGetPostBlock( const TBColumn *column )
{
   return IIF( column, column->postBlock, NULL );
}

GetBlock TBColumnGetPreBlock( const TBColumn *column )
{
   return IIF( column, column->preBlock, NULL );
}

char TBColumnGetType( const TBColumn *column )
{
   return IIF( column, column->type, 0 );
}

int TBColumnGetWidth( const TBColumn *column )
{
   return IIF( column, column->width, NIL );
}

xBool TBColumnSetBlockC( TBColumn *column, TBColumnBlockC block )
{
   if( !column )
      return F;

   column->type    = 'C';
   column->block.c = block;

   return T;
}

xBool TBColumnSetBlockD( TBColumn *column, TBColumnBlockD block )
{
   if( !column )
      return F;

   column->type    = 'D';
   column->block.d = block;

   return T;
}

xBool TBColumnSetBlockL( TBColumn *column, TBColumnBlockL block )
{
   if( !column )
      return F;

   column->type    = 'L';
   column->block.l = block;

   return T;
}

xBool TBColumnSetBlockN( TBColumn *column, TBColumnBlockN block )
{
   if( !column )
      return F;

   column->type    = 'N';
   column->block.n = block;

   return T;
}

xBool TBColumnSetCargo( TBColumn *column, void *cargo )
{
   if( !column )
      return F;

   column->cargo = cargo;

   return T;
}

xBool TBColumnSetColorBlock( TBColumn *column, TBColumnColorBlock block )
{
   if( !column )
      return F;

   column->colorBlock = block;

   return T;
}

xBool TBColumnSetColSep( TBColumn *column, const char *colSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->colSep, colSep, NULL );

   return T;
}

xBool TBColumnSetDefColor( TBColumn *column, const int colors[ 4 ] )
{
   if( !column || !colors )
      return F;

   memcpy( column->defColor, colors, sizeof( column->defColor ) );

   return T;
}

xBool TBColumnSetFooting( TBColumn *column, const char *footing )
{
   if( !column )
      return F;

   tbcolumnText( &column->footing, footing, "" );

   return T;
}

xBool TBColumnSetFootSep( TBColumn *column, const char *footSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->footSep, footSep, NULL );

   return T;
}

xBool TBColumnSetHeading( TBColumn *column, const char *heading )
{
   if( !column )
      return F;

   tbcolumnText( &column->heading, heading, "" );

   return T;
}

xBool TBColumnSetHeadSep( TBColumn *column, const char *headSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->headSep, headSep, NULL );

   return T;
}

xBool TBColumnSetPicture( TBColumn *column, const char *picture )
{
   if( !column )
      return F;

   tbcolumnText( &column->picture, picture, NULL );

   return T;
}

xBool TBColumnSetPostBlock( TBColumn *column, GetBlock block )
{
   if( !column )
      return F;

   column->postBlock = block;

   return T;
}

xBool TBColumnSetPreBlock( TBColumn *column, GetBlock block )
{
   if( !column )
      return F;

   column->preBlock = block;

   return T;
}

xBool TBColumnSetWidth( TBColumn *column, int width )
{
   if( !column )
      return F;

   column->width = width;

   return T;
}

xBool TBColumnSetStyle( TBColumn *column, int style, int setting )
{
   if( !column || style < 1 || style > 4096 )
      return F;

   if( style > column->styleCount && setting == NIL )
      return F;

   if( style > column->styleCount )
   {
      column->styles = xrealloc( column->styles, ( size_t )style * sizeof( xBool ) );

      for( int i = column->styleCount; i < style; ++i )
         column->styles[ i ] = F;

      column->styleCount = style;
   }

   if( setting != NIL )
      column->styles[ style - 1 ] = IIF( setting, T, F );

   return column->styles[ style - 1 ];
}

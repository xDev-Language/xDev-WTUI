/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-tbcolumn.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* ---------------------------------------------------------------------------------------------
   TBColumn: creating and freeing
   --------------------------------------------------------------------------------------------- */

// A new column of type with the values of instance; instance NULL, or its NULL texts and blocks
// and zero numbers, keep the defaults of xBase: no footing, the separators of the TBrowse, no
// picture, the width from the contents (also below 1), the colors 1, 2, 1, 1 of the TBrowse (0 in
// an element of defColor gives its default)
static TBColumn *tbcolumnNew( const char *heading, char type, const TBColumnInstance *instance )
{
   static const TBColumnInstance standard;
   static const int              colors[ 4 ] = { 1, 2, 1, 1 };
   TBColumn                     *column = xgrabz( sizeof( TBColumn ) );

   if( !instance )
      instance = &standard;

   column->type = type;
   column->heading = xstrdup( IIF( heading, heading, "" ) );
   column->footing = xstrdup( IIF( instance->footing, instance->footing, "" ) );
   column->colSep = IIF( instance->colSep, xstrdup( instance->colSep ), NULL );
   column->headSep = IIF( instance->headSep, xstrdup( instance->headSep ), NULL );
   column->footSep = IIF( instance->footSep, xstrdup( instance->footSep ), NULL );
   column->picture = IIF( instance->picture, xstrdup( instance->picture ), NULL );
   column->width = IIF( instance->width < 1, NIL, instance->width );
   for( int i = 0; i < 4; ++i )
      column->defColor[ i ] = IIF( instance->defColor[ i ] == 0, colors[ i ], instance->defColor[ i ] );
   column->colorBlock = instance->colorBlock;
   column->preBlock = instance->preBlock;
   column->postBlock = instance->postBlock;
   column->cargo = instance->cargo;

   return column;
}

// Release a TBColumn object and its texts; a column added to a TBrowse is released by TBrowseFree()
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

// Create a new TBColumn object; the block gives a text; instance NULL gives the defaults
TBColumn *TBColumnNewC( const char *heading, TBColumnBlockC block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'C', instance );

   column->block.c = block;

   return column;
}

// Create a new TBColumn object; the block gives a date; instance NULL gives the defaults
TBColumn *TBColumnNewD( const char *heading, TBColumnBlockD block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'D', instance );

   column->block.d = block;

   return column;
}

// Create a new TBColumn object; the block gives a logical value; instance NULL gives the defaults
TBColumn *TBColumnNewL( const char *heading, TBColumnBlockL block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'L', instance );

   column->block.l = block;

   return column;
}

// Create a new TBColumn object; the block gives a number; instance NULL gives the defaults
TBColumn *TBColumnNewN( const char *heading, TBColumnBlockN block, const TBColumnInstance *instance )
{
   TBColumn *column = tbcolumnNew( heading, 'N', instance );

   column->block.n = block;

   return column;
}

/* ---------------------------------------------------------------------------------------------
   TBColumn: instance variables
   --------------------------------------------------------------------------------------------- */

// Replace a text of the column by a copy of text; NULL gives standard, which may be NULL; the copy
// comes first, so text may be the old text itself
static void tbcolumnText( char **field, const char *text, const char *standard )
{
   const char *source = IIF( text, text, standard );
   char       *copy = source ? xstrdup( source ) : NULL;

   xfree( *field );
   *field = copy;
}

// The block of a column of type C; NULL with another type or no column
TBColumnBlockC TBColumnGetBlockC( const TBColumn *column )
{
   return IIF( column && column->type == 'C', column->block.c, NULL );
}

// The block of a column of type D; NULL with another type or no column
TBColumnBlockD TBColumnGetBlockD( const TBColumn *column )
{
   return IIF( column && column->type == 'D', column->block.d, NULL );
}

// The block of a column of type L; NULL with another type or no column
TBColumnBlockL TBColumnGetBlockL( const TBColumn *column )
{
   return IIF( column && column->type == 'L', column->block.l, NULL );
}

// The block of a column of type N; NULL with another type or no column
TBColumnBlockN TBColumnGetBlockN( const TBColumn *column )
{
   return IIF( column && column->type == 'N', column->block.n, NULL );
}

// The cargo of the column, the data of its block; NULL with no column
void *TBColumnGetCargo( const TBColumn *column )
{
   return IIF( column, column->cargo, NULL );
}

// The color block of the column; NULL: none or no column
TBColumnColorBlock TBColumnGetColorBlock( const TBColumn *column )
{
   return IIF( column, column->colorBlock, NULL );
}

// The separator of the column; NULL: the one of the TBrowse
const char *TBColumnGetColSep( const TBColumn *column )
{
   return IIF( column, column->colSep, NULL );
}

// The four default colors of the column, the numbers of the pairs in the colorSpec of the
// TBrowse, into colors; F with no column
xBool TBColumnGetDefColor( const TBColumn *column, int colors[ 4 ] )
{
   if( !column || !colors )
      return F;

   memcpy( colors, column->defColor, sizeof( column->defColor ) );

   return T;
}

// The footing of the column; NULL with no column
const char *TBColumnGetFooting( const TBColumn *column )
{
   return IIF( column, column->footing, NULL );
}

// The footing separator of the column; NULL: the one of the TBrowse
const char *TBColumnGetFootSep( const TBColumn *column )
{
   return IIF( column, column->footSep, NULL );
}

// The heading of the column; NULL with no column
const char *TBColumnGetHeading( const TBColumn *column )
{
   return IIF( column, column->heading, NULL );
}

// The heading separator of the column; NULL: the one of the TBrowse
const char *TBColumnGetHeadSep( const TBColumn *column )
{
   return IIF( column, column->headSep, NULL );
}

// The picture of the column; NULL: none
const char *TBColumnGetPicture( const TBColumn *column )
{
   return IIF( column, column->picture, NULL );
}

// The block that validates an edited value; NULL: none or no column
GetBlock TBColumnGetPostBlock( const TBColumn *column )
{
   return IIF( column, column->postBlock, NULL );
}

// The block that allows the editing; NULL: none or no column
GetBlock TBColumnGetPreBlock( const TBColumn *column )
{
   return IIF( column, column->preBlock, NULL );
}

// The type of the column, the type of the value of its block: 'C', 'D', 'L' or 'N'; 0 with no
// column (an extension: the type of a value in xBase is ValType())
char TBColumnGetType( const TBColumn *column )
{
   return IIF( column, column->type, 0 );
}

// The width of the column; NIL: from the heading, footing and values; NIL with no column
int TBColumnGetWidth( const TBColumn *column )
{
   return IIF( column, column->width, NIL );
}

// Set a block that gives a text; the column becomes of type C
xBool TBColumnSetBlockC( TBColumn *column, TBColumnBlockC block )
{
   if( !column )
      return F;

   column->type = 'C';
   column->block.c = block;

   return T;
}

// Set a block that gives a date; the column becomes of type D
xBool TBColumnSetBlockD( TBColumn *column, TBColumnBlockD block )
{
   if( !column )
      return F;

   column->type = 'D';
   column->block.d = block;

   return T;
}

// Set a block that gives a logical value; the column becomes of type L
xBool TBColumnSetBlockL( TBColumn *column, TBColumnBlockL block )
{
   if( !column )
      return F;

   column->type = 'L';
   column->block.l = block;

   return T;
}

// Set a block that gives a number; the column becomes of type N
xBool TBColumnSetBlockN( TBColumn *column, TBColumnBlockN block )
{
   if( !column )
      return F;

   column->type = 'N';
   column->block.n = block;

   return T;
}

// Set the cargo of the column, the data of its block; the library does not own it
xBool TBColumnSetCargo( TBColumn *column, void *cargo )
{
   if( !column )
      return F;

   column->cargo = cargo;

   return T;
}

// Set the color block of the column; NULL: none, the defColor of the column
xBool TBColumnSetColorBlock( TBColumn *column, TBColumnColorBlock block )
{
   if( !column )
      return F;

   column->colorBlock = block;

   return T;
}

// Set the separator of the column; NULL: the one of the TBrowse
xBool TBColumnSetColSep( TBColumn *column, const char *colSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->colSep, colSep, NULL );

   return T;
}

// Set the four default colors of the column, the numbers of the pairs in the colorSpec of the
// TBrowse: standard, selected, heading, footing
xBool TBColumnSetDefColor( TBColumn *column, const int colors[ 4 ] )
{
   if( !column || !colors )
      return F;

   memcpy( column->defColor, colors, sizeof( column->defColor ) );

   return T;
}

// Set the footing of the column; NULL: ""
xBool TBColumnSetFooting( TBColumn *column, const char *footing )
{
   if( !column )
      return F;

   tbcolumnText( &column->footing, footing, "" );

   return T;
}

// Set the footing separator of the column; NULL: the one of the TBrowse
xBool TBColumnSetFootSep( TBColumn *column, const char *footSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->footSep, footSep, NULL );

   return T;
}

// Set the heading of the column; NULL: ""
xBool TBColumnSetHeading( TBColumn *column, const char *heading )
{
   if( !column )
      return F;

   tbcolumnText( &column->heading, heading, "" );

   return T;
}

// Set the heading separator of the column; NULL: the one of the TBrowse
xBool TBColumnSetHeadSep( TBColumn *column, const char *headSep )
{
   if( !column )
      return F;

   tbcolumnText( &column->headSep, headSep, NULL );

   return T;
}

// Set the picture of the column; NULL: none
xBool TBColumnSetPicture( TBColumn *column, const char *picture )
{
   if( !column )
      return F;

   tbcolumnText( &column->picture, picture, NULL );

   return T;
}

// Set the block that validates an edited value; NULL: none
xBool TBColumnSetPostBlock( TBColumn *column, GetBlock block )
{
   if( !column )
      return F;

   column->postBlock = block;

   return T;
}

// Set the block that allows the editing; NULL: none
xBool TBColumnSetPreBlock( TBColumn *column, GetBlock block )
{
   if( !column )
      return F;

   column->preBlock = block;

   return T;
}

// Set the width of the column; NIL: from the heading, footing and values
xBool TBColumnSetWidth( TBColumn *column, int width )
{
   if( !column )
      return F;

   column->width = width;

   return T;
}

/* ---------------------------------------------------------------------------------------------
   TBColumn: methods
   --------------------------------------------------------------------------------------------- */

// Set a style of the column, from 1 to 4096, to setting T or F, or only read it with setting NIL;
// gives the setting of the style; a new style is F; F with no column or a style out of range;
// the styles only describe the column, the browse does not use them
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

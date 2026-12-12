#ifndef XDEV_TBCOLUMN_H
#define XDEV_TBCOLUMN_H

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct Get Get;
   typedef xBool ( *GetBlock )( Get *get );

   typedef struct TBColumn TBColumn;

   typedef const char *( *TBColumnBlockC )( TBColumn *column );
   typedef int ( *TBColumnBlockD )( TBColumn *column );
   typedef xBool ( *TBColumnBlockL )( TBColumn *column );
   typedef double ( *TBColumnBlockN )( TBColumn *column );

   typedef void ( *TBColumnColorBlock )( TBColumn *column, const ITEM *value, int colors[ 4 ] );

   typedef struct
   {
      const char        *footing;
      const char        *colSep;
      const char        *headSep;
      const char        *footSep;
      const char        *picture;
      int                width;
      int                defColor[ 4 ];
      TBColumnColorBlock colorBlock;
      GetBlock           preBlock;
      GetBlock           postBlock;
      void              *cargo;
   } TBColumnInstance;

   void               TBColumnFree( TBColumn *column );
   TBColumnBlockC     TBColumnGetBlockC( const TBColumn *column );
   TBColumnBlockD     TBColumnGetBlockD( const TBColumn *column );
   TBColumnBlockL     TBColumnGetBlockL( const TBColumn *column );
   TBColumnBlockN     TBColumnGetBlockN( const TBColumn *column );
   void              *TBColumnGetCargo( const TBColumn *column );
   TBColumnColorBlock TBColumnGetColorBlock( const TBColumn *column );
   const char        *TBColumnGetColSep( const TBColumn *column );
   xBool              TBColumnGetDefColor( const TBColumn *column, int colors[ 4 ] );
   const char        *TBColumnGetFooting( const TBColumn *column );
   const char        *TBColumnGetFootSep( const TBColumn *column );
   const char        *TBColumnGetHeading( const TBColumn *column );
   const char        *TBColumnGetHeadSep( const TBColumn *column );
   const char        *TBColumnGetPicture( const TBColumn *column );
   GetBlock           TBColumnGetPostBlock( const TBColumn *column );
   GetBlock           TBColumnGetPreBlock( const TBColumn *column );
   char               TBColumnGetType( const TBColumn *column );
   int                TBColumnGetWidth( const TBColumn *column );
   TBColumn          *TBColumnNewC( const char *heading, TBColumnBlockC block, const TBColumnInstance *instance );
   TBColumn          *TBColumnNewD( const char *heading, TBColumnBlockD block, const TBColumnInstance *instance );
   TBColumn          *TBColumnNewL( const char *heading, TBColumnBlockL block, const TBColumnInstance *instance );
   TBColumn          *TBColumnNewN( const char *heading, TBColumnBlockN block, const TBColumnInstance *instance );
   xBool              TBColumnSetBlockC( TBColumn *column, TBColumnBlockC block );
   xBool              TBColumnSetBlockD( TBColumn *column, TBColumnBlockD block );
   xBool              TBColumnSetBlockL( TBColumn *column, TBColumnBlockL block );
   xBool              TBColumnSetBlockN( TBColumn *column, TBColumnBlockN block );
   xBool              TBColumnSetCargo( TBColumn *column, void *cargo );
   xBool              TBColumnSetColorBlock( TBColumn *column, TBColumnColorBlock block );
   xBool              TBColumnSetColSep( TBColumn *column, const char *colSep );
   xBool              TBColumnSetDefColor( TBColumn *column, const int colors[ 4 ] );
   xBool              TBColumnSetFooting( TBColumn *column, const char *footing );
   xBool              TBColumnSetFootSep( TBColumn *column, const char *footSep );
   xBool              TBColumnSetHeading( TBColumn *column, const char *heading );
   xBool              TBColumnSetHeadSep( TBColumn *column, const char *headSep );
   xBool              TBColumnSetPicture( TBColumn *column, const char *picture );
   xBool              TBColumnSetPostBlock( TBColumn *column, GetBlock block );
   xBool              TBColumnSetPreBlock( TBColumn *column, GetBlock block );
   xBool              TBColumnSetStyle( TBColumn *column, int style, int setting );
   xBool              TBColumnSetWidth( TBColumn *column, int width );

#ifdef __cplusplus
}
#endif

#endif

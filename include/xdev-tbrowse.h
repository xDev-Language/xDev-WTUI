#ifndef XDEV_TBROWSE_H
#define XDEV_TBROWSE_H

#define TBR_EXIT      -1
#define TBR_CONTINUE  0
#define TBR_EXCEPTION 1

#define TBR_APPEND    1
#define TBR_APPENDING 2
#define TBR_MODIFY    3
#define TBR_MOVE      4
#define TBR_SIZE      5
#define TBR_CUSTOM    6

#define TBC_READWRITE 1
#define TBC_MOVE      2
#define TBC_SIZE      3
#define TBC_CUSTOM    4

#include "xdev-tbcolumn.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct TBrowse TBrowse;

   typedef void ( *TBrowseGoBlock )( TBrowse *browse );
   typedef int ( *TBrowseSkipBlock )( TBrowse *browse, int rows );

   typedef int ( *TBrowseKeyBlock )( TBrowse *browse, int key );

   typedef struct
   {
      const char      *colorSpec;
      const char      *border;
      const char      *colSep;
      const char      *headSep;
      const char      *footSep;
      const char      *message;
      int              freeze;
      int              rowPos;
      int              colPos;
      TBrowseGoBlock   goTopBlock;
      TBrowseGoBlock   goBottomBlock;
      TBrowseSkipBlock skipBlock;
      void            *cargo;
   } TBrowseInstance;

   xBool            TBrowseAddColumn( TBrowse *browse, TBColumn *column );
   int              TBrowseApplyKey( TBrowse *browse, int key );
   xBool            TBrowseColorRect( TBrowse *browse, const int rect[ 4 ], const int colors[ 2 ] );
   int              TBrowseColWidth( TBrowse *browse, int column );
   xBool            TBrowseConfigure( TBrowse *browse );
   xBool            TBrowseDeHilite( TBrowse *browse );
   TBColumn        *TBrowseDelColumn( TBrowse *browse, int position );
   xBool            TBrowseDown( TBrowse *browse );
   xBool            TBrowseEnd( TBrowse *browse );
   xBool            TBrowseForceStable( TBrowse *browse );
   void             TBrowseFree( TBrowse *browse );
   xBool            TBrowseGetAutoLite( const TBrowse *browse );
   const char      *TBrowseGetBorder( const TBrowse *browse );
   void            *TBrowseGetCargo( const TBrowse *browse );
   int              TBrowseGetColCount( const TBrowse *browse );
   const char      *TBrowseGetColorSpec( const TBrowse *browse );
   int              TBrowseGetColPos( const TBrowse *browse );
   const char      *TBrowseGetColSep( const TBrowse *browse );
   TBColumn        *TBrowseGetColumn( const TBrowse *browse, int position );
   const char      *TBrowseGetFootSep( const TBrowse *browse );
   int              TBrowseGetFreeze( const TBrowse *browse );
   TBrowseGoBlock   TBrowseGetGoBottomBlock( const TBrowse *browse );
   TBrowseGoBlock   TBrowseGetGoTopBlock( const TBrowse *browse );
   const char      *TBrowseGetHeadSep( const TBrowse *browse );
   xBool            TBrowseGetHitBottom( const TBrowse *browse );
   xBool            TBrowseGetHitTop( const TBrowse *browse );
   TBrowseKeyBlock  TBrowseGetKey( const TBrowse *browse, int key );
   int              TBrowseGetLeftVisible( const TBrowse *browse );
   int              TBrowseGetMColPos( const TBrowse *browse );
   const char      *TBrowseGetMessage( const TBrowse *browse );
   int              TBrowseGetMRowPos( const TBrowse *browse );
   int              TBrowseGetNBottom( const TBrowse *browse );
   int              TBrowseGetNLeft( const TBrowse *browse );
   int              TBrowseGetNRight( const TBrowse *browse );
   int              TBrowseGetNTop( const TBrowse *browse );
   int              TBrowseGetRightVisible( const TBrowse *browse );
   int              TBrowseGetRowCount( const TBrowse *browse );
   int              TBrowseGetRowPos( const TBrowse *browse );
   TBrowseSkipBlock TBrowseGetSkipBlock( const TBrowse *browse );
   xBool            TBrowseGetStable( const TBrowse *browse );
   xBool            TBrowseGoBottom( TBrowse *browse );
   xBool            TBrowseGoTop( TBrowse *browse );
   xBool            TBrowseHilite( TBrowse *browse );
   int              TBrowseHitTest( TBrowse *browse, int row, int col );
   xBool            TBrowseHome( TBrowse *browse );
   TBColumn        *TBrowseInsColumn( TBrowse *browse, int position, TBColumn *column );
   xBool            TBrowseInvalidate( TBrowse *browse );
   xBool            TBrowseLeft( TBrowse *browse );
   TBrowse         *TBrowseNew( int top, int left, int bottom, int right, const TBrowseInstance *instance );
   xBool            TBrowsePageDown( TBrowse *browse );
   xBool            TBrowsePageUp( TBrowse *browse );
   xBool            TBrowsePanEnd( TBrowse *browse );
   xBool            TBrowsePanHome( TBrowse *browse );
   xBool            TBrowsePanLeft( TBrowse *browse );
   xBool            TBrowsePanRight( TBrowse *browse );
   xBool            TBrowseRefreshAll( TBrowse *browse );
   xBool            TBrowseRefreshCurrent( TBrowse *browse );
   xBool            TBrowseRight( TBrowse *browse );
   xBool            TBrowseSetAutoLite( TBrowse *browse, xBool autoLite );
   xBool            TBrowseSetBorder( TBrowse *browse, const char *border );
   xBool            TBrowseSetCargo( TBrowse *browse, void *cargo );
   xBool            TBrowseSetColorSpec( TBrowse *browse, const char *colorSpec );
   xBool            TBrowseSetColPos( TBrowse *browse, int colPos );
   xBool            TBrowseSetColSep( TBrowse *browse, const char *colSep );
   TBColumn        *TBrowseSetColumn( TBrowse *browse, int position, TBColumn *column );
   xBool            TBrowseSetFootSep( TBrowse *browse, const char *footSep );
   xBool            TBrowseSetFreeze( TBrowse *browse, int freeze );
   xBool            TBrowseSetGoBottomBlock( TBrowse *browse, TBrowseGoBlock block );
   xBool            TBrowseSetGoTopBlock( TBrowse *browse, TBrowseGoBlock block );
   xBool            TBrowseSetHeadSep( TBrowse *browse, const char *headSep );
   xBool            TBrowseSetHitBottom( TBrowse *browse, xBool hitBottom );
   xBool            TBrowseSetHitTop( TBrowse *browse, xBool hitTop );
   TBrowseKeyBlock  TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block );
   xBool            TBrowseSetMessage( TBrowse *browse, const char *message );
   xBool            TBrowseSetNBottom( TBrowse *browse, int nBottom );
   xBool            TBrowseSetNLeft( TBrowse *browse, int nLeft );
   xBool            TBrowseSetNRight( TBrowse *browse, int nRight );
   xBool            TBrowseSetNTop( TBrowse *browse, int nTop );
   xBool            TBrowseSetRowPos( TBrowse *browse, int rowPos );
   xBool            TBrowseSetSkipBlock( TBrowse *browse, TBrowseSkipBlock block );
   xBool            TBrowseSetStable( TBrowse *browse, xBool stable );
   xBool            TBrowseSetStyle( TBrowse *browse, int style, int setting );
   xBool            TBrowseStabilize( TBrowse *browse );
   xBool            TBrowseUp( TBrowse *browse );

#ifdef __cplusplus
}
#endif

#endif

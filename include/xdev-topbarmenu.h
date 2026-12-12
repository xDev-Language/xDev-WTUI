#ifndef XDEV_TOPBARMENU_H
#define XDEV_TOPBARMENU_H

#include "xdev-menuitem.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct TopBarMenu TopBarMenu;

   typedef struct
   {
      const char *colorSpec;
      void       *cargo;
   } TopBarInstance;

   xBool       TopBarAddItem( TopBarMenu *topBar, MenuItem *item );
   xBool       TopBarDelItem( TopBarMenu *topBar, int position );
   xBool       TopBarDisplay( TopBarMenu *topBar );
   void        TopBarFree( TopBarMenu *topBar );
   int         TopBarGetAccel( const TopBarMenu *topBar, int key );
   void       *TopBarGetCargo( const TopBarMenu *topBar );
   const char *TopBarGetColorSpec( const TopBarMenu *topBar );
   int         TopBarGetCurrent( const TopBarMenu *topBar );
   int         TopBarGetFirst( const TopBarMenu *topBar );
   MenuItem   *TopBarGetItem( const TopBarMenu *topBar, int position );
   int         TopBarGetItemCount( const TopBarMenu *topBar );
   int         TopBarGetLast( const TopBarMenu *topBar );
   int         TopBarGetLeft( const TopBarMenu *topBar );
   int         TopBarGetNext( const TopBarMenu *topBar );
   int         TopBarGetPrev( const TopBarMenu *topBar );
   int         TopBarGetRight( const TopBarMenu *topBar );
   int         TopBarGetRow( const TopBarMenu *topBar );
   int         TopBarGetShortct( const TopBarMenu *topBar, int key );
   int         TopBarHitTest( const TopBarMenu *topBar, int row, int col );
   xBool       TopBarInsItem( TopBarMenu *topBar, int position, MenuItem *item );
   TopBarMenu *TopBarNew( int row, int left, int right, const TopBarInstance *instance );
   MenuItem   *TopBarRemoveItem( TopBarMenu *topBar, int position );
   MenuItem   *TopBarReplaceItem( TopBarMenu *topBar, int position, MenuItem *item );
   xBool       TopBarSelect( TopBarMenu *topBar, int position );
   xBool       TopBarSetCargo( TopBarMenu *topBar, void *cargo );
   xBool       TopBarSetColorSpec( TopBarMenu *topBar, const char *colorSpec );
   xBool       TopBarSetCurrent( TopBarMenu *topBar, int current );
   xBool       TopBarSetItem( TopBarMenu *topBar, int position, MenuItem *item );
   xBool       TopBarSetLeft( TopBarMenu *topBar, int left );
   xBool       TopBarSetRight( TopBarMenu *topBar, int right );
   xBool       TopBarSetRow( TopBarMenu *topBar, int row );

#ifdef __cplusplus
}
#endif

#endif

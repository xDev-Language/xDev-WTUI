#ifndef XDEV_POPUPMENU_H
#define XDEV_POPUPMENU_H

#include "xdev-menuitem.h"

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct PopUpMenu PopUpMenu;

#define SEPARATOR_DOUBLE        "╠═╣"
#define SEPARATOR_SINGLE        "├" MENU_SEPARATOR "┤"
#define SEPARATOR_DOUBLE_SINGLE "╟" MENU_SEPARATOR "╢"

   typedef struct
   {
      const char *border;
      const char *colorSpec;
      void       *cargo;
   } PopUpInstance;

   xBool       PopUpAddItem( PopUpMenu *popUp, MenuItem *item );
   xBool       PopUpClose( PopUpMenu *popUp, int closeChild );
   xBool       PopUpDelItem( PopUpMenu *popUp, int position );
   xBool       PopUpDisplay( PopUpMenu *popUp );
   void        PopUpFree( PopUpMenu *popUp );
   int         PopUpGetAccel( const PopUpMenu *popUp, int key );
   const char *PopUpGetBorder( const PopUpMenu *popUp );
   int         PopUpGetBottom( const PopUpMenu *popUp );
   void       *PopUpGetCargo( const PopUpMenu *popUp );
   const char *PopUpGetColorSpec( const PopUpMenu *popUp );
   int         PopUpGetCurrent( const PopUpMenu *popUp );
   int         PopUpGetFirst( const PopUpMenu *popUp );
   MenuItem   *PopUpGetItem( const PopUpMenu *popUp, int position );
   int         PopUpGetItemCount( const PopUpMenu *popUp );
   int         PopUpGetLast( const PopUpMenu *popUp );
   int         PopUpGetLeft( const PopUpMenu *popUp );
   int         PopUpGetNext( const PopUpMenu *popUp );
   int         PopUpGetPrev( const PopUpMenu *popUp );
   int         PopUpGetRight( const PopUpMenu *popUp );
   int         PopUpGetShortct( const PopUpMenu *popUp, int key );
   int         PopUpGetTop( const PopUpMenu *popUp );
   int         PopUpGetWidth( const PopUpMenu *popUp );
   int         PopUpHitTest( const PopUpMenu *popUp, int row, int col );
   xBool       PopUpInsItem( PopUpMenu *popUp, int position, MenuItem *item );
   xBool       PopUpIsOpen( const PopUpMenu *popUp );
   PopUpMenu  *PopUpNew( int top, int left, int bottom, int right, const PopUpInstance *instance );
   xBool       PopUpOpen( PopUpMenu *popUp );
   MenuItem   *PopUpRemoveItem( PopUpMenu *popUp, int position );
   MenuItem   *PopUpReplaceItem( PopUpMenu *popUp, int position, MenuItem *item );
   xBool       PopUpSelect( PopUpMenu *popUp, int position );
   xBool       PopUpSetBorder( PopUpMenu *popUp, const char *border );
   xBool       PopUpSetBottom( PopUpMenu *popUp, int bottom );
   xBool       PopUpSetCargo( PopUpMenu *popUp, void *cargo );
   xBool       PopUpSetColorSpec( PopUpMenu *popUp, const char *colorSpec );
   xBool       PopUpSetItem( PopUpMenu *popUp, int position, MenuItem *item );
   xBool       PopUpSetLeft( PopUpMenu *popUp, int left );
   xBool       PopUpSetRight( PopUpMenu *popUp, int right );
   xBool       PopUpSetTop( PopUpMenu *popUp, int top );

#ifdef __cplusplus
}
#endif

#endif

#ifndef XDEV_MENUITEM_H
#define XDEV_MENUITEM_H

#ifdef __cplusplus
extern "C"
{
#endif

   typedef struct MenuItem  MenuItem;
   typedef struct PopUpMenu PopUpMenu;

   typedef void ( *MenuItemBlock )( MenuItem *item );

#define MENU_SEPARATOR "─"

   typedef struct
   {
      xBool       checked;
      const char *style;
      void       *cargo;
   } MenuItemInstance;

   void          MenuItemFree( MenuItem *item );
   MenuItemBlock MenuItemGetBlock( const MenuItem *item );
   const char   *MenuItemGetCaption( const MenuItem *item );
   void         *MenuItemGetCargo( const MenuItem *item );
   xBool         MenuItemGetChecked( const MenuItem *item );
   xBool         MenuItemGetEnabled( const MenuItem *item );
   int           MenuItemGetId( const MenuItem *item );
   const char   *MenuItemGetMessage( const MenuItem *item );
   PopUpMenu    *MenuItemGetPopUp( const MenuItem *item );
   int           MenuItemGetShortcut( const MenuItem *item );
   const char   *MenuItemGetStyle( const MenuItem *item );
   xBool         MenuItemIsPopUp( const MenuItem *item );
   MenuItem     *MenuItemNewB( const char *caption, MenuItemBlock block, int shortcut, const char *message, int id,
                               const MenuItemInstance *instance );
   MenuItem     *MenuItemNewO( const char *caption, PopUpMenu *popUp, int shortcut, const char *message, int id,
                               const MenuItemInstance *instance );
   PopUpMenu    *MenuItemRemovePopUp( MenuItem *item );
   xBool         MenuItemSetBlock( MenuItem *item, MenuItemBlock block );
   xBool         MenuItemSetCaption( MenuItem *item, const char *caption );
   xBool         MenuItemSetCargo( MenuItem *item, void *cargo );
   xBool         MenuItemSetChecked( MenuItem *item, xBool checked );
   xBool         MenuItemSetEnabled( MenuItem *item, xBool enabled );
   xBool         MenuItemSetId( MenuItem *item, int id );
   xBool         MenuItemSetMessage( MenuItem *item, const char *message );
   xBool         MenuItemSetPopUp( MenuItem *item, PopUpMenu *popUp );
   xBool         MenuItemSetShortcut( MenuItem *item, int shortcut );
   xBool         MenuItemSetStyle( MenuItem *item, const char *style );

#ifdef __cplusplus
}
#endif

#endif

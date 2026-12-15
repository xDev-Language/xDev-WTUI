#include "xdev-core.h"
#include "xdev-screen.h"
#include "xdev-button.h"
#include "xdev-classes-internal.h"
#include "xdev-menuitem.h"

#define MENUITEM_STYLE "√►"

static MenuItem *menuitemNew( const char *caption, MenuItemBlock block, PopUpMenu *popUp, int shortcut, const char *message, int id,
                              const MenuItemInstance *instance )
{
   static const MenuItemInstance standard;
   MenuItem                     *item;
   xBool                         separator;

   if( !caption )
      return NULL;

   separator = strcmp( caption, MENU_SEPARATOR ) == 0;
   if( ( !separator && !block && !popUp ) || ( separator && popUp ) )
      return NULL;

   if( !instance )
      instance = &standard;

   item           = xgrabz( sizeof( MenuItem ) );
   item->caption  = xstrdup( caption );
   item->message  = xstrdup( IIF( message, message, "" ) );
   item->style    = xstrdup( IIF( instance->style && classesLength( instance->style ) == 2, instance->style, MENUITEM_STYLE ) );
   item->shortcut = IIF( shortcut == NIL, 0, shortcut );
   item->id       = IIF( id == NIL, 0, id );
   item->checked  = IIF( instance->checked, T, F );
   item->enabled  = !separator;
   item->cargo    = instance->cargo;
   if( !separator )
   {
      item->block = block;
      item->popUp = popUp;
   }

   return item;
}

void MenuItemFree( MenuItem *item )
{
   if( !item )
      return;

   PopUpFree( item->popUp );
   xfree( item->caption );
   xfree( item->message );
   xfree( item->style );
   xfree( item );
}

MenuItem *MenuItemNewB( const char *caption, MenuItemBlock block, int shortcut, const char *message, int id,
                        const MenuItemInstance *instance )
{
   return menuitemNew( caption, block, NULL, shortcut, message, id, instance );
}

MenuItem *MenuItemNewO( const char *caption, PopUpMenu *popUp, int shortcut, const char *message, int id, const MenuItemInstance *instance )
{
   return menuitemNew( caption, NULL, popUp, shortcut, message, id, instance );
}

static xBool menuitemIsSeparator( const MenuItem *item )
{
   return strcmp( item->caption, MENU_SEPARATOR ) == 0;
}

MenuItemBlock MenuItemGetBlock( const MenuItem *item )
{
   return item ? item->block : NULL;
}

const char *MenuItemGetCaption( const MenuItem *item )
{
   return item ? item->caption : NULL;
}

void *MenuItemGetCargo( const MenuItem *item )
{
   return item ? item->cargo : NULL;
}

xBool MenuItemGetChecked( const MenuItem *item )
{
   return item ? item->checked : F;
}

xBool MenuItemGetEnabled( const MenuItem *item )
{
   return item ? item->enabled : F;
}

int MenuItemGetId( const MenuItem *item )
{
   return item ? item->id : 0;
}

const char *MenuItemGetMessage( const MenuItem *item )
{
   return item ? item->message : NULL;
}

PopUpMenu *MenuItemGetPopUp( const MenuItem *item )
{
   return item ? item->popUp : NULL;
}

int MenuItemGetShortcut( const MenuItem *item )
{
   return item ? item->shortcut : 0;
}

const char *MenuItemGetStyle( const MenuItem *item )
{
   return item ? item->style : NULL;
}

xBool MenuItemIsPopUp( const MenuItem *item )
{
   return item ? item->popUp != NULL : F;
}

PopUpMenu *MenuItemRemovePopUp( MenuItem *item )
{
   PopUpMenu *popUp;

   if( !item )
      return NULL;

   popUp       = item->popUp;
   item->popUp = NULL;

   return popUp;
}

xBool MenuItemSetBlock( MenuItem *item, MenuItemBlock block )
{
   if( !item || !block || menuitemIsSeparator( item ) )
      return F;

   PopUpFree( item->popUp );
   item->popUp = NULL;
   item->block = block;

   return T;
}

xBool MenuItemSetCaption( MenuItem *item, const char *caption )
{
   if( !item )
      return F;

   classesText( &item->caption, caption, "" );
   if( menuitemIsSeparator( item ) )
   {
      PopUpFree( item->popUp );
      item->popUp   = NULL;
      item->block   = NULL;
      item->enabled = F;
   }

   return T;
}

xBool MenuItemSetCargo( MenuItem *item, void *cargo )
{
   if( !item )
      return F;

   item->cargo = cargo;

   return T;
}

xBool MenuItemSetChecked( MenuItem *item, xBool checked )
{
   if( !item )
      return F;

   item->checked = checked;

   return T;
}

xBool MenuItemSetEnabled( MenuItem *item, xBool enabled )
{
   if( !item )
      return F;

   item->enabled = enabled;

   return T;
}

xBool MenuItemSetId( MenuItem *item, int id )
{
   if( !item )
      return F;

   item->id = id;

   return T;
}

xBool MenuItemSetMessage( MenuItem *item, const char *message )
{
   if( !item )
      return F;

   classesText( &item->message, message, "" );

   return T;
}

xBool MenuItemSetPopUp( MenuItem *item, PopUpMenu *popUp )
{
   if( !item || !popUp || menuitemIsSeparator( item ) )
      return F;

   if( popUp != item->popUp )
   {
      PopUpFree( item->popUp );
      item->popUp = popUp;
   }
   item->block = NULL;

   return T;
}

xBool MenuItemSetShortcut( MenuItem *item, int shortcut )
{
   if( !item )
      return F;

   item->shortcut = shortcut;

   return T;
}

xBool MenuItemSetStyle( MenuItem *item, const char *style )
{
   if( !item || ( style && classesLength( style ) != 2 ) )
      return F;

   classesText( &item->style, style, MENUITEM_STYLE );

   return T;
}

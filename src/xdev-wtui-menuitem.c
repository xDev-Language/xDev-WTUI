/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-menuitem.c
 *
 */

#include "xdev-wtui-classes-internal.h"

/* The default style of xBase: the check mark and the mark of a submenu */
#define MENUITEM_STYLE "√►"

/* ---------------------------------------------------------------------------------------------
   MenuItem: creating and freeing
   --------------------------------------------------------------------------------------------- */

// Create a MenuItem with a block or a submenu; a separator takes neither and is disabled;
// instance NULL, or its NULL texts and F, keep the defaults (a style not of 2 characters gives
// the default style); NULL when the caption is NULL, an item that is not a separator has no
// block and no submenu, or a separator gets a submenu (the caller keeps it)
static MenuItem *menuitemNew( const char *caption, MenuItemBlock block, PopUpMenu *popUp, int shortcut, const char *message, int id, const MenuItemInstance *instance )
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

   item = xgrabz( sizeof( MenuItem ) );
   item->caption = xstrdup( caption );
   item->message = xstrdup( IIF( message, message, "" ) );
   item->style = xstrdup( IIF( instance->style && classesLength( instance->style ) == 2, instance->style, MENUITEM_STYLE ) );
   item->shortcut = IIF( shortcut == NIL, 0, shortcut );
   item->id = IIF( id == NIL, 0, id );
   item->checked = IIF( instance->checked, T, F );
   item->enabled = !separator;
   item->cargo = instance->cargo;
   if( !separator )
   {
      item->block = block;
      item->popUp = popUp;
   }

   return item;
}

// Release a MenuItem object, its texts and its submenu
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

// Create a new MenuItem that calls block when it is selected; the caption MENU_SEPARATOR makes
// a separator, which needs no block; shortcut and id NIL give 0, message NULL gives "", instance
// NULL the defaults
MenuItem *MenuItemNewB( const char *caption, MenuItemBlock block, int shortcut, const char *message, int id, const MenuItemInstance *instance )
{
   return menuitemNew( caption, block, NULL, shortcut, message, id, instance );
}

// Create a new MenuItem that opens the submenu popUp; the item owns the submenu and
// MenuItemFree() releases it; the caption MENU_SEPARATOR makes a separator, which takes no
// submenu (popUp NULL); instance NULL gives the defaults; NULL leaves popUp with the caller
MenuItem *MenuItemNewO( const char *caption, PopUpMenu *popUp, int shortcut, const char *message, int id, const MenuItemInstance *instance )
{
   return menuitemNew( caption, NULL, popUp, shortcut, message, id, instance );
}

/* ---------------------------------------------------------------------------------------------
   MenuItem: instance variables
   --------------------------------------------------------------------------------------------- */

// T when the caption of the item is MENU_SEPARATOR
static xBool menuitemIsSeparator( const MenuItem *item )
{
   return strcmp( item->caption, MENU_SEPARATOR ) == 0;
}

// The block called when the item is selected; NULL with a submenu, a separator or no item
MenuItemBlock MenuItemGetBlock( const MenuItem *item )
{
   return item ? item->block : NULL;
}

// The caption of the item; '&' marks the accelerator key; NULL with no item
const char *MenuItemGetCaption( const MenuItem *item )
{
   return item ? item->caption : NULL;
}

// The cargo of the item; NULL with no item
void *MenuItemGetCargo( const MenuItem *item )
{
   return item ? item->cargo : NULL;
}

// T when the item shows the check mark
xBool MenuItemGetChecked( const MenuItem *item )
{
   return item ? item->checked : F;
}

// T when the item can be selected
xBool MenuItemGetEnabled( const MenuItem *item )
{
   return item ? item->enabled : F;
}

// The number that identifies the item; 0 with no item
int MenuItemGetId( const MenuItem *item )
{
   return item ? item->id : 0;
}

// The message shown when the item is current; NULL with no item
const char *MenuItemGetMessage( const MenuItem *item )
{
   return item ? item->message : NULL;
}

// The submenu opened when the item is selected; NULL with a block, a separator or no item
PopUpMenu *MenuItemGetPopUp( const MenuItem *item )
{
   return item ? item->popUp : NULL;
}

// The key that selects the item from anywhere in the menu; 0 with none or no item
int MenuItemGetShortcut( const MenuItem *item )
{
   return item ? item->shortcut : 0;
}

// The style of the item: the check mark and the mark of a submenu; NULL with no item
const char *MenuItemGetStyle( const MenuItem *item )
{
   return item ? item->style : NULL;
}

// T when the item opens a submenu
xBool MenuItemIsPopUp( const MenuItem *item )
{
   return item ? item->popUp != NULL : F;
}

// Make the item call block when it is selected; a submenu of the item is released; F for a
// NULL block or a separator
xBool MenuItemSetBlock( MenuItem *item, MenuItemBlock block )
{
   if( !item || !block || menuitemIsSeparator( item ) )
      return F;

   PopUpFree( item->popUp );
   item->popUp = NULL;
   item->block = block;

   return T;
}

// Set the caption of the item (NULL: ""); MENU_SEPARATOR makes the item a disabled separator
// and releases its block and submenu
xBool MenuItemSetCaption( MenuItem *item, const char *caption )
{
   if( !item )
      return F;

   classesText( &item->caption, caption, "" );
   if( menuitemIsSeparator( item ) )
   {
      PopUpFree( item->popUp );
      item->popUp = NULL;
      item->block = NULL;
      item->enabled = F;
   }

   return T;
}

// Set the cargo of the item
xBool MenuItemSetCargo( MenuItem *item, void *cargo )
{
   if( !item )
      return F;

   item->cargo = cargo;

   return T;
}

// Show or hide the check mark of the item
xBool MenuItemSetChecked( MenuItem *item, xBool checked )
{
   if( !item )
      return F;

   item->checked = checked;

   return T;
}

// Allow or deny selecting the item
xBool MenuItemSetEnabled( MenuItem *item, xBool enabled )
{
   if( !item )
      return F;

   item->enabled = enabled;

   return T;
}

// Set the number that identifies the item
xBool MenuItemSetId( MenuItem *item, int id )
{
   if( !item )
      return F;

   item->id = id;

   return T;
}

// Set the message shown when the item is current (NULL: "")
xBool MenuItemSetMessage( MenuItem *item, const char *message )
{
   if( !item )
      return F;

   classesText( &item->message, message, "" );

   return T;
}

// Make the item open the submenu popUp; the item owns it and releases the old submenu; F for a
// NULL submenu or a separator, and then the caller keeps popUp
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

// Set the key that selects the item from anywhere in the menu (0: none)
xBool MenuItemSetShortcut( MenuItem *item, int shortcut )
{
   if( !item )
      return F;

   item->shortcut = shortcut;

   return T;
}

// Set the style of the item: 2 characters, the check mark and the mark of a submenu (NULL: the
// default "√►"); F for another length
xBool MenuItemSetStyle( MenuItem *item, const char *style )
{
   if( !item || ( style && classesLength( style ) != 2 ) )
      return F;

   classesText( &item->style, style, MENUITEM_STYLE );

   return T;
}

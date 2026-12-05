/*
 * $DOC$
 * $NAME$
 * MenuItemNewB
 *
 * $ONELINER$
 * Create a menu item that calls a block
 *
 * $SYNTAX$
 * MenuItem     *MenuItemNewB( const char *caption, MenuItemBlock block, int shortcut, const char *message, int id, const MenuItemInstance *instance );
 *
 * $ARGUMENTS$
 * `caption`  - the menu text. `&` marks the following character as the accelerator. `MENU_SEPARATOR` creates a separator. `NULL` is invalid.
 * `block`    - a C function that receives the item when it is selected. A separator ignores this argument and accepts `NULL`.
 * `shortcut` - the key code that activates the item, or `NIL` or `0` for no shortcut.
 * `message`  - the text shown when the item is current, or `NULL` for an empty string.
 * `id`       - the number that identifies the item, or `NIL` for `0`.
 * `instance`
 *
 * $RETURNS$
 * The new MenuItem object, or NULL when caption is NULL or a regular item has a NULL block. Release it with MenuItemFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. Use `MenuItemNewB()` for a callback and `MenuItemNewO()` for a submenu. The C constructors take separate types for the two values accepted by the xBase constructor. The callback receives the item and can read application data with `MenuItemGetCargo()`.
 *
 * The constructor copies the caption, message and style. A regular item starts enabled. Set `checked` in the instance structure to start checked. A separator starts disabled and has no block.
 *
 * $INSTANCE$
 * MenuItemInstance
 * `checked` - Initial checked state. Defaults to `F`.
 * `style`   - Two UTF-8 characters for the check mark and submenu indicator. `NULL` or a different length uses `"√►"`.
 * `cargo`   - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * MenuItemNewO, MenuItemSetBlock, MenuItemGetCargo, MenuItemFree
 *
 * $DOCEND$
 */

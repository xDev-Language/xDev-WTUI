/*
 * $DOC$
 * $NAME$
 * ButtonBarNew
 *
 * $ONELINER$
 * Create a button bar for the last terminal row
 *
 * $SYNTAX$
 * ButtonBar  *ButtonBarNew( const ButtonBarInstance *instance );
 *
 * $ARGUMENTS$
 * `instance`
 *
 * $RETURNS$
 * The new ButtonBar object. Release it with ButtonBarFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. The bar starts empty, with no button highlighted. Display and hit testing use the current screen size. The bar spans the last row from column `0` through `MaxCol()`.
 *
 * Create actions with `MenuItemNewB()` and add them with `ButtonBarAddItem()`. Draw the bar with `ButtonBarDisplay()` and pass input events to `ButtonBarApplyKey()` from the application's event loop.
 *
 * $INSTANCE$
 * ButtonBarInstance
 * `colorSpec` - five display colors for normal and highlighted captions and shortcuts, and disabled buttons. `NULL` uses the defaults derived from `SetColor()`.
 * `cargo`     - application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * ButtonBarAddItem, ButtonBarDisplay, ButtonBarApplyKey, ButtonBarFree, MenuItemNewB
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * ButtonBarGetItem
 *
 * $ONELINER$
 * Return the menu item at a given button position
 *
 * $SYNTAX$
 * MenuItem   *ButtonBarGetItem( const ButtonBar *buttonBar, int position );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 * `position`  - the one-based position of an existing item.
 *
 * $RETURNS$
 * The menu item at position, or NULL if position is outside the bar or the object is NULL.
 *
 * $DESCRIPTION$
 * The bar retains ownership of the returned item. Use the `MenuItem` setters to change its caption, shortcut or enabled state, then call `ButtonBarDisplay()` when you want to redraw.
 *
 * $SEEALSO$
 * ButtonBarAddItem, ButtonBarGetItemCount, MenuItemSetCaption, MenuItemSetShortcut, MenuItemSetEnabled
 *
 * $DOCEND$
 */

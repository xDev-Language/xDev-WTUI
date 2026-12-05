/*
 * $DOC$
 * $NAME$
 * ButtonBarFree
 *
 * $ONELINER$
 * Release a button bar and the items it owns
 *
 * $SYNTAX$
 * void        ButtonBarFree( ButtonBar *buttonBar );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Freeing the bar releases each added menu item and the stored color specification. The application manages the lifetime of the data pointed to by the bar's cargo.
 *
 * $SEEALSO$
 * ButtonBarNew, ButtonBarAddItem, ButtonBarSetCargo, MenuItemFree
 *
 * $DOCEND$
 */

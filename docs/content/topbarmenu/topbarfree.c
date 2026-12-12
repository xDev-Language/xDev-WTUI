/*
 * $DOC$
 * $NAME$
 * TopBarFree
 *
 * $ONELINER$
 * Release a top bar menu, its items and their submenus
 *
 * $SYNTAX$
 * void        TopBarFree( TopBarMenu *topBar );
 *
 * $ARGUMENTS$
 * `topBar` - the menu to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Freeing the bar releases its stored color specification and every menu item it owns. The application manages the lifetime of the data pointed to by the bar's cargo.
 *
 * $SEEALSO$
 * TopBarNew, TopBarGetCargo, MenuItemFree, PopUpFree
 *
 * $DOCEND$
 */

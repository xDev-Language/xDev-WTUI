/*
 * $DOC$
 * $NAME$
 * PopUpFree
 *
 * $ONELINER$
 * Release a pop-up menu, its items and their submenus
 *
 * $SYNTAX$
 * void        PopUpFree( PopUpMenu *popUp );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Close an open menu with `PopUpClose()` before freeing it to restore the saved screen region. Freeing the menu releases the saved screen buffer and the stored texts. The application manages the lifetime of the data pointed to by the menu's cargo.
 *
 * $SEEALSO$
 * PopUpNew, PopUpClose, PopUpGetCargo, MenuItemFree
 *
 * $DOCEND$
 */

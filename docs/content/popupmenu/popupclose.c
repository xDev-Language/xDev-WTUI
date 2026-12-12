/*
 * $DOC$
 * $NAME$
 * PopUpClose
 *
 * $ONELINER$
 * Close a pop-up menu and restore the saved screen region
 *
 * $SYNTAX$
 * xBool       PopUpClose( PopUpMenu *popUp, int closeChild );
 *
 * $ARGUMENTS$
 * `popUp`      - the pop-up menu.
 * `closeChild` - use `T` or `NIL` to close the open submenu of the current item recursively. Use `F` to leave that submenu open.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Each open submenu on the current selection path is closed before its parent when recursive closing is enabled. Closing an open menu restores the screen saved by `PopUpOpen()` and resets the current position to `0`. Closing a menu that is already closed succeeds without restoring the screen.
 *
 * $SEEALSO$
 * PopUpOpen, PopUpIsOpen, PopUpFree
 *
 * $DOCEND$
 */

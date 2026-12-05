/*
 * $DOC$
 * $NAME$
 * PopUpSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the menu
 *
 * $SYNTAX$
 * xBool       PopUpSetCargo( PopUpMenu *popUp, void *cargo );
 *
 * $ARGUMENTS$
 * `popUp` - the pop-up menu.
 * `cargo` - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data.
 *
 * $SEEALSO$
 * PopUpGetCargo
 *
 * $DOCEND$
 */

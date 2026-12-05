/*
 * $DOC$
 * $NAME$
 * ButtonBarSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the bar
 *
 * $SYNTAX$
 * xBool       ButtonBarSetCargo( ButtonBar *buttonBar, void *cargo );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 * `cargo`     - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A button's callback receives its own `MenuItem *` and can read that item's separate cargo with `MenuItemGetCargo()`.
 *
 * $SEEALSO$
 * ButtonBarGetCargo, MenuItemGetCargo, MenuItemSetCargo
 *
 * $DOCEND$
 */

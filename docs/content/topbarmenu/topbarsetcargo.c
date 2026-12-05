/*
 * $DOC$
 * $NAME$
 * TopBarSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the menu
 *
 * $SYNTAX$
 * xBool       TopBarSetCargo( TopBarMenu *topBar, void *cargo );
 *
 * $ARGUMENTS$
 * `topBar` - the top bar menu.
 * `cargo`  - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data.
 *
 * $SEEALSO$
 * TopBarGetCargo
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * PushButtonSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetCargo( PushButton *pushButton, void *cargo );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `cargo`      - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A focus or action callback can retrieve it with `PushButtonGetCargo()`.
 *
 * $SEEALSO$
 * PushButtonGetCargo, PushButtonSetFBlock, PushButtonSetSBlock
 *
 * $DOCEND$
 */

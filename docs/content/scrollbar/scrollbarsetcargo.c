/*
 * $DOC$
 * $NAME$
 * ScrollBarSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the scroll bar
 *
 * $SYNTAX$
 * xBool          ScrollBarSetCargo( ScrollBar *scrollBar, void *cargo );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `cargo`     - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. The update callback can retrieve it with `ScrollBarGetCargo()`.
 *
 * $SEEALSO$
 * ScrollBarGetCargo, ScrollBarSetSBlock
 *
 * $DOCEND$
 */

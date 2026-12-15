/*
 * $DOC$
 * $NAME$
 * RadioButtoFree
 *
 * $ONELINER$
 * Release a radio button and its stored texts
 *
 * $SYNTAX$
 * void            RadioButtoFree( RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the button to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Free a button directly while the application owns it. A radio group releases the buttons it owns. The application manages the lifetime of the data pointed to by the button's cargo.
 *
 * $SEEALSO$
 * RadioButtoNew, RadioButtoGetCargo, RadioButtoSetCargo
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * RadioButtoSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the radio button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetCargo( RadioButto *radioButto, void *cargo );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `cargo`      - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A focus or state callback can retrieve it with `RadioButtoGetCargo()`.
 *
 * $SEEALSO$
 * RadioButtoGetCargo, RadioButtoSetFBlock, RadioButtoSetSBlock
 *
 * $DOCEND$
 */

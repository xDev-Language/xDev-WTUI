/*
 * $DOC$
 * $NAME$
 * RadioButtoSetSBlock
 *
 * $ONELINER$
 * Set the callback for changes to the selection state
 *
 * $SYNTAX$
 * xBool           RadioButtoSetSBlock( RadioButto *radioButto, RadioButtoBlock sBlock );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `sBlock`     - a C function that receives the button when it becomes selected or unselected, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `RadioButto *` so it can read the new state with `RadioButtoGetBuffer()` and retrieve application data with `RadioButtoGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * RadioButtoGetSBlock, RadioButtoSelect, RadioButtoGetBuffer, RadioButtoGetCargo
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * RadioButtoGetSBlock
 *
 * $ONELINER$
 * Return the callback for changes to the selection state
 *
 * $SYNTAX$
 * RadioButtoBlock RadioButtoGetSBlock( const RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * The stored RadioButtoBlock, or NULL if no state callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the button. Use `RadioButtoGetBuffer()` inside it to read the new selection state.
 *
 * $SEEALSO$
 * RadioButtoSetSBlock, RadioButtoGetBuffer, RadioButtoSelect
 *
 * $DOCEND$
 */

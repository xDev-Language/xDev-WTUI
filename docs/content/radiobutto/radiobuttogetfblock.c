/*
 * $DOC$
 * $NAME$
 * RadioButtoGetFBlock
 *
 * $ONELINER$
 * Return the callback for input focus changes
 *
 * $SYNTAX$
 * RadioButtoBlock RadioButtoGetFBlock( const RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * The stored RadioButtoBlock, or NULL if no focus callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the button. Use `RadioButtoGetHasFocus()` inside it to read the new focus state.
 *
 * $SEEALSO$
 * RadioButtoSetFBlock, RadioButtoGetHasFocus, RadioButtoSetFocus, RadioButtoKillFocus
 *
 * $DOCEND$
 */

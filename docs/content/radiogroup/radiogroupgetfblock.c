/*
 * $DOC$
 * $NAME$
 * RadioGroupGetFBlock
 *
 * $ONELINER$
 * Return the callback for radio group focus changes
 *
 * $SYNTAX$
 * RadioGroupBlock RadioGroupGetFBlock( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored RadioGroupBlock, or NULL if no focus callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the group. Use `RadioGroupGetHasFocus()` inside it to read the new focus state.
 *
 * $SEEALSO$
 * RadioGroupSetFBlock, RadioGroupGetHasFocus, RadioGroupSetFocus, RadioGroupKillFocus
 *
 * $DOCEND$
 */

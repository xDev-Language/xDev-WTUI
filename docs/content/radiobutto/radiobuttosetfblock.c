/*
 * $DOC$
 * $NAME$
 * RadioButtoSetFBlock
 *
 * $ONELINER$
 * Set the callback for input focus changes
 *
 * $SYNTAX$
 * xBool           RadioButtoSetFBlock( RadioButto *radioButto, RadioButtoBlock fBlock );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `fBlock`     - a C function that receives the button when it gains or loses focus, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `RadioButto *` so it can read the control's new focus state with `RadioButtoGetHasFocus()` and retrieve application data with `RadioButtoGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * RadioButtoGetFBlock, RadioButtoSetFocus, RadioButtoKillFocus, RadioButtoGetCargo
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * PushButtonGetFBlock
 *
 * $ONELINER$
 * Return the callback for input focus changes
 *
 * $SYNTAX$
 * PushButtonBlock PushButtonGetFBlock( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored PushButtonBlock, or NULL if no focus callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the button. Use `PushButtonGetHasFocus()` inside it to read the new focus state.
 *
 * $SEEALSO$
 * PushButtonSetFBlock, PushButtonGetHasFocus, PushButtonSetFocus, PushButtonKillFocus
 *
 * $DOCEND$
 */

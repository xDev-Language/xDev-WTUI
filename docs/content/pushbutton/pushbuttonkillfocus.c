/*
 * $DOC$
 * $NAME$
 * PushButtonKillFocus
 *
 * $ONELINER$
 * Remove input focus from the button
 *
 * $SYNTAX$
 * xBool           PushButtonKillFocus( PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the button has focus, this clears the focus flag, calls the focus callback if set, redraws the button and restores the cursor shape saved by `PushButtonSetFocus()`. Repeated calls on an unfocused button succeed without a focus transition.
 *
 * $SEEALSO$
 * PushButtonSetFocus, PushButtonGetHasFocus, PushButtonSetFBlock, SetCursor
 *
 * $DOCEND$
 */

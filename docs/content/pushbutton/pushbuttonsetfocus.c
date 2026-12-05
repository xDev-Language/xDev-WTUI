/*
 * $DOC$
 * $NAME$
 * PushButtonSetFocus
 *
 * $ONELINER$
 * Give input focus to the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetFocus( PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * On gaining focus, the button saves the cursor shape, hides the cursor, sets the focus flag and redraws itself. It then calls the focus callback if set. Repeated calls on a focused button succeed without a focus transition.
 *
 * $SEEALSO$
 * PushButtonKillFocus, PushButtonGetHasFocus, PushButtonSetFBlock, SetCursor
 *
 * $DOCEND$
 */

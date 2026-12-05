/*
 * $DOC$
 * $NAME$
 * PushButtonSetFBlock
 *
 * $ONELINER$
 * Set the callback for input focus changes
 *
 * $SYNTAX$
 * xBool           PushButtonSetFBlock( PushButton *pushButton, PushButtonBlock fBlock );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `fBlock`     - a C function that receives the button when it gains or loses focus, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `PushButton *` so it can read the control's new focus state with `PushButtonGetHasFocus()` and retrieve application data with `PushButtonGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * PushButtonGetFBlock, PushButtonSetFocus, PushButtonKillFocus, PushButtonGetCargo
 *
 * $DOCEND$
 */

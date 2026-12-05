/*
 * $DOC$
 * $NAME$
 * PushButtonSetSBlock
 *
 * $ONELINER$
 * Set the action callback for the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetSBlock( PushButton *pushButton, PushButtonBlock sBlock );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `sBlock`     - a C function that receives the button on activation, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback runs once per activation while the button is still in its pressed state. It receives a `PushButton *` so it can retrieve application data with `PushButtonGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * PushButtonGetSBlock, PushButtonSelect, PushButtonGetBuffer, PushButtonGetCargo
 *
 * $DOCEND$
 */

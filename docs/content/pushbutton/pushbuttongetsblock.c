/*
 * $DOC$
 * $NAME$
 * PushButtonGetSBlock
 *
 * $ONELINER$
 * Return the callback run when the button is activated
 *
 * $SYNTAX$
 * PushButtonBlock PushButtonGetSBlock( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored PushButtonBlock, or NULL if no action callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the button while `PushButtonGetBuffer()` returns `T`.
 *
 * $SEEALSO$
 * PushButtonSetSBlock, PushButtonGetBuffer, PushButtonSelect
 *
 * $DOCEND$
 */

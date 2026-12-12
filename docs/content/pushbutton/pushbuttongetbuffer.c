/*
 * $DOC$
 * $NAME$
 * PushButtonGetBuffer
 *
 * $ONELINER$
 * Return T while the button is pressed
 *
 * $SYNTAX$
 * xBool           PushButtonGetBuffer( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * T during activation, or F if the button is released or the object is NULL.
 *
 * $DESCRIPTION$
 * `PushButtonSelect()` sets the buffer before drawing the pressed button. The buffer remains `T` while the action callback runs and returns to `F` when activation finishes.
 *
 * $SEEALSO$
 * PushButtonSelect, PushButtonGetSBlock
 *
 * $DOCEND$
 */

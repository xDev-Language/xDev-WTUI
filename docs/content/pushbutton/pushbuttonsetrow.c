/*
 * $DOC$
 * $NAME$
 * PushButtonSetRow
 *
 * $ONELINER$
 * Set the top screen row of the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetRow( PushButton *pushButton, int row );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `row`        - the top screen row of the button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the supplied coordinate directly. Call `PushButtonDisplay()` to draw the button at the updated position.
 *
 * $SEEALSO$
 * PushButtonGetRow, PushButtonSetCol, PushButtonDisplay
 *
 * $DOCEND$
 */

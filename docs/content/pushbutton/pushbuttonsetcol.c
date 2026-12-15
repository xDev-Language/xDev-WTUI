/*
 * $DOC$
 * $NAME$
 * PushButtonSetCol
 *
 * $ONELINER$
 * Set the left screen column of the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetCol( PushButton *pushButton, int col );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `col`        - the left screen column of the button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the supplied coordinate directly. Call `PushButtonDisplay()` to draw the button at the updated position.
 *
 * $SEEALSO$
 * PushButtonGetCol, PushButtonSetRow, PushButtonDisplay
 *
 * $DOCEND$
 */

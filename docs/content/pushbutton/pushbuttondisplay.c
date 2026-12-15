/*
 * $DOC$
 * $NAME$
 * PushButtonDisplay
 *
 * $ONELINER$
 * Draw the push button and its caption
 *
 * $SYNTAX$
 * xBool           PushButtonDisplay( PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The button uses the pressed color during activation, the enhanced color with focus, and the unselected color otherwise. Its accelerator character uses the fourth color. A marker before the accelerator is omitted from the displayed text.
 *
 * The button occupies one row with a bare caption or two delimiters, and three rows with a frame. Delimiters or a frame add two columns to the displayed caption width. The cursor is placed at the start of the displayed caption.
 *
 * $SEEALSO$
 * PushButtonSetColorSpec, PushButtonSetStyle, PushButtonSetFocus, PushButtonHitTest, SetPos
 *
 * $DOCEND$
 */

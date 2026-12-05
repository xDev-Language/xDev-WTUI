/*
 * $DOC$
 * $NAME$
 * CheckBoxSetCapRow
 *
 * $ONELINER$
 * Set the screen row of the caption
 *
 * $SYNTAX$
 * xBool         CheckBoxSetCapRow( CheckBox *checkBox, int capRow );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `capRow`   - the screen row of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption and box use independent coordinates. The setter stores the supplied value directly. Call `CheckBoxDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * CheckBoxGetCapRow, CheckBoxSetCapCol, CheckBoxDisplay
 *
 * $DOCEND$
 */

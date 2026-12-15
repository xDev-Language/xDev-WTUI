/*
 * $DOC$
 * $NAME$
 * CheckBoxSetCapCol
 *
 * $ONELINER$
 * Set the screen column of the caption
 *
 * $SYNTAX$
 * xBool         CheckBoxSetCapCol( CheckBox *checkBox, int capCol );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `capCol`   - the screen column of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption and box use independent coordinates. The setter stores the supplied value directly. Call `CheckBoxDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * CheckBoxGetCapCol, CheckBoxSetCapRow, CheckBoxDisplay
 *
 * $DOCEND$
 */

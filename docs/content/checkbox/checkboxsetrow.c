/*
 * $DOC$
 * $NAME$
 * CheckBoxSetRow
 *
 * $ONELINER$
 * Set the screen row of the box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetRow( CheckBox *checkBox, int row );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `row`      - the screen row of the box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The box and caption use independent coordinates. The setter stores the supplied value directly. Call `CheckBoxDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * CheckBoxGetRow, CheckBoxSetCol, CheckBoxDisplay
 *
 * $DOCEND$
 */

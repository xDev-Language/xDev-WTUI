/*
 * $DOC$
 * $NAME$
 * CheckBoxSetCol
 *
 * $ONELINER$
 * Set the screen column of the box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetCol( CheckBox *checkBox, int col );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `col`      - the screen column of the box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The box and caption use independent coordinates. The setter stores the supplied value directly. Call `CheckBoxDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * CheckBoxGetCol, CheckBoxSetRow, CheckBoxDisplay
 *
 * $DOCEND$
 */

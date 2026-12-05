/*
 * $DOC$
 * $NAME$
 * CheckBoxHitTest
 *
 * $ONELINER$
 * Identify the box or caption at a screen position
 *
 * $SYNTAX$
 * int           CheckBoxHitTest( CheckBox *checkBox, int row, int col );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `row`      - the screen row to test.
 * `col`      - the screen column to test.
 *
 * $RETURNS$
 * HTCLIENT on one of the three box cells, HTCAPTION on the caption, or HTNOWHERE elsewhere or if the object is NULL.
 *
 * $DESCRIPTION$
 * The box takes priority when the two regions overlap. The caption region uses its displayed character count and omits the accelerator marker. An empty caption has no hit region.
 *
 * $SEEALSO$
 * CheckBoxDisplay, CheckBoxSelect, CheckBoxSetCaption
 *
 * $DOCEND$
 */

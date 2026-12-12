/*
 * $DOC$
 * $NAME$
 * CheckBoxSetStyle
 *
 * $ONELINER$
 * Set the delimiters and marks used to draw the box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetStyle( CheckBox *checkBox, const char *style );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `style`    - a four-character UTF-8 string to copy, or `NULL` to restore the default `"[√ ]"`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied style contains fewer or more than four characters.
 *
 * $DESCRIPTION$
 * The four characters give the left delimiter, checked mark, unchecked mark and right delimiter. The displayed box uses the delimiters and the mark for its current state.
 *
 * $SEEALSO$
 * CheckBoxGetStyle, CheckBoxDisplay, CheckBoxSelect
 *
 * $DOCEND$
 */

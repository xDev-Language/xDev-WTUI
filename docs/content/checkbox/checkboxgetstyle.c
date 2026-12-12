/*
 * $DOC$
 * $NAME$
 * CheckBoxGetStyle
 *
 * $ONELINER$
 * Return the four characters used to draw the box
 *
 * $SYNTAX$
 * const char   *CheckBoxGetStyle( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored four-character UTF-8 string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The characters are the left delimiter, checked mark, unchecked mark and right delimiter, in that order. The pointer belongs to the check box and stays valid until the style is replaced or the check box is freed.
 *
 * $SEEALSO$
 * CheckBoxSetStyle, CheckBoxDisplay
 *
 * $DOCEND$
 */

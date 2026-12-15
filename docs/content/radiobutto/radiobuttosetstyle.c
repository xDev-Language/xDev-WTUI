/*
 * $DOC$
 * $NAME$
 * RadioButtoSetStyle
 *
 * $ONELINER$
 * Set the delimiters and marks used to draw the radio button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetStyle( RadioButto *radioButto, const char *style );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `style`      - a four-character UTF-8 string to copy, or `NULL` to restore the default `"(* )"`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied style contains fewer or more than four characters.
 *
 * $DESCRIPTION$
 * The four characters give the left delimiter, selected mark, unselected mark and right delimiter. The displayed button uses the delimiters and the mark for its current state.
 *
 * $SEEALSO$
 * RadioButtoGetStyle, RadioButtoDisplay, RadioButtoSelect
 *
 * $DOCEND$
 */

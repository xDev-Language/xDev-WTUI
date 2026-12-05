/*
 * $DOC$
 * $NAME$
 * RadioGroupSetStyle
 *
 * $ONELINER$
 * Set the four drawing characters of the radio buttons in the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetStyle( RadioGroup *radioGroup, const char *style );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `style`      - a four-character UTF-8 string to apply to each current button, or `NULL` to restore the default `"(* )"`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied style contains fewer or more than four characters.
 *
 * $DESCRIPTION$
 * The four characters give the left delimiter, selected mark, unselected mark and right delimiter. The group validates the length before updating its buttons. Call `RadioGroupDisplay()` to draw the updated buttons.
 *
 * $SEEALSO$
 * RadioButtoSetStyle, RadioGroupDisplay, RadioGroupSetColdBox, RadioGroupSetHotBox
 *
 * $DOCEND$
 */

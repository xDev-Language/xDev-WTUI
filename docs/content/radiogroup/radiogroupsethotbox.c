/*
 * $DOC$
 * $NAME$
 * RadioGroupSetHotBox
 *
 * $ONELINER$
 * Set the frame used when the radio group is focused
 *
 * $SYNTAX$
 * xBool           RadioGroupSetHotBox( RadioGroup *radioGroup, const char *hotBox );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `hotBox`     - an empty string, eight or nine UTF-8 characters to copy, or `NULL` to restore `B_DOUBLE`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied frame has a length other than zero, eight or nine characters.
 *
 * $DESCRIPTION$
 * The frame uses `DispBox()` character order. An optional ninth character fills the interior. An empty string falls back to the unfocused frame. Set both frame styles to empty strings to draw the group without a frame.
 *
 * The standard frame constants are in `xdev-wtui-box.h`.
 *
 * $SEEALSO$
 * RadioGroupGetHotBox, RadioGroupSetColdBox, RadioGroupDisplay, DispBox
 *
 * $DOCEND$
 */

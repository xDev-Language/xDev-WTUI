/*
 * $DOC$
 * $NAME$
 * RadioGroupSetColdBox
 *
 * $ONELINER$
 * Set the frame used when the radio group is unfocused
 *
 * $SYNTAX$
 * xBool           RadioGroupSetColdBox( RadioGroup *radioGroup, const char *coldBox );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `coldBox`    - an empty string, eight or nine UTF-8 characters to copy, or `NULL` to restore `B_SINGLE`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied frame has a length other than zero, eight or nine characters.
 *
 * $DESCRIPTION$
 * The frame uses `DispBox()` character order. An optional ninth character fills the interior. An empty string falls back to the focused frame. Set both frame styles to empty strings to draw the group without a frame.
 *
 * The standard frame constants are in `xdev-wtui-box.h`.
 *
 * $SEEALSO$
 * RadioGroupGetColdBox, RadioGroupSetHotBox, RadioGroupDisplay, DispBox
 *
 * $DOCEND$
 */

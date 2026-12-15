/*
 * $DOC$
 * $NAME$
 * RadioGroupSetColor
 *
 * $ONELINER$
 * Set the colors of the radio buttons in the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetColor( RadioGroup *radioGroup, const char *colorSpec );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `colorSpec`  - the color string to apply to each current button, or `NULL` to restore their defaults based on the current `SetColor()` setting.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The seven color entries use the individual radio button format. Call `RadioGroupDisplay()` to draw the updated buttons. Use `RadioGroupSetColorSpec()` for the group frame and group caption.
 *
 * $SEEALSO$
 * RadioButtoSetColorSpec, RadioGroupSetColorSpec, RadioGroupDisplay
 *
 * $DOCEND$
 */

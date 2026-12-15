/*
 * $DOC$
 * $NAME$
 * RadioGroupDisplay
 *
 * $ONELINER$
 * Draw the radio group and its buttons
 *
 * $SYNTAX$
 * xBool           RadioGroupDisplay( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The group draws its frame in color 1, using the focused or unfocused frame according to its current focus. If that frame is empty, the other frame is used. Setting both frames to empty strings omits the frame.
 *
 * The caption is drawn at its own coordinates in color 2, with its accelerator in color 3. The group then draws its buttons in list order at their own coordinates, each with its own style and colors.
 *
 * $SEEALSO$
 * RadioGroupSetColdBox, RadioGroupSetHotBox, RadioGroupSetColorSpec, RadioGroupSetColor, RadioButtoDisplay
 *
 * $DOCEND$
 */

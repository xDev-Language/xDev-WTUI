/*
 * $DOC$
 * $NAME$
 * RadioGroupSetBottom
 *
 * $ONELINER$
 * Set the bottom screen row of the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetBottom( RadioGroup *radioGroup, int bottom );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `bottom`     - the bottom screen row of the group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the group's frame and hit-test rectangle. The caption and member buttons use their own screen coordinates. Call `RadioGroupDisplay()` to draw the updated frame.
 *
 * $SEEALSO$
 * RadioGroupGetBottom, RadioGroupSetTop, RadioGroupDisplay
 *
 * $DOCEND$
 */

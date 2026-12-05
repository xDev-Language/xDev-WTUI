/*
 * $DOC$
 * $NAME$
 * RadioGroupSetTop
 *
 * $ONELINER$
 * Set the top screen row of the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetTop( RadioGroup *radioGroup, int top );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `top`        - the top screen row of the group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the group's frame and hit-test rectangle. The caption and member buttons use their own screen coordinates. Call `RadioGroupDisplay()` to draw the updated frame.
 *
 * $SEEALSO$
 * RadioGroupGetTop, RadioGroupSetBottom, RadioGroupDisplay
 *
 * $DOCEND$
 */

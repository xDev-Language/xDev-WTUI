/*
 * $DOC$
 * $NAME$
 * RadioGroupSetLeft
 *
 * $ONELINER$
 * Set the left screen column of the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetLeft( RadioGroup *radioGroup, int left );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `left`       - the left screen column of the group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the group's frame and hit-test rectangle. The caption and member buttons use their own screen coordinates. Call `RadioGroupDisplay()` to draw the updated frame.
 *
 * $SEEALSO$
 * RadioGroupGetLeft, RadioGroupSetRight, RadioGroupDisplay
 *
 * $DOCEND$
 */

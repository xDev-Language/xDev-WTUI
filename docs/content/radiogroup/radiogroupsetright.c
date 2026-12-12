/*
 * $DOC$
 * $NAME$
 * RadioGroupSetRight
 *
 * $ONELINER$
 * Set the right screen column of the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetRight( RadioGroup *radioGroup, int right );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `right`      - the right screen column of the group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This coordinate sets one edge of the group's frame and hit-test rectangle. The caption and member buttons use their own screen coordinates. Call `RadioGroupDisplay()` to draw the updated frame.
 *
 * $SEEALSO$
 * RadioGroupGetRight, RadioGroupSetLeft, RadioGroupDisplay
 *
 * $DOCEND$
 */

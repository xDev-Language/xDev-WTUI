/*
 * $DOC$
 * $NAME$
 * RadioGroupSetCapCol
 *
 * $ONELINER$
 * Set the screen column of the caption
 *
 * $SYNTAX$
 * xBool           RadioGroupSetCapCol( RadioGroup *radioGroup, int capCol );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `capCol`     - the screen column of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption uses its own screen coordinates. Call `RadioGroupDisplay()` to draw it at the updated position.
 *
 * $SEEALSO$
 * RadioGroupGetCapCol, RadioGroupSetCapRow, RadioGroupDisplay
 *
 * $DOCEND$
 */

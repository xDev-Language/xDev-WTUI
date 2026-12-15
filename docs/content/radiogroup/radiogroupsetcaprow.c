/*
 * $DOC$
 * $NAME$
 * RadioGroupSetCapRow
 *
 * $ONELINER$
 * Set the screen row of the caption
 *
 * $SYNTAX$
 * xBool           RadioGroupSetCapRow( RadioGroup *radioGroup, int capRow );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `capRow`     - the screen row of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption uses its own screen coordinates. Call `RadioGroupDisplay()` to draw it at the updated position.
 *
 * $SEEALSO$
 * RadioGroupGetCapRow, RadioGroupSetCapCol, RadioGroupDisplay
 *
 * $DOCEND$
 */

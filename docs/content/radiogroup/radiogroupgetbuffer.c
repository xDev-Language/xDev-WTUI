/*
 * $DOC$
 * $NAME$
 * RadioGroupGetBuffer
 *
 * $ONELINER$
 * Return the position of the selected radio button
 *
 * $SYNTAX$
 * int             RadioGroupGetBuffer( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The one-based position of the selected button, or 0 if no button is selected or the object is NULL.
 *
 * $DESCRIPTION$
 * Use `RadioGroupSelect()` to select an option by position or `RadioGroupGetItem()` to retrieve the button at a nonzero position.
 *
 * $SEEALSO$
 * RadioGroupSelect, RadioGroupGetItem, RadioGroupGetTypeOut
 *
 * $DOCEND$
 */

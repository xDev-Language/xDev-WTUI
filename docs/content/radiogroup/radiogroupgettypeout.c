/*
 * $DOC$
 * $NAME$
 * RadioGroupGetTypeOut
 *
 * $ONELINER$
 * Return the radio group's type-out flag
 *
 * $SYNTAX$
 * xBool           RadioGroupGetTypeOut( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T for an empty group or a stored position past the last button. F for a NULL object or any other state.
 *
 * $DESCRIPTION$
 * A nonempty group with a selection position of `0` returns `F`. Use `RadioGroupGetBuffer()` to check for a selection. The C API derives the flag from the item count and selection position.
 *
 * $SEEALSO$
 * RadioGroupGetItemCount, RadioGroupGetBuffer, RadioGroupSelect
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * RadioGroupKillFocus
 *
 * $ONELINER$
 * Remove input focus from the radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupKillFocus( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the group has focus, this clears the group focus flag and calls the group focus callback if set. It then removes focus from the member buttons, draws the unfocused group and restores the cursor shape saved by `RadioGroupSetFocus()`. Repeated calls on an unfocused group succeed without a focus transition.
 *
 * $SEEALSO$
 * RadioGroupSetFocus, RadioGroupGetHasFocus, RadioGroupSetFBlock, RadioButtoKillFocus
 *
 * $DOCEND$
 */

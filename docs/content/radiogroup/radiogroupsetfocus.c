/*
 * $DOC$
 * $NAME$
 * RadioGroupSetFocus
 *
 * $ONELINER$
 * Give input focus to the radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetFocus( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * On gaining focus, the group saves the cursor shape, hides the cursor and sets its focus flag. It gives focus to every member button, redraws the focused group and then calls the group focus callback if set. Repeated calls on a focused group succeed without a focus transition.
 *
 * $SEEALSO$
 * RadioGroupKillFocus, RadioGroupGetHasFocus, RadioGroupSetFBlock, RadioButtoSetFocus
 *
 * $DOCEND$
 */

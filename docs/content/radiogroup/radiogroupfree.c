/*
 * $DOC$
 * $NAME$
 * RadioGroupFree
 *
 * $ONELINER$
 * Release a radio group, its stored texts and its buttons
 *
 * $SYNTAX$
 * void            RadioGroupFree( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the group to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Call `RadioGroupKillFocus()` before releasing a focused group to restore the saved cursor shape. Freeing the group releases every radio button it owns. The application manages the lifetime of the data pointed to by the group's cargo.
 *
 * $SEEALSO$
 * RadioGroupNew, RadioGroupAddItem, RadioGroupKillFocus, RadioButtoFree
 *
 * $DOCEND$
 */

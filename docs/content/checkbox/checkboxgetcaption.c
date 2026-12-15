/*
 * $DOC$
 * $NAME$
 * CheckBoxGetCaption
 *
 * $ONELINER$
 * Return the caption of the check box
 *
 * $SYNTAX$
 * const char   *CheckBoxGetCaption( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The text retains the `&` accelerator marker and may be empty. The pointer belongs to the check box and stays valid until the caption is replaced or the check box is freed.
 *
 * $SEEALSO$
 * CheckBoxSetCaption, CheckBoxDisplay, CheckBoxHitTest
 *
 * $DOCEND$
 */

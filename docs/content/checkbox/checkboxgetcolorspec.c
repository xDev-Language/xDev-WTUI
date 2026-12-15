/*
 * $DOC$
 * $NAME$
 * CheckBoxGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the check box
 *
 * $SYNTAX$
 * const char   *CheckBoxGetColorSpec( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the check box and stays valid until the color specification is replaced or the check box is freed.
 *
 * $SEEALSO$
 * CheckBoxSetColorSpec, CheckBoxDisplay
 *
 * $DOCEND$
 */

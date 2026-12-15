/*
 * $DOC$
 * $NAME$
 * GetPreValidate
 *
 * $ONELINER$
 * Check a Get before it is entered
 *
 * $SYNTAX$
 * xBool GetPreValidate( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T when the Get may be entered; F if the WHEN callback refuses or the object is NULL.
 *
 * $DESCRIPTION$
 * When the WHEN callback refuses, exitState becomes GE_WHEN and ReadModal() goes on in the same direction.
 *
 * $SEEALSO$
 * GetPostValidate, GetSetPreBlock
 *
 * $DOCEND$
 */

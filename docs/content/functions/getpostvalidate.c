/*
 * $DOC$
 * $NAME$
 * GetPostValidate
 *
 * $ONELINER$
 * Check a Get when it is left
 *
 * $SYNTAX$
 * xBool GetPostValidate( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get object.
 *
 * $RETURNS$
 * T when the Get may be left; F keeps the cursor in it.
 *
 * $DESCRIPTION$
 * A Get left with Esc is always accepted. A wrong date shows "Invalid Date" and is refused. A changed editing buffer goes into the variable with GetAssign(), then the VALID callback decides.
 *
 * $SEEALSO$
 * GetPreValidate, GetSetPostBlock, RangeCheckN
 *
 * $DOCEND$
 */

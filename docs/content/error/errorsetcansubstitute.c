/*
 * $DOC$
 * $NAME$
 * ErrorSetCanSubstitute
 *
 * $ONELINER$
 * Set whether a new result can replace the result of the operation
 *
 * $SYNTAX$
 * xBool       ErrorSetCanSubstitute( Error *error, xBool canSubstitute );
 *
 * $ARGUMENTS$
 * `error`         - the Error object to change.
 * `canSubstitute` - T when a substitution is possible.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, canSubstitute is never T together with canDefault or canRetry. The setter does not enforce this rule and does not change the other two values.
 *
 * $SEEALSO$
 * ErrorGetCanSubstitute, ErrorSetCanDefault, ErrorSetCanRetry
 *
 * $DOCEND$
 */

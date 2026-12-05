/*
 * $DOC$
 * $NAME$
 * ErrorSetCanRetry
 *
 * $ONELINER$
 * Set whether the operation can be tried again
 *
 * $SYNTAX$
 * xBool       ErrorSetCanRetry( Error *error, xBool canRetry );
 *
 * $ARGUMENTS$
 * `error`    - the Error object to change.
 * `canRetry` - T when a retry is possible.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, canRetry is never T together with canSubstitute. The setter does not enforce this rule.
 *
 * $SEEALSO$
 * ErrorGetCanRetry, ErrorSetTries, ErrorSetCanSubstitute
 *
 * $DOCEND$
 */

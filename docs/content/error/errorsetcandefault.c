/*
 * $DOC$
 * $NAME$
 * ErrorSetCanDefault
 *
 * $ONELINER$
 * Set whether the subsystem can recover by default
 *
 * $SYNTAX$
 * xBool       ErrorSetCanDefault( Error *error, xBool canDefault );
 *
 * $ARGUMENTS$
 * `error`      - the Error object to change.
 * `canDefault` - T when default recovery is available.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * In xBase, canDefault is never T together with canSubstitute. The setter does not enforce this rule: it describes what the subsystem that raises the error sets.
 *
 * $SEEALSO$
 * ErrorGetCanDefault, ErrorSetCanRetry, ErrorSetCanSubstitute
 *
 * $DOCEND$
 */

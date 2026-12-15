/*
 * $DOC$
 * $NAME$
 * TBColumnNewN
 *
 * $ONELINER$
 * Create a numeric column
 *
 * $SYNTAX$
 * TBColumn *TBColumnNewN( const char *heading, TBColumnBlockN block, const TBColumnInstance *instance );
 *
 * $ARGUMENTS$
 * `heading`  - the text to copy, or `NULL` for an empty heading.
 * `block`    - receives the column and returns a numeric value as a `double` for the current row.
 * `instance`
 *
 * $DESCRIPTION$
 * The callback returns a double.
 *
 * $DOCEND$
 */

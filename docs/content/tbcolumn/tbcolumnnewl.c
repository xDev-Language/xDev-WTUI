/*
 * $DOC$
 * $NAME$
 * TBColumnNewL
 *
 * $ONELINER$
 * Create a logical column
 *
 * $SYNTAX$
 * TBColumn *TBColumnNewL( const char *heading, TBColumnBlockL block, const TBColumnInstance *instance );
 *
 * $ARGUMENTS$
 * `heading`  - the text to copy, or `NULL` for an empty heading.
 * `block`    - receives the column and returns a logical value as an `xBool` for the current row.
 * `instance`
 *
 * $DESCRIPTION$
 * The callback returns an xBool.
 *
 * $DOCEND$
 */

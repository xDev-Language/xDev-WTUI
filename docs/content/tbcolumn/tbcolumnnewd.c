/*
 * $DOC$
 * $NAME$
 * TBColumnNewD
 *
 * $ONELINER$
 * Create a date column
 *
 * $SYNTAX$
 * TBColumn *TBColumnNewD( const char *heading, TBColumnBlockD block, const TBColumnInstance *instance );
 *
 * $ARGUMENTS$
 * `heading`  - the text to copy, or `NULL` for an empty heading.
 * `block`    - receives the column and returns an encoded date as an `int` for the current row.
 * `instance`
 *
 * $DESCRIPTION$
 * The callback returns an encoded date as an int, as returned by Date() or CToD().
 *
 * $DOCEND$
 */

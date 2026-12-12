/*
 * $DOC$
 * $NAME$
 * TBColumnFree
 *
 * $ONELINER$
 * Release a column you own and the strings it stores
 *
 * $SYNTAX$
 * void TBColumnFree( TBColumn *column );
 *
 * $ARGUMENTS$
 * `column` - the column to release. The caller must own it.
 *
 * $DESCRIPTION$
 * The caller manages the lifetime of the cargo.
 *
 * $SEEALSO$
 * TBrowseFree, TBrowseDelColumn
 *
 * $DOCEND$
 */

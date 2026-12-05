/*
 * $DOC$
 * $NAME$
 * TBrowseSetKey
 *
 * $ONELINER$
 * Bind a key to a callback and return the previous callback
 *
 * $SYNTAX$
 * TBrowseKeyBlock TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `key`    - the key code to bind, or 0 for the fallback.
 * `block`  - the callback to bind, or `NULL` to remove the binding.
 *
 * $DESCRIPTION$
 * Use key 0 for the fallback or a NULL callback to remove the binding.
 *
 * $SEEALSO$
 * TBrowseGetKey
 *
 * $DOCEND$
 */

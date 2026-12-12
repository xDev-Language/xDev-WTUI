/*
 * $DOC$
 * $NAME$
 * TBrowseSetKey
 *
 * $ONELINER$
 * Bind a key to a callback
 *
 * $SYNTAX$
 * TBrowseKeyBlock TBrowseSetKey( TBrowse *browse, int key, TBrowseKeyBlock block );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `key`    - the key code to bind, or 0 for the fallback.
 * `block`  - the callback to bind, or `NULL` to remove the binding.
 *
 * $RETURNS$
 * The previous callback when the call replaces or removes one, otherwise the current one, as in xBase: the new callback for a new key, NULL when there is none. NULL for a NULL browse.
 *
 * $DESCRIPTION$
 * Use key 0 for the fallback or a NULL callback to remove the binding.
 *
 * $SEEALSO$
 * TBrowseGetKey
 *
 * $DOCEND$
 */

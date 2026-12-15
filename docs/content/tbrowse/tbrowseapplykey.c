/*
 * $DOC$
 * $NAME$
 * TBrowseApplyKey
 *
 * $ONELINER$
 * Call the callback bound to an Inkey() value, or the fallback bound to key 0
 *
 * $SYNTAX$
 * int TBrowseApplyKey( TBrowse *browse, int key );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `key`    - the `Inkey()` value to dispatch.
 *
 * $DESCRIPTION$
 * Return TBR_EXCEPTION if no callback handles the key. Handlers return TBR_EXIT, TBR_CONTINUE, or TBR_EXCEPTION.
 *
 * $SEEALSO$
 * Inkey, TBrowseSetKey, TBrowseStabilize
 *
 * $DOCEND$
 */

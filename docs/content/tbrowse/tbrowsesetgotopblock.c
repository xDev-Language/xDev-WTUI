/*
 * $DOC$
 * $NAME$
 * TBrowseSetGoTopBlock
 *
 * $ONELINER$
 * Set the callback used by TBrowseGoTop()
 *
 * $SYNTAX$
 * xBool TBrowseSetGoTopBlock( TBrowse *browse, TBrowseGoBlock block );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `block`  - the callback used by `TBrowseGoTop()`, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to clear it.
 *
 * $SEEALSO$
 * TBrowseGetGoTopBlock
 *
 * $DOCEND$
 */

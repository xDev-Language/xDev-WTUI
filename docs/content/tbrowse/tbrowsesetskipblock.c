/*
 * $DOC$
 * $NAME$
 * TBrowseSetSkipBlock
 *
 * $ONELINER$
 * Set the callback that moves the data source and returns the signed number of rows moved
 *
 * $SYNTAX$
 * xBool TBrowseSetSkipBlock( TBrowse *browse, TBrowseSkipBlock block );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `block`  - moves the source forward for a positive row count or backward for a negative count. Return the signed number of rows actually moved. Pass `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback can use TBrowseGetCargo() to access the application data source.
 * A result with the wrong sign, or larger than the requested count, is limited to the range from `0` to the requested count.
 *
 * $SEEALSO$
 * TBrowseGetSkipBlock, TBrowseSetCargo, TBrowseSetGoTopBlock, TBrowseSetGoBottomBlock
 *
 * $DOCEND$
 */

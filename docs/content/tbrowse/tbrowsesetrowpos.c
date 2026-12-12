/*
 * $DOC$
 * $NAME$
 * TBrowseSetRowPos
 *
 * $ONELINER$
 * Set the one-based cursor row in the displayed data area
 *
 * $SYNTAX$
 * xBool TBrowseSetRowPos( TBrowse *browse, int rowPos );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `rowPos` - the one-based cursor row in the displayed data area. A value below `1` uses `1`, and a value above the row count uses the row count.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $SEEALSO$
 * TBrowseGetRowPos
 *
 * $DOCEND$
 */

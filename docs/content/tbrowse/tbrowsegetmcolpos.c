/*
 * $DOC$
 * $NAME$
 * TBrowseGetMColPos
 *
 * $ONELINER$
 * Return the one-based data column under the mouse
 *
 * $SYNTAX$
 * int TBrowseGetMColPos( const TBrowse *browse );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 *
 * $RETURNS$
 * The column under the mouse now (MRow(), MCol()), or 0 when the mouse is not on a column of the browse, before the first stabilization, or for a NULL browse.
 *
 * $SEEALSO$
 * TBrowseGetMRowPos, TBrowseHitTest
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * TBrowseGetMRowPos
 *
 * $ONELINER$
 * Return the one-based data row under the mouse
 *
 * $SYNTAX$
 * int TBrowseGetMRowPos( const TBrowse *browse );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 *
 * $RETURNS$
 * The data row under the mouse now (MRow(), MCol()), or 0 when the mouse is not on a data row, before the first stabilization, or for a NULL browse. Heading, footing and separator rows are not data rows.
 *
 * $SEEALSO$
 * TBrowseGetMColPos, TBrowseHitTest
 *
 * $DOCEND$
 */

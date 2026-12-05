/*
 * $DOC$
 * $NAME$
 * TBrowseHitTest
 *
 * $ONELINER$
 * Return the HT* constant for the given terminal position
 *
 * $SYNTAX$
 * int TBrowseHitTest( TBrowse *browse, int row, int col );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `row`    - the terminal row to test.
 * `col`    - the terminal column to test.
 *
 * $DESCRIPTION$
 * On HTCELL, update the mouse row and column accessible through TBrowseGetMRowPos() and TBrowseGetMColPos().
 *
 * $SEEALSO$
 * TBrowseGetMRowPos, TBrowseGetMColPos
 *
 * $DOCEND$
 */

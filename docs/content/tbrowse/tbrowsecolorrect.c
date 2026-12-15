/*
 * $DOC$
 * $NAME$
 * TBrowseColorRect
 *
 * $ONELINER$
 * Set the standard and selected color indices for the cells in a rectangle
 *
 * $SYNTAX$
 * xBool TBrowseColorRect( TBrowse *browse, const int rect[ 4 ], const int colors[ 2 ] );
 *
 * $ARGUMENTS$
 * `browse` - the browse.
 * `rect`   - four one-based coordinates in top row, left column, bottom row, and right column order.
 * `colors` - two color indices in standard and selected order.
 *
 * $DESCRIPTION$
 * The four one-based coordinates are top row, left column, bottom row, and right column, in the data area, not on the screen. Columns off the screen can be colored too. The cells keep these colors, also through TBrowseRefreshAll(), until their rows scroll off the screen up or down. It works before the first stabilization too, for example on { 1, 1, TBrowseGetRowCount(), TBrowseGetColCount() }. The next stabilization redraws the affected rows.
 *
 * $RETURNS$
 * T on success, or F for a NULL browse, rect or colors.
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * TBrowseColorRect
 *
 * $ONELINER$
 * Set the standard and selected color indices for cached cells in a rectangle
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
 * The four one-based coordinates are top row, left column, bottom row, and right column. The next stabilization redraws the affected rows.
 *
 * $DOCEND$
 */

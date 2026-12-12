/*
 * $DOC$
 * $NAME$
 * TBColumnSetDefColor
 *
 * $ONELINER$
 * Copy four one-based indices from the browse color table
 *
 * $SYNTAX$
 * xBool TBColumnSetDefColor( TBColumn *column, const int colors[ 4 ] );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `colors` - four one-based indices from the browse color table in standard, selected, heading, and footing order.
 *
 * $RETURNS$
 * T on success, or F if column or colors is NULL.
 *
 * $DESCRIPTION$
 * The order is standard, selected, heading, footing. The initial indices are { 1, 2, 1, 1 }.
 *
 * $SEEALSO$
 * TBColumnGetDefColor, TBColumnSetColorBlock, TBrowseSetColorSpec
 *
 * $DOCEND$
 */

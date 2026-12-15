/*
 * $DOC$
 * $NAME$
 * TBColumnSetColorBlock
 *
 * $ONELINER$
 * Set a callback that receives the cell value as a const ITEM * and can update the supplied color indices
 *
 * $SYNTAX$
 * xBool TBColumnSetColorBlock( TBColumn *column, TBColumnColorBlock block );
 *
 * $ARGUMENTS$
 * `column` - the column.
 * `block`  - the callback that receives the cell value and can update its color indices. Pass `NULL` to use the default colors.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * Pass NULL to use the default colors.
 *
 * The callback receives a copy of the four default indices. For the cell, TBrowse uses the standard and selected indices returned in colors[0] and colors[1]. Heading and footing colors come from the column defaults.
 *
 * $SEEALSO$
 * TBColumnGetColorBlock, TBColumnSetDefColor
 *
 * $DOCEND$
 */

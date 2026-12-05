/*
 * $DOC$
 * $NAME$
 * TBColumnSetStyle
 *
 * $ONELINER$
 * Store a style flag using T or F, or read it with NIL
 *
 * $SYNTAX$
 * xBool TBColumnSetStyle( TBColumn *column, int style, int setting );
 *
 * $ARGUMENTS$
 * `column`  - the column.
 * `style`   - the style number from 1 through 4096.
 * `setting` - `T` to set the style, `F` to clear it, or `NIL` to read it.
 *
 * $DESCRIPTION$
 * Style numbers range from 1 to 4096. Unset styles return F. The TBC_* constants are declared in xdev-wtui-tbrowse.h.
 *
 * $DOCEND$
 */

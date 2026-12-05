/*
 * $DOC$
 * $NAME$
 * TBrowseSetStyle
 *
 * $ONELINER$
 * Store a style flag using T or F, or read it with NIL
 *
 * $SYNTAX$
 * xBool TBrowseSetStyle( TBrowse *browse, int style, int setting );
 *
 * $ARGUMENTS$
 * `browse`  - the browse.
 * `style`   - the style number from 1 through 4096.
 * `setting` - `T` to set the style, `F` to clear it, or `NIL` to read it.
 *
 * $DESCRIPTION$
 * Style numbers range from 1 to 4096. Unset styles return F. The TBR_* style constants are declared in xdev-wtui-tbrowse.h.
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * TBColumnNewC
 *
 * $ONELINER$
 * Create a text column
 *
 * $SYNTAX$
 * TBColumn *TBColumnNewC( const char *heading, TBColumnBlockC block, const TBColumnInstance *instance );
 *
 * $ARGUMENTS$
 * `heading`  - is copied into the column. Pass `NULL` for an empty heading.
 * `block`    - receives the column and returns the current row value. A `NULL` result displays as empty text.
 * `instance`
 *
 * $DESCRIPTION$
 * The callback returns a const char *.
 *
 * Use TBColumnGetCargo() in the callback to access the application data. Automatic width is calculated from the heading, footing, and the current value when the browse is configured.
 *
 * $INSTANCE$
 * TBColumnInstance
 * `footing`    - text below the column. `NULL` gives an empty string.
 * `colSep`     - separator between columns. `NULL` inherits the browse's column separator.
 * `headSep`    - separator between the heading and data rows. `NULL` inherits the browse's heading separator.
 * `footSep`    - separator between data rows and the footing. `NULL` inherits the browse's footing separator.
 * `picture`    - format for the column values. `NULL` uses the default format for the value type.
 * `width`      - column width in terminal cells. Values below `1` select automatic width based on the heading, footing and values.
 * `defColor`   - four one-based indices into the browse's color table in standard, selected, heading and footing order. A zero entry takes the corresponding value from `{ 1, 2, 1, 1 }`.
 * `colorBlock` - callback that receives the current cell value and a copy of the default color indices. It can change the standard and selected colors of that cell. `NULL` uses `defColor`.
 * `preBlock`   - editing callback stored for application code. Defaults to `NULL`.
 * `postBlock`  - validation callback stored for application code. Defaults to `NULL`.
 * `cargo`      - application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * TBColumnNewD, TBColumnNewL, TBColumnNewN, TBColumnSetCargo, TBrowseAddColumn
 *
 * $DOCEND$
 */

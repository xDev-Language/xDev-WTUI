/*
 * $DOC$
 * $NAME$
 * TBrowseNew
 *
 * $ONELINER$
 * Create a browse in the given terminal rectangle
 *
 * $SYNTAX$
 * TBrowse *TBrowseNew( int top, int left, int bottom, int right, const TBrowseInstance *instance );
 *
 * $ARGUMENTS$
 * `top`      - the top terminal row. `NIL` uses the top screen edge.
 * `left`     - the left terminal column. `NIL` uses the left screen edge.
 * `bottom`   - the bottom terminal row. `NIL` uses the bottom screen edge.
 * `right`    - the right terminal column. `NIL` uses the right screen edge.
 * `instance`
 *
 * $RETURNS$
 * The new TBrowse object. Release it with TBrowseFree().
 *
 * $DESCRIPTION$
 * Include xdev-classes.h. Attach one `TBColumn` for each field to display. Supply the data-source callbacks in `TBrowseInstance` or assign them with the browse's setters. The constructor copies the text fields from `TBrowseInstance`.
 *
 * $INSTANCE$
 * TBrowseInstance
 * `colorSpec`     - Browse color table. `NULL` uses the current `SetColor()` string.
 * `border`        - Frame characters. `NULL` gives an empty string, so the browse has no frame.
 * `colSep`        - Text between columns. `NULL` uses one space.
 * `headSep`       - Separator between column headings and data rows. `NULL` gives an empty string.
 * `footSep`       - Separator between data rows and column footings. `NULL` gives an empty string.
 * `message`       - Text stored for the status bar. `NULL` gives an empty string.
 * `freeze`        - Number of columns fixed on the left when the browse scrolls horizontally. Defaults to `0`.
 * `rowPos`        - Initial cursor row in the data area, starting at `1`. Values below `1` use `1`. The first stabilize shows the current record of the data source on that row, with the records before it above.
 * `colPos`        - Initial cursor column, starting at `1`. Values below `1` use `1`.
 * `goTopBlock`    - Callback used by `TBrowseGoTop()` to move the data source to its first row. Defaults to `NULL`.
 * `goBottomBlock` - Callback used by `TBrowseGoBottom()` to move the data source to its last row. Defaults to `NULL`.
 * `skipBlock`     - Callback that moves the data source by a signed row count and returns the signed number of rows actually moved. Defaults to `NULL`.
 * `cargo`         - Application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * TBrowseAddColumn, TBrowseSetSkipBlock, TBrowseForceStable, TBrowseFree
 *
 * $DOCEND$
 */

/*
 * $DOC$
 * $NAME$
 * SidebarNew
 *
 * $ONELINER$
 * Create an empty sidebar menu
 *
 * $SYNTAX$
 * Sidebar    *SidebarNew( int row, int col, int width, const char *title, const SidebarInstance *instance );
 *
 * $ARGUMENTS$
 * `row`      - the top screen row. `NIL` is invalid.
 * `col`      - the left screen column. `NIL` is invalid.
 * `width`    - the width in terminal columns. `NIL` uses `23`.
 * `title`    - title text to copy, or `NULL` for an empty title.
 * `instance`
 *
 * $RETURNS$
 * The new Sidebar object, or NULL when a coordinate is NIL or the width is less than 1. Release it with SidebarFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. Add menu items with `SidebarAddItem()` and draw the sidebar with `SidebarDisplay()`. The sidebar extends from `row` to the last screen row at the time of drawing.
 *
 * $INSTANCE$
 * SidebarInstance
 * `colorSpec` - five colors for regular items, the highlighted item, the pressed item, the title and its separator, and disabled items, in that order. `NULL` uses the defaults derived from `SetColor()`.
 * `cargo`     - application data pointer. Defaults to `NULL`. The caller owns the data.
 *
 * $SEEALSO$
 * SidebarFree, MenuItemNewB, MenuItemNewO
 *
 * $DOCEND$
 */

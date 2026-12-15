/*
 * $DOC$
 * $NAME$
 * GetReader
 *
 * $ONELINER$
 * Read one Get with the keyboard and the mouse
 *
 * $SYNTAX$
 * void GetReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
 *
 * $ARGUMENTS$
 * `get`      - the Get to read.
 * `getList`  - the array of Get objects for the READ.
 * `count`    - the number of Get objects in `getList`.
 * `menu`     - the top bar menu of the READ, or `NULL` for none.
 * `msgRow`   - the screen row for messages. See `ReadModal()`.
 * `msgLeft`  - the left column of the message row. See `ReadModal()`.
 * `msgRight` - the right column of the message row. See `ReadModal()`.
 * `msgColor` - the color of messages, or `NULL` for the current color. See `ReadModal()`.
 *
 * $DESCRIPTION$
 * Call GetPreValidate(), give the Get input focus, apply keys with GetApplyKey() until exitState is set, check the Get with GetPostValidate() and take input focus away. ReadModal() calls GetReader() for a Get without a reader of its own; a reader set with GetSetReader() may call it.
 *
 * $SEEALSO$
 * GetSetReader, GetApplyKey, ReadModal
 *
 * $DOCEND$
 */

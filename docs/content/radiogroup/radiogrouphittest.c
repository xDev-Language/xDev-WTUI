/*
 * $DOC$
 * $NAME$
 * RadioGroupHitTest
 *
 * $ONELINER$
 * Identify the part of the radio group at a screen position
 *
 * $SYNTAX$
 * int             RadioGroupHitTest( const RadioGroup *radioGroup, int row, int col );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `row`        - the screen row to test.
 * `col`        - the screen column to test.
 *
 * $RETURNS$
 * HTCAPTION on the group caption, a frame constant on an edge or corner, the one-based button position on a button or its caption inside the group, HTCLIENT on the rest of the group, or HTNOWHERE elsewhere or if the object is NULL.
 *
 * $DESCRIPTION$
 * The group caption takes priority over the frame, including when it is drawn on the top edge. The frame is checked if either frame string is nonempty. The frame results are `HTTOPLEFT`, `HTTOP`, `HTTOPRIGHT`, `HTRIGHT`, `HTBOTTOMRIGHT`, `HTBOTTOM`, `HTBOTTOMLEFT` and `HTLEFT`.
 *
 * Inside the rectangle, overlapping buttons are tested in list order and the first match wins. If both frame strings are empty, the edges and corners are tested as part of the group's client area.
 *
 * $SEEALSO$
 * RadioGroupSelect, RadioGroupDisplay, RadioGroupSetColdBox, RadioGroupSetHotBox, RadioButtoHitTest
 *
 * $DOCEND$
 */

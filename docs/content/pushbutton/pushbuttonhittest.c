/*
 * $DOC$
 * $NAME$
 * PushButtonHitTest
 *
 * $ONELINER$
 * Identify the part of the button at a screen position
 *
 * $SYNTAX$
 * int             PushButtonHitTest( PushButton *pushButton, int row, int col );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `row`        - the screen row to test.
 * `col`        - the screen column to test.
 *
 * $RETURNS$
 * HTCLIENT on a one-row button or in the interior of a framed button, a frame constant on an edge or corner, or HTNOWHERE outside the button or if the object is NULL.
 *
 * $DESCRIPTION$
 * The frame results are `HTTOPLEFT`, `HTTOP`, `HTTOPRIGHT`, `HTRIGHT`, `HTBOTTOMRIGHT`, `HTBOTTOM`, `HTBOTTOMLEFT` and `HTLEFT`. One-row delimiters count as part of the client area. A button with an empty caption and empty style has no hit area.
 *
 * $SEEALSO$
 * PushButtonDisplay, PushButtonSetStyle, PushButtonSelect
 *
 * $DOCEND$
 */

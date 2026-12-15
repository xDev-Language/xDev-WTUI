/*
 * $DOC$
 * $NAME$
 * PushButtonSetCaption
 *
 * $ONELINER$
 * Set the caption of the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetCaption( PushButton *pushButton, const char *caption );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `caption`    - the UTF-8 text to copy, or `NULL` for an empty string. `&` marks the following character as the accelerator.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The displayed caption determines the button's width. After changing it, call `PushButtonDisplay()` to draw the button using the new width.
 *
 * $SEEALSO$
 * PushButtonGetCaption, PushButtonSetStyle, PushButtonDisplay, PushButtonHitTest
 *
 * $DOCEND$
 */

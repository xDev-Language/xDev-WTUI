/*
 * $DOC$
 * $NAME$
 * RadioButtoIsAccel
 *
 * $ONELINER$
 * Test whether a character key matches the caption accelerator
 *
 * $SYNTAX$
 * xBool           RadioButtoIsAccel( RadioButto *radioButto, int key );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `key`        - an input key code. Use `KEY_UNICODE()` from `xdev-wtui-inkey.h` to supply a Unicode code point as a key code.
 *
 * $RETURNS$
 * T if key matches the accelerator, or F if there is no match or the object is NULL.
 *
 * $DESCRIPTION$
 * The accelerator is the character after the first `&` in the caption. A missing marker or a marker at the end gives no accelerator. The function converts the key with `GtKeyChar()` and compares the characters without regard to case while preserving accents. It checks the key independently of focus and selection.
 *
 * $SEEALSO$
 * RadioButtoGetCaption, RadioButtoSetCaption, RadioButtoSelect, GtKeyChar
 *
 * $DOCEND$
 */

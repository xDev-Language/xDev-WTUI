/*
 * $DOC$
 * $NAME$
 * RangeCheckN
 *
 * $ONELINER$
 * Check that a changed number variable is between two numbers
 *
 * $SYNTAX$
 * xBool RangeCheckN( Get *get, double low, double high );
 *
 * $ARGUMENTS$
 * `get`  - the Get being checked.
 * `low`  - the inclusive lower numeric limit.
 * `high` - the inclusive upper numeric limit.
 *
 * $RETURNS$
 * T when the Get did not change or the value is between low and high; otherwise F.
 *
 * $DESCRIPTION$
 * For a VALID callback, such as `static xBool AmountValid( Get *get ) { return RangeCheckN( get, 1, 100 ); }`. A value out of range shows "Range: low - high" on the scoreboard until a key is pressed.
 *
 * $SEEALSO$
 * RangeCheckC, RangeCheckD, GetSetPostBlock
 *
 * $DOCEND$
 */

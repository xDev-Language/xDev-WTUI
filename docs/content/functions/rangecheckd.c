/*
 * $DOC$
 * $NAME$
 * RangeCheckD
 *
 * $ONELINER$
 * Check that a changed date variable is between two dates
 *
 * $SYNTAX$
 * xBool RangeCheckD( Get *get, int low, int high );
 *
 * $ARGUMENTS$
 * `get`  - the Get being checked.
 * `low`  - the inclusive lower date limit.
 * `high` - the inclusive upper date limit.
 *
 * $RETURNS$
 * T when the Get did not change or the value is between low and high; otherwise F.
 *
 * $DESCRIPTION$
 * For a VALID callback. A value out of range shows "Range: low - high" on the scoreboard until a key is pressed.
 *
 * $SEEALSO$
 * RangeCheckC, RangeCheckN, GetSetPostBlock
 *
 * $DOCEND$
 */

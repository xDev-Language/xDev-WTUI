/*
 * $DOC$
 * $NAME$
 * ErrorNew
 *
 * $ONELINER$
 * Create an Error object with the supplied initial values
 *
 * $SYNTAX$
 * Error      *ErrorNew( const ErrorInstance *instance );
 *
 * $ARGUMENTS$
 * `instance`
 *
 * $RETURNS$
 * The new Error object. Release it with ErrorFree().
 *
 * $DESCRIPTION$
 * Include xdev-wtui-classes.h. An Error object holds the information about a runtime error: what failed, in which subsystem, how severe it is and how the program can recover. It has no methods, only instance variables, each read with `ErrorGet...()` and set with `ErrorSet...()`.
 *
 * The constructor copies the text fields from `ErrorInstance`. The new object starts with severity `ES_ERROR`. Use `ErrorSetSeverity()` to change it. The severity constants (`ES_...`) and general error codes (`EG_...`) are in xdev-wtui-error.h, which xdev-wtui-classes.h includes.
 *
 * $INSTANCE$
 * ErrorInstance
 * `args`          - array of arguments to the failed operation. The object retains a reference to the array. `NULL` or an item of a different type gives `NIL`.
 * `canDefault`    - whether the subsystem can use its default recovery. Defaults to `F`.
 * `canRetry`      - whether the failed operation can be retried. Defaults to `F`.
 * `canSubstitute` - whether the error block can supply a replacement result. Defaults to `F`.
 * `cargo`         - application data pointer. Defaults to `NULL`. The caller owns the data.
 * `description`   - description of what failed. `NULL` gives an empty string.
 * `filename`      - name of the file involved in the error. `NULL` gives an empty string.
 * `genCode`       - general error code, such as an `EG_...` value. Defaults to `0`.
 * `operation`     - name of the operation that failed. `NULL` gives an empty string.
 * `osCode`        - operating system error code. Defaults to `0`.
 * `subCode`       - error code specific to the subsystem. Defaults to `0`.
 * `subSystem`     - name of the subsystem that raised the error. `NULL` gives an empty string.
 * `tries`         - number of attempts recorded for the operation. Defaults to `0`.
 *
 * $SEEALSO$
 * ErrorFree, ErrorSetGenCode, ErrorSetSeverity, ErrorSetDescription
 *
 * $DOCEND$
 */

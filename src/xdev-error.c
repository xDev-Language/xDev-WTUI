#include "xdev-wtui-classes-internal.h"

#include <stdarg.h>

Error *ErrorNew( const ErrorInstance *instance )
{
   static const ErrorInstance standard;
   Error                     *error = xgrabz( sizeof( Error ) );

   if( !instance )
      instance = &standard;

   if( instance->args && ItemType( instance->args ) == IT_ARRAY )
      error->args = ItemNew( instance->args );
   error->canDefault    = IIF( instance->canDefault, T, F );
   error->canRetry      = IIF( instance->canRetry, T, F );
   error->canSubstitute = IIF( instance->canSubstitute, T, F );
   error->cargo         = instance->cargo;
   error->description   = xstrdup( IIF( instance->description, instance->description, "" ) );
   error->filename      = xstrdup( IIF( instance->filename, instance->filename, "" ) );
   error->genCode       = IIF( instance->genCode == NIL, 0, instance->genCode );
   error->operation     = xstrdup( IIF( instance->operation, instance->operation, "" ) );
   error->osCode        = IIF( instance->osCode == NIL, 0, instance->osCode );
   error->severity      = ES_ERROR;
   error->subCode       = IIF( instance->subCode == NIL, 0, instance->subCode );
   error->subSystem     = xstrdup( IIF( instance->subSystem, instance->subSystem, "" ) );
   error->tries         = IIF( instance->tries < 0, 0, instance->tries );

   return error;
}

void ErrorFree( Error *error )
{
   if( !error )
      return;

   ItemRelease( error->args );
   xfree( error->description );
   xfree( error->filename );
   xfree( error->operation );
   xfree( error->subSystem );
   xfree( error );
}

static ITEM *errorDefault( Error *error, void *cargo );

static ErrorHandlerBlock errorBlock = errorDefault;
static void             *errorCargo;
static int               errorLevel;

static char *errorText( const char *format, ... )
{
   va_list args;
   char   *text;
   int     length;

   va_start( args, format );
   length = vsnprintf( NULL, 0, format, args );
   va_end( args );

   text = xgrab( ( size_t )MAX( length, 0 ) + 1 );
   va_start( args, format );
   vsnprintf( text, ( size_t )MAX( length, 0 ) + 1, format, args );
   va_end( args );

   return text;
}

static char *errorMessage( const Error *error )
{
   const char *where = IIF( *error->filename, error->filename, error->operation );

   return errorText( "%s%s/%d  %s%s%s", IIF( error->severity > ES_WARNING, "Error ", "Warning " ), error->subSystem, error->subCode,
                     error->description, IIF( *where, ": ", "" ), where );
}

static ITEM *errorDefault( Error *error, void *cargo )
{
   const char *options[ 4 ];
   const char *chosen;
   char       *message;
   char       *text;
   int         count = 0;
   int         choice;

   UNUSED( cargo );

   if( !error )
      return ItemPutL( NULL, F );

   if( error->genCode == EG_ZERODIV )
      return ItemPutNI( NULL, 0 );

   if( ( error->genCode == EG_OPEN && error->osCode == 32 && error->canDefault ) ||
       ( error->genCode == EG_APPENDLOCK && error->canDefault ) )
      return ItemPutL( NULL, F );

   message = errorMessage( error );

   options[ count++ ] = "Quit";
   if( error->canRetry )
      options[ count++ ] = "Retry";
   if( error->canDefault )
      options[ count++ ] = "Default";
   options[ count ] = NULL;

   if( error->osCode )
      text = errorText( "%s\n(DOS Error %d)", message, error->osCode );
   else
      text = xstrdup( message );

   choice = Alert( text, options );
   xfree( text );

   chosen = IIF( choice > 0 && choice <= count, options[ choice - 1 ], "Quit" );
   if( strcmp( chosen, "Retry" ) == 0 || strcmp( chosen, "Default" ) == 0 )
   {
      xfree( message );
      return ItemPutL( NULL, chosen[ 0 ] == 'R' );
   }

   if( error->osCode )
      text = errorText( "%s (DOS Error %d) ", message, error->osCode );
   else
      text = xstrdup( message );

   QOut( text );
   xfree( text );
   xfree( message );

   ErrorLevel( 1 );
   quitRaise();
}

ErrorHandlerBlock ErrorBlock( ErrorHandlerBlock block, void *cargo )
{
   ErrorHandlerBlock old = errorBlock;

   errorBlock = IIF( block, block, errorDefault );
   errorCargo = IIF( block, cargo, NULL );

   return old;
}

ErrorHandlerBlock ErrorBlockGet( void **cargo )
{
   if( cargo )
      *cargo = errorCargo;

   return errorBlock;
}

int ErrorLevel( int newLevel )
{
   int old = errorLevel;

   if( newLevel != NIL )
      errorLevel = newLevel;

   return old;
}

static SequenceFrame *sequenceTop;

void SequenceBegin( SequenceFrame *frame )
{
   frame->previous = sequenceTop;
   frame->value    = NULL;
   sequenceTop     = frame;
}

void SequenceEnd( SequenceFrame *frame )
{
   if( sequenceTop == frame )
      sequenceTop = frame->previous;

   ItemRelease( frame->value );
   frame->value = NULL;
}

void Break( ITEM *value )
{
   SequenceFrame *frame = sequenceTop;

   if( !frame )
   {
      ItemRelease( value );
      quitRaise();
   }

   sequenceTop  = frame->previous;
   frame->value = IIF( value, value, ItemNew( NULL ) );
   longjmp( frame->jump, 1 );
}

const ITEM *ErrorGetArgs( const Error *error )
{
   return error ? error->args : NULL;
}

xBool ErrorGetCanDefault( const Error *error )
{
   return error ? error->canDefault : F;
}

xBool ErrorGetCanRetry( const Error *error )
{
   return error ? error->canRetry : F;
}

xBool ErrorGetCanSubstitute( const Error *error )
{
   return error ? error->canSubstitute : F;
}

void *ErrorGetCargo( const Error *error )
{
   return error ? error->cargo : NULL;
}

const char *ErrorGetDescription( const Error *error )
{
   return error ? error->description : NULL;
}

const char *ErrorGetFilename( const Error *error )
{
   return error ? error->filename : NULL;
}

int ErrorGetGenCode( const Error *error )
{
   return error ? error->genCode : 0;
}

const char *ErrorGetOperation( const Error *error )
{
   return error ? error->operation : NULL;
}

int ErrorGetOsCode( const Error *error )
{
   return error ? error->osCode : 0;
}

int ErrorGetSeverity( const Error *error )
{
   return error ? error->severity : 0;
}

int ErrorGetSubCode( const Error *error )
{
   return error ? error->subCode : 0;
}

const char *ErrorGetSubSystem( const Error *error )
{
   return error ? error->subSystem : NULL;
}

int ErrorGetTries( const Error *error )
{
   return error ? error->tries : 0;
}

xBool ErrorSetArgs( Error *error, const ITEM *args )
{
   ITEM *copy = NULL;

   if( !error )
      return F;

   if( args && ItemType( args ) != IT_NIL )
   {
      if( ItemType( args ) != IT_ARRAY )
         return F;

      copy = ItemNew( args );
   }

   ItemRelease( error->args );
   error->args = copy;

   return T;
}

xBool ErrorSetCanDefault( Error *error, xBool canDefault )
{
   if( !error )
      return F;

   error->canDefault = IIF( canDefault, T, F );

   return T;
}

xBool ErrorSetCanRetry( Error *error, xBool canRetry )
{
   if( !error )
      return F;

   error->canRetry = IIF( canRetry, T, F );

   return T;
}

xBool ErrorSetCanSubstitute( Error *error, xBool canSubstitute )
{
   if( !error )
      return F;

   error->canSubstitute = IIF( canSubstitute, T, F );

   return T;
}

xBool ErrorSetCargo( Error *error, void *cargo )
{
   if( !error )
      return F;

   error->cargo = cargo;

   return T;
}

xBool ErrorSetDescription( Error *error, const char *description )
{
   if( !error )
      return F;

   classesText( &error->description, description, "" );

   return T;
}

xBool ErrorSetFilename( Error *error, const char *filename )
{
   if( !error )
      return F;

   classesText( &error->filename, filename, "" );

   return T;
}

xBool ErrorSetGenCode( Error *error, int genCode )
{
   if( !error )
      return F;

   error->genCode = IIF( genCode == NIL, 0, genCode );

   return T;
}

xBool ErrorSetOperation( Error *error, const char *operation )
{
   if( !error )
      return F;

   classesText( &error->operation, operation, "" );

   return T;
}

xBool ErrorSetOsCode( Error *error, int osCode )
{
   if( !error )
      return F;

   error->osCode = IIF( osCode == NIL, 0, osCode );

   return T;
}

xBool ErrorSetSeverity( Error *error, int severity )
{
   if( !error || severity < ES_WHOCARES || severity > ES_CATASTROPHIC )
      return F;

   error->severity = severity;

   return T;
}

xBool ErrorSetSubCode( Error *error, int subCode )
{
   if( !error )
      return F;

   error->subCode = IIF( subCode == NIL, 0, subCode );

   return T;
}

xBool ErrorSetSubSystem( Error *error, const char *subSystem )
{
   if( !error )
      return F;

   classesText( &error->subSystem, subSystem, "" );

   return T;
}

xBool ErrorSetTries( Error *error, int tries )
{
   if( !error )
      return F;

   tries = IIF( tries == NIL, 0, tries );
   if( tries < 0 )
      return F;

   error->tries = tries;

   return T;
}

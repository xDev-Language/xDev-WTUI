#include "xdev-wtui-classes-internal.h"

static int getCaptionLength( const char *caption )
{
   const char *accel  = strchr( caption, '&' );
   int         length = 0;

   for( const unsigned char *p = ( const unsigned char * )caption; *p; ++p )
      length += ( *p & 0xC0 ) != 0x80;

   return IIF( accel && accel[ 1 ], length - 1, length );
}

static void getAppendColor( char *color, size_t size, const char *spec, int index )
{
   const char *p    = spec;
   size_t      used = strlen( color );
   size_t      length;

   for( int i = 1; i < index && p; ++i )
   {
      p = strchr( p, ',' );
      if( p )
         ++p;
   }

   if( !p || *p == ',' || *p == 0 )
      p = spec;

   length = strcspn( p, "," );
   if( used + length + 2 > size )
      return;

   if( used > 0 )
      color[ used++ ] = ',';

   memcpy( color + used, p, length );
   color[ used + length ] = 0;
}

static char *getDefaultColor( void )
{
   char  spec[ CLRSTR_LEN ];
   char  color[ CLRSTR_LEN * 4 ] = "";
   xBool intensity               = Set( _SET_INTENSITY, NIL ) != 0;

   snprintf( spec, sizeof( spec ), "%s", SetColor( NULL ) );
   getAppendColor( color, sizeof( color ), spec, IIF( intensity, 5, 1 ) );
   getAppendColor( color, sizeof( color ), spec, IIF( intensity, 2, 1 ) );
   getAppendColor( color, sizeof( color ), spec, 1 );
   getAppendColor( color, sizeof( color ), spec, 4 );

   return xstrdup( color );
}

static void getText( char **field, const char *text, const char *standard )
{
   const char *source = IIF( text, text, standard );
   char       *copy   = source ? xstrdup( source ) : NULL;

   xfree( *field );
   *field = copy;
}

static const char *getColor( const Get *get, int index, char *color, size_t size )
{
   *color = 0;
   getAppendColor( color, size, get->colorSpec, index );

   return color;
}

static xBool getHasFunction( const Get *get, char letter )
{
   return strchr( get->functions, letter ) != NULL;
}

static int getCharBytes( uint32_t character )
{
   if( character < 0x80 )
      return 1;

   if( character < 0x800 )
      return 2;

   return IIF( character < 0x10000, 3, 4 );
}

static char *getEncode( const uint32_t *chars, int count )
{
   char  *text = xgrab( ( size_t )count * 4 + 1 );
   size_t used = 0;

   for( int i = 0; i < count; ++i )
      used += utf8Encode( text + used, chars[ i ] );

   text[ used ] = 0;

   return text;
}

static void getWrite( int row, int col, const uint32_t *chars, int count, const char *color )
{
   char *text;

   if( count <= 0 )
      return;

   text = getEncode( chars, count );
   SetPos( row, col );
   DispOut( text, color );
   xfree( text );
}

static xBool getIsSlot( uint32_t character )
{
   return character < 0x80 && strchr( "ANX9#!LY", toupper( ( int )character ) ) != NULL;
}

static void getReserve( Get *get, int need )
{
   if( need > get->capacity )
   {
      uint32_t *chars = xgrab( ( size_t )need * sizeof( uint32_t ) );

      if( get->length > 0 )
         memcpy( chars, get->chars, ( size_t )get->length * sizeof( uint32_t ) );

      xfree( get->chars );
      get->chars    = chars;
      get->capacity = need;
   }
}

static void getPicture( Get *get )
{
   char *letter;

   xfree( get->mask );
   get->mask = transformMask( get->picture, get->functions, &get->width, &get->blankZero, &get->maskLength );
   letter    = strchr( get->functions, 'R' );
   if( letter && strchr( get->functions, 'E' ) )
      memmove( letter, letter + 1, strlen( letter ) );

   if( get->type == 'D' )
   {
      xfree( get->mask );
      get->mask = transformDateMask( '9', &get->maskLength );
   }
   else if( get->type == 'N' && get->maskLength == 0 )
   {
      int  width;
      int  decimals;
      char text[ 64 ];

      transformNumberSize( *get->value.n, &width, &decimals );
      transformStr( *get->value.n, IIF( width > 60, 60, width ), decimals, text );
      xfree( get->mask );
      get->maskLength = ( int )strlen( text );
      get->mask       = xgrab( ( size_t )( get->maskLength + 1 ) * sizeof( uint32_t ) );
      for( int i = 0; i < get->maskLength; ++i )
         get->mask[ i ] = IIF( text[ i ] == '.', '.', '9' );
   }

   get->complex = F;
   for( int i = 0; i < get->maskLength; ++i )
   {
      if( get->mask[ i ] >= 0x80 || !strchr( "!ANX9#", toupper( ( int )get->mask[ i ] ) ) )
         get->complex = T;
   }
}

static int getTextChars( const Get *get, const char *text, uint32_t *out )
{
   int width = get->size - 1;
   int count = transformDecode( text, out );

   count = IIF( count > width, width, count );
   while( count < width )
      out[ count++ ] = ' ';

   return count;
}

static void getPutText( Get *get, const uint32_t *value, int count )
{
   getReserve( get, get->maskLength + count + 1 );
   get->length  = transformText( value, count, get->functions, get->mask, get->maskLength, get->chars );
   get->maxEdit = get->length;
}

static void getAppend( Get *get, const char *text )
{
   while( *text )
      get->chars[ get->length++ ] = ( unsigned char )*text++;
}

static void getPutNumber( Get *get, double value, xBool edit )
{
   char      functions[ TRANSFORM_FUNCTIONS ];
   uint32_t *mask = xgrab( ( size_t )( get->maskLength + 1 ) * sizeof( uint32_t ) );
   uint32_t *chars;
   int       length;
   char     *letter;

   snprintf( functions, sizeof( functions ), "%s", get->functions );
   if( get->hasFocus && ( letter = strchr( functions, 'B' ) ) != NULL )
      memmove( letter, letter + 1, strlen( letter ) );

   for( int i = 0; i < get->maskLength; ++i )
      mask[ i ] = IIF( edit && get->edit && ( get->mask[ i ] == '*' || get->mask[ i ] == '$' ), '9', get->mask[ i ] );

   chars = transformNumber( value, functions, get->blankZero && !get->hasFocus, mask, get->maskLength, &length );
   xfree( mask );
   get->length = 0;
   getReserve( get, length + 5 );
   memcpy( get->chars, chars, ( size_t )length * sizeof( uint32_t ) );
   xfree( chars );
   get->length = length;
   if( ( strchr( functions, '(' ) || strchr( functions, ')' ) ) && value >= 0 )
      getAppend( get, " " );

   if( ( strchr( functions, 'C' ) || strchr( functions, 'X' ) ) && !( strchr( functions, 'C' ) && value > 0 ) &&
       !( strchr( functions, 'X' ) && value < 0 ) )
      getAppend( get, "   " );

   get->minusPrinted = value < 0;
   get->maxEdit      = get->length;
   if( edit && get->maskLength > 0 )
   {
      for( int i = 0; i < get->length && i < get->maskLength; ++i )
      {
         uint32_t picture = get->mask[ i ];

         if( ( picture == ',' || picture == '.' ) && ( get->chars[ i ] == ',' || get->chars[ i ] == '.' ) )
         {
            if( getHasFunction( get, 'E' ) )
               picture = IIF( picture == ',', '.', ',' );

            get->chars[ i ] = picture;
         }
      }

      if( get->edit && value == 0 )
      {
         for( int i = 0; i < get->length; ++i )
            get->chars[ i ] = IIF( get->chars[ i ] == '0', ' ', get->chars[ i ] );
      }
   }

   if( getHasFunction( get, '(' ) || getHasFunction( get, ')' ) )
      --get->maxEdit;

   if( getHasFunction( get, 'C' ) || getHasFunction( get, 'X' ) )
      get->maxEdit -= 3;
}

static int getUnTransformDate( const Get *get )
{
   char text[ 32 ];
   char swapped[ 32 ];
   int  length = IIF( get->length > 30, 30, get->length );

   for( int i = 0; i < length; ++i )
      text[ i ] = ( char )IIF( get->chars[ i ] < 0x80, get->chars[ i ], ' ' );

   text[ length ] = 0;
   if( getHasFunction( get, 'E' ) )
   {
      snprintf( swapped, sizeof( swapped ), "%.3s%.3s%s", IIF( length > 3, text + 3, "" ), text, IIF( length > 6, text + 6, "" ) );
      memcpy( text, swapped, sizeof( text ) );
   }

   return wtuiDateUnformat( text, SetC( _SET_DATEFORMAT, NULL ), Set( _SET_EPOCH, NIL ) );
}

static xBool getBadDate( const Get *get )
{
   uint32_t blank[ 40 ];
   int      length;

   if( !get->hasFocus || get->type != 'D' || getUnTransformDate( get ) != 0 )
      return F;

   length = transformDate( 0, getHasFunction( get, 'E' ), blank );

   return length != get->length || memcmp( blank, get->chars, ( size_t )length * sizeof( uint32_t ) ) != 0;
}

static void getPutDate( Get *get, int date, xBool keep )
{
   if( keep && getBadDate( get ) )
      return;

   get->length = 0;
   getReserve( get, 40 );
   get->length  = transformDate( date, getHasFunction( get, 'E' ), get->chars );
   get->maxEdit = get->length;
}

static void getPutLogical( Get *get, xBool value )
{
   get->length = 0;
   getReserve( get, get->maskLength + 2 );
   get->length = transformLogical( value, getHasFunction( get, 'R' ), get->mask, get->maskLength, get->chars );
   if( get->blankZero && !get->hasFocus )
   {
      for( int i = 0; i < get->length; ++i )
         get->chars[ i ] = ' ';
   }

   get->maxEdit = get->length;
}

static xBool getUnTransformLogical( const Get *get )
{
   for( int i = 0; i < get->length; ++i )
   {
      uint32_t character = transformUpper( get->chars[ i ] );

      if( character == 'T' || character == 'Y' )
         return T;
   }

   return F;
}

static void getPutVariable( Get *get, xBool edit, xBool keep )
{
   uint32_t *value;
   int       count;

   switch( get->type )
   {
   case 'N':
      getPutNumber( get, *get->value.n, edit );
      break;

   case 'D':
      getPutDate( get, *get->value.d, keep );
      break;

   case 'L':
      getPutLogical( get, *get->value.l );
      break;

   default:
      value = xgrab( ( ( size_t )get->size + strlen( get->value.c ) ) * sizeof( uint32_t ) );
      count = getTextChars( get, get->value.c, value );
      getPutText( get, value, count );
      xfree( value );
   }
}

static void getSync( Get *get )
{
   get->badDate = getBadDate( get );
   xfree( get->buffer );
   get->buffer = IIF( get->hasFocus, getEncode( get->chars, get->length ), NULL );
}

static int getUnTransform( const Get *get, uint32_t *out )
{
   int count = 0;

   if( getHasFunction( get, 'R' ) )
   {
      for( int i = 0; i < get->length; ++i )
      {
         if( i >= get->maskLength || getIsSlot( get->mask[ i ] ) )
            out[ count++ ] = get->chars[ i ];
      }

      return count;
   }

   memcpy( out, get->chars, ( size_t )get->length * sizeof( uint32_t ) );

   return get->length;
}

static uint32_t *getAssemble( const Get *get, int *count )
{
   const char *original   = IIF( get->original.c, get->original.c, "" );
   size_t      room       = ( size_t )get->size + strlen( original );
   uint32_t   *out        = xgrab( ( ( size_t )get->length + room ) * sizeof( uint32_t ) );
   uint32_t   *rest       = xgrab( room * sizeof( uint32_t ) );
   int         length     = getUnTransform( get, out );
   int         restLength = getTextChars( get, original, rest );

   for( int i = length; i < restLength; ++i )
      out[ length++ ] = rest[ i ];

   xfree( rest );
   *count = length;

   return out;
}

static void getStoreText( Get *get, const uint32_t *chars, int count )
{
   char *p    = get->value.c;
   int   used = 0;

   for( int i = 0; i < count; ++i )
   {
      int bytes = getCharBytes( chars[ i ] );

      if( used + bytes > get->size - 1 )
         break;

      p += utf8Encode( p, chars[ i ] );
      used += bytes;
   }

   *p = 0;
}

static xBool getIsEditable( const Get *get, int pos )
{
   uint32_t character;

   if( get->maskLength == 0 )
      return T;

   if( pos > get->maskLength && pos <= get->length )
      return T;

   if( pos < 1 || pos > get->maskLength )
      return F;

   character = get->mask[ pos - 1 ];
   switch( get->type )
   {
   case 'C':
      return getIsSlot( character );

   case 'N':
      return character < 0x80 && strchr( "9#$*", ( int )character ) != NULL;

   case 'D':
      return character == '9';

   case 'L':
      return character < 0x80 && strchr( "LY#", toupper( ( int )character ) ) != NULL;

   default:
      return F;
   }
}

static int getFirstEditable( const Get *get )
{
   for( int pos = 1; pos <= IIF( get->length > 0, get->length, 1 ); ++pos )
   {
      if( getIsEditable( get, pos ) )
         return pos;
   }

   return 0;
}

static int getLastEditable( const Get *get )
{
   for( int pos = get->length; pos >= 1; --pos )
   {
      if( getIsEditable( get, pos ) )
         return pos;
   }

   return 0;
}

static double getUnTransformNumber( const Get *get )
{
   int    length = get->length;
   int    first  = getFirstEditable( get );
   int    last   = getLastEditable( get );
   char  *text;
   char  *number;
   char  *p;
   xBool  minus      = F;
   xBool  hasDecimal = F;
   double value;

   if( first == 0 || length == 0 )
      return 0;

   text = xgrab( ( size_t )length + 3 );
   for( int i = 0; i < length; ++i )
      text[ i ] = ( char )IIF( get->chars[ i ] < 0x80, get->chars[ i ], 1 );

   text[ length ] = 0;
   if( getHasFunction( get, 'X' ) && length >= 2 && text[ length - 2 ] == 'D' && text[ length - 1 ] == 'B' )
      minus = T;

   for( int pos = 1; !minus && pos <= length; ++pos )
   {
      char character = text[ pos - 1 ];

      if( getIsEditable( get, pos ) && isdigit( ( unsigned char )character ) )
         break;

      if( ( character == '-' || character == '(' ) && ( pos > get->maskLength || ( uint32_t )character != get->mask[ pos - 1 ] ) )
         minus = T;
   }

   for( int i = 0; i < first - 1; ++i )
      text[ i ] = ' ';

   text[ last ] = 0;
   if( get->decPos >= 1 && get->decPos <= first - 1 )
      text[ get->decPos - 1 ] = '.';

   if( getHasFunction( get, 'D' ) )
   {
      for( int pos = first; pos <= last; ++pos )
      {
         if( !getIsEditable( get, pos ) )
            text[ pos - 1 ] = 1;
      }
   }
   else
   {
      for( int pos = first; pos <= last; ++pos )
      {
         char *character = &text[ pos - 1 ];

         if( getHasFunction( get, 'E' ) )
            *character = IIF( *character == '.', ' ', IIF( *character == ',', '.', *character ) );
         else if( *character == ',' )
            *character = ' ';
      }

      for( int pos = first; pos <= last; ++pos )
      {
         char *character = &text[ pos - 1 ];

         if( getIsEditable( get, pos ) )
         {
            if( hasDecimal && *character == ' ' )
               *character = '0';
         }
         else if( *character == '.' )
            hasDecimal = T;
         else
            *character = 1;
      }
   }

   number = xgrab( ( size_t )length + 3 );
   p      = number + 1;
   for( int i = 0; i < last; ++i )
   {
      char character = text[ i ];

      if( character != 1 && character != ' ' && !strchr( "$*-()", character ) )
         *p++ = character;
   }

   *p = 0;
   p  = number + 1;
   if( minus )
   {
      p += strcspn( p, "0123456789." );
      *--p = '-';
   }

   value = strtod( p, NULL );
   xfree( number );
   xfree( text );

   return IIF( value == 0, 0, value );
}

static void getSetPosition( Get *get, int pos )
{
   int length = get->length;

   if( !get->hasFocus )
      return;

   if( pos > length )
   {
      get->pos     = IIF( length == 0, 1, length );
      get->typeOut = T;
      return;
   }

   if( pos <= 0 )
      return;

   for( int i = pos; i <= length; ++i )
   {
      if( getIsEditable( get, i ) )
      {
         get->pos = i;
         return;
      }
   }

   for( int i = pos - 1; i >= 1; --i )
   {
      if( getIsEditable( get, i ) )
      {
         get->pos = i;
         return;
      }
   }

   get->pos     = length + 1;
   get->typeOut = T;
}

static xBool getIsAlpha( uint32_t character )
{
   if( ( character >= 'a' && character <= 'z' ) || ( character >= 'A' && character <= 'Z' ) )
      return T;

   if( character >= 0xC0 && character <= 0x24F )
      return character != 0xD7 && character != 0xF7;

   return ( character >= 0x386 && character <= 0x3FF ) || ( character >= 0x400 && character <= 0x4FF );
}

static void getRemoveChar( Get *get, int index )
{
   if( index < 0 || index >= get->length )
      return;

   memmove( &get->chars[ index ], &get->chars[ index + 1 ], ( size_t )( get->length - index - 1 ) * sizeof( uint32_t ) );
   --get->length;
}

static void getInsertChar( Get *get, int index, uint32_t character )
{
   getReserve( get, get->length + 8 );
   index = IIF( index < 0, 0, IIF( index > get->length, get->length, index ) );
   memmove( &get->chars[ index + 1 ], &get->chars[ index ], ( size_t )( get->length - index ) * sizeof( uint32_t ) );
   get->chars[ index ] = character;
   ++get->length;
}

static void getPadLength( Get *get, int length )
{
   while( get->length < length )
      getInsertChar( get, get->length, ' ' );

   get->length = IIF( get->length > length, length, get->length );
}

static xBool getFits( const Get *get )
{
   int       count;
   uint32_t *chars = getAssemble( get, &count );
   int       bytes = 0;

   while( count > 0 && chars[ count - 1 ] == ' ' )
      --count;

   for( int i = 0; i < count; ++i )
      bytes += getCharBytes( chars[ i ] );

   xfree( chars );

   return bytes <= get->size - 1;
}

static xBool getRightLow( Get *get )
{
   int pos;

   get->typeOut = F;
   get->clear   = F;
   if( get->pos == get->maxEdit )
   {
      get->typeOut = T;
      return F;
   }

   pos = get->pos + 1;
   while( !getIsEditable( get, pos ) && pos <= get->maxEdit )
      ++pos;

   if( pos <= get->maxEdit )
      getSetPosition( get, pos );
   else
      get->typeOut = T;

   return T;
}

static xBool getLeftLow( Get *get )
{
   int pos;

   get->typeOut = F;
   get->clear   = F;
   if( get->pos == getFirstEditable( get ) )
   {
      get->typeOut = T;
      return F;
   }

   pos = get->pos - 1;
   while( !getIsEditable( get, pos ) && pos > 0 )
      --pos;

   if( pos > 0 )
      getSetPosition( get, pos );
   else
      get->typeOut = T;

   return T;
}

static void getDeleteLow( Get *get )
{
   int length = get->length;
   int maxLen = length;

   get->clear = F;
   get->minus = F;
   get->edit  = T;
   if( get->complex )
   {
      int pos = get->pos;

      while( pos <= length && getIsEditable( get, pos ) )
         ++pos;

      maxLen = pos - 1;
   }

   if( get->type == 'N' && get->pos >= 1 && get->pos <= length &&
       ( get->chars[ get->pos - 1 ] == '(' || get->chars[ get->pos - 1 ] == '-' ) )
      get->minus2 = F;

   getRemoveChar( get, get->pos - 1 );
   getInsertChar( get, maxLen - 1, ' ' );
   getPadLength( get, length );
   get->changed = T;
}

static xBool getBackspaceLow( Get *get )
{
   int pos = get->pos;

   if( pos > 1 && pos == getFirstEditable( get ) && get->minus2 )
   {
      for( int i = 0; i < pos - 1 && i < get->length; ++i )
      {
         if( get->chars[ i ] == '(' )
         {
            if( i < get->maskLength && get->mask[ i ] == '(' )
               break;

            get->chars[ i ] = ' ';
            get->edit       = T;
            get->changed    = T;
            return T;
         }
      }
   }

   GetLeft( get );
   if( get->pos < pos )
   {
      getDeleteLow( get );
      return T;
   }

   return F;
}

static void getDeleteAll( Get *get )
{
   uint32_t *spaces;

   get->minus = F;
   get->edit  = T;
   switch( get->type )
   {
   case 'N':
      get->minus2 = F;
      getPutNumber( get, 0, get->hasFocus );
      break;

   case 'D':
      getPutDate( get, 0, F );
      break;

   case 'L':
      getPutLogical( get, F );
      break;

   default:
      spaces = xgrab( ( size_t )( get->length + 1 ) * sizeof( uint32_t ) );
      for( int i = 0; i < get->length; ++i )
         spaces[ i ] = ' ';

      getPutText( get, spaces, get->length );
      xfree( spaces );
   }

   getSetPosition( get, getFirstEditable( get ) );
}

static xBool getInput( Get *get, const char *text, uint32_t *result )
{
   uint32_t character;
   uint32_t upper;
   uint32_t picture;
   size_t   offset = 0;

   if( !*text )
      return F;

   utf8Decode( text, strlen( text ), &offset, &character );
   upper = transformUpper( character );
   if( get->type == 'N' )
   {
      if( character == '-' )
         get->minus2 = T;
      else if( character == '.' || character == ',' )
      {
         GetToDecPos( get );
         return F;
      }
      else if( !transformIsDigit( character ) && character != '+' )
         return F;
   }

   if( get->type == 'D' && !transformIsDigit( character ) )
      return F;

   if( get->type == 'L' )
   {
      if( upper >= 0x80 || !strchr( "YNTF", ( int )upper ) )
         return F;

      character = upper;
   }

   if( getHasFunction( get, 'A' ) && !getIsAlpha( character ) )
      return F;

   if( getHasFunction( get, '!' ) )
      character = upper;

   if( get->maskLength > 0 && get->pos >= 1 && get->pos <= get->maskLength )
   {
      picture = get->mask[ get->pos - 1 ];
      picture = IIF( picture < 0x80, ( uint32_t )toupper( ( int )picture ), picture );
      switch( picture )
      {
      case 'A':
         if( !getIsAlpha( character ) )
            return F;
         break;

      case 'N':
         if( !getIsAlpha( character ) && !transformIsDigit( character ) )
            return F;
         break;

      case '9':
         if( !transformIsDigit( character ) && ( get->type != 'N' || ( character != '-' && character != '+' ) ) )
            return F;
         break;

      case 'L':
         if( upper >= 0x80 || !strchr( "YNTF", ( int )upper ) )
            return F;
         break;

      case '#':
         if( get->type == 'L' )
         {
            if( upper >= 0x80 || !strchr( "YNTF", ( int )upper ) )
               return F;
         }
         else if( !transformIsDigit( character ) && character != ' ' && character != '.' && character != '+' && character != '-' )
            return F;
         break;

      case 'Y':
         character = upper;
         if( character != 'Y' && character != 'N' )
            return F;
         break;

      case '!':
         character = upper;
         break;

      case '$':
      case '*':
         if( get->type == 'N' && !transformIsDigit( character ) && character != '-' )
            return F;
         break;

      default:
         break;
      }
   }

   *result = character;

   return T;
}

static void getEnter( Get *get, const char *text, xBool insert )
{
   uint32_t  character;
   uint32_t *saved;
   int       savedLength;
   int       savedMaxEdit;
   int       savedPos;
   xBool     savedClear;
   xBool     savedEdit;
   xBool     savedTypeOut;

   if( get->type == 'N' && !get->edit && get->clear )
      getSetPosition( get, getFirstEditable( get ) );

   if( get->pos > get->maxEdit || !getInput( get, text, &character ) )
   {
      get->rejected = T;
      GetDisplay( get );
      return;
   }

   saved = xgrab( ( size_t )( get->length + 1 ) * sizeof( uint32_t ) );
   memcpy( saved, get->chars, ( size_t )get->length * sizeof( uint32_t ) );
   savedLength  = get->length;
   savedMaxEdit = get->maxEdit;
   savedPos     = get->pos;
   savedClear   = get->clear;
   savedEdit    = get->edit;
   savedTypeOut = get->typeOut;

   get->rejected = F;
   if( get->clear && get->pos == getFirstEditable( get ) )
   {
      getDeleteAll( get );
      get->clear = F;
   }

   get->edit = T;
   if( get->pos == NIL )
      getSetPosition( get, 1 );

   while( !getIsEditable( get, get->pos ) && get->pos <= get->maxEdit && !get->typeOut )
      getSetPosition( get, get->pos + 1 );

   if( get->pos > get->maxEdit )
      getSetPosition( get, getFirstEditable( get ) );

   if( get->pos >= 1 && get->pos <= get->maskLength && !getIsEditable( get, get->pos ) &&
       !transformIsTemplate( get->mask[ get->pos - 1 ] ) )
      character = get->mask[ get->pos - 1 ];

   if( !insert )
      get->chars[ get->pos - 1 ] = character;
   else if( get->complex )
   {
      int end    = get->pos;
      int length = get->length;

      while( end <= get->maxEdit && getIsEditable( get, end ) )
         ++end;

      getRemoveChar( get, end - 2 );
      getInsertChar( get, get->pos - 1, character );
      getPadLength( get, length );
   }
   else
   {
      int length = get->length;

      getInsertChar( get, get->pos - 1, character );
      getRemoveChar( get, IIF( get->maxEdit < length, get->maxEdit, length ) );
   }

   if( get->type != 'C' || getFits( get ) )
   {
      get->changed = T;
      get->minus   = get->type == 'N' && character == '-' && getUnTransformNumber( get ) == 0;
      getRightLow( get );
   }
   else
   {
      get->length = 0;
      getReserve( get, savedLength + 1 );
      memcpy( get->chars, saved, ( size_t )savedLength * sizeof( uint32_t ) );
      get->length   = savedLength;
      get->maxEdit  = savedMaxEdit;
      get->pos      = savedPos;
      get->clear    = savedClear;
      get->edit     = savedEdit;
      get->typeOut  = savedTypeOut;
      get->rejected = T;
   }

   xfree( saved );
   GetDisplay( get );
}

static Get *getNew( int row, int col, const char *name, char type, const GetInstance *instance )
{
   static const GetInstance standard;
   Get                     *get = xgrabz( sizeof( Get ) );

   if( !instance )
      instance = &standard;

   get->type      = type;
   get->row       = IIF( row == NIL, Row(), row );
   get->col       = IIF( col == NIL, Col(), col );
   get->name      = xstrdup( IIF( name, name, "" ) );
   get->picture   = IIF( instance->picture, xstrdup( instance->picture ), NULL );
   get->colorSpec = IIF( instance->colorSpec, xstrdup( instance->colorSpec ), getDefaultColor() );
   get->preBlock  = instance->preBlock;
   get->postBlock = instance->postBlock;
   get->reader    = instance->reader;
   get->caption   = xstrdup( IIF( instance->caption, instance->caption, "" ) );
   get->message   = xstrdup( IIF( instance->message, instance->message, "" ) );
   get->cargo     = instance->cargo;
   get->exitState = GE_NOEXIT;
   get->decPos    = NIL;
   get->pos       = NIL;
   get->capRow    = get->row;
   get->capCol    = get->col;
   if( *get->caption )
      get->capCol = get->col - getCaptionLength( get->caption ) - 1;

   return get;
}

static void getFreeControl( Get *get )
{
   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      CheckBoxFree( get->control );
      break;

   case GET_CONTROL_LISTBOX:
      ListBoxFree( get->control );
      break;

   case GET_CONTROL_PUSHBUTTON:
      PushButtonFree( get->control );
      break;

   case GET_CONTROL_RADIOGROUP:
      RadioGroupFree( get->control );
      break;

   case GET_CONTROL_TBROWSE:
      TBrowseFree( get->control );
      break;

   default:
      break;
   }
}

static xBool getSetControl( Get *get, GetControl kind, void *control, char type )
{
   if( !get || ( control && type && get->type != type ) )
      return F;

   if( control != get->control )
   {
      getFreeControl( get );
      get->control = control;
   }

   get->controlType = IIF( control, kind, GET_CONTROL_NONE );

   return T;
}

void GetFree( Get *get )
{
   if( !get )
      return;

   getFreeControl( get );
   xfree( get->name );
   xfree( get->picture );
   xfree( get->colorSpec );
   xfree( get->caption );
   xfree( get->message );
   xfree( get->buffer );
   xfree( get->chars );
   xfree( get->mask );
   if( get->type == 'C' )
      xfree( get->original.c );

   xfree( get );
}

Get *GetNewC( int row, int col, char *value, int size, const char *name, const GetInstance *instance )
{
   Get *get;

   if( !value )
      return NULL;

   get          = getNew( row, col, name, 'C', instance );
   get->value.c = value;
   get->size    = IIF( size == NIL, ( int )strlen( value ) + 1, IIF( size < 1, 1, size ) );

   return get;
}

Get *GetNewD( int row, int col, int *value, const char *name, const GetInstance *instance )
{
   Get *get;

   if( !value )
      return NULL;

   get          = getNew( row, col, name, 'D', instance );
   get->value.d = value;

   return get;
}

Get *GetNewL( int row, int col, xBool *value, const char *name, const GetInstance *instance )
{
   Get *get;

   if( !value )
      return NULL;

   get          = getNew( row, col, name, 'L', instance );
   get->value.l = value;

   return get;
}

Get *GetNewN( int row, int col, double *value, const char *name, const GetInstance *instance )
{
   Get *get;

   if( !value )
      return NULL;

   get          = getNew( row, col, name, 'N', instance );
   get->value.n = value;

   return get;
}

Get *AtGet( Get *get )
{
   char left[ 8 ];
   char right[ 8 ];
   char color[ CLRSTR_LEN ];
   int  row;
   int  col;

   if( !get )
      return NULL;

   if( !Set( _SET_DELIMITERS, NIL ) || get->controlType != GET_CONTROL_NONE )
   {
      GetDisplay( get );
      return get;
   }

   snprintf( left, sizeof( left ), "%s", SubStr( SetC( _SET_DELIMCHARS, NULL ), 1, 1 ) );
   snprintf( right, sizeof( right ), "%s", SubStr( SetC( _SET_DELIMCHARS, NULL ), 2, 1 ) );
   if( !*left )
      snprintf( left, sizeof( left ), " " );

   if( !*right )
      snprintf( right, sizeof( right ), "%s", left );

   get->col++;
   GetDisplay( get );
   row = Row();
   col = Col();

   classesColor( SetColor( NULL ), 1, color, sizeof( color ) );
   DispOutAt( get->row, get->col - 1, left, color );
   DispOutAt( get->row, get->col + get->dispLen, right, color );
   SetPos( row, col );

   return get;
}

xBool GetGetBadDate( const Get *get )
{
   return get ? get->badDate : F;
}

const char *GetGetBuffer( const Get *get )
{
   return get ? get->buffer : NULL;
}

int GetGetCapCol( const Get *get )
{
   return get ? get->capCol : 0;
}

int GetGetCapRow( const Get *get )
{
   return get ? get->capRow : 0;
}

const char *GetGetCaption( const Get *get )
{
   return get ? get->caption : NULL;
}

void *GetGetCargo( const Get *get )
{
   return get ? get->cargo : NULL;
}

xBool GetGetChanged( const Get *get )
{
   return get ? get->changed : F;
}

CheckBox *GetGetCheckBox( const Get *get )
{
   return IIF( get && get->controlType == GET_CONTROL_CHECKBOX, ( CheckBox * )get->control, NULL );
}

xBool GetGetClear( const Get *get )
{
   return get ? get->clear : F;
}

int GetGetCol( const Get *get )
{
   return get ? get->col : 0;
}

const char *GetGetColorSpec( const Get *get )
{
   return get ? get->colorSpec : NULL;
}

int GetGetDecPos( const Get *get )
{
   return get ? get->decPos : NIL;
}

int GetGetExitState( const Get *get )
{
   return get ? get->exitState : GE_NOEXIT;
}

xBool GetGetHasFocus( const Get *get )
{
   return get ? get->hasFocus : F;
}

ListBox *GetGetListBox( const Get *get )
{
   return IIF( get && get->controlType == GET_CONTROL_LISTBOX, ( ListBox * )get->control, NULL );
}

const char *GetGetMessage( const Get *get )
{
   return get ? get->message : NULL;
}

xBool GetGetMinus( const Get *get )
{
   return get ? get->minus : F;
}

const char *GetGetName( const Get *get )
{
   return get ? get->name : NULL;
}

const char *GetGetOriginalC( const Get *get )
{
   return get && get->hasFocus && get->type == 'C' ? get->original.c : NULL;
}

int GetGetOriginalD( const Get *get )
{
   return get && get->hasFocus && get->type == 'D' ? get->original.d : 0;
}

xBool GetGetOriginalL( const Get *get )
{
   return get && get->hasFocus && get->type == 'L' ? get->original.l : F;
}

double GetGetOriginalN( const Get *get )
{
   return get && get->hasFocus && get->type == 'N' ? get->original.n : 0;
}

const char *GetGetPicture( const Get *get )
{
   return get ? get->picture : NULL;
}

int GetGetPos( const Get *get )
{
   return get ? get->pos : NIL;
}

GetBlock GetGetPostBlock( const Get *get )
{
   return get ? get->postBlock : NULL;
}

GetBlock GetGetPreBlock( const Get *get )
{
   return get ? get->preBlock : NULL;
}

PushButton *GetGetPushButton( const Get *get )
{
   return IIF( get && get->controlType == GET_CONTROL_PUSHBUTTON, ( PushButton * )get->control, NULL );
}

RadioGroup *GetGetRadioGroup( const Get *get )
{
   return IIF( get && get->controlType == GET_CONTROL_RADIOGROUP, ( RadioGroup * )get->control, NULL );
}

GetReaderBlock GetGetReader( const Get *get )
{
   return get ? get->reader : NULL;
}

xBool GetGetRejected( const Get *get )
{
   return get ? get->rejected : F;
}

int GetGetRow( const Get *get )
{
   return get ? get->row : 0;
}

TBrowse *GetGetTBrowse( const Get *get )
{
   return IIF( get && get->controlType == GET_CONTROL_TBROWSE, ( TBrowse * )get->control, NULL );
}

char GetGetType( const Get *get )
{
   return get ? get->type : 'U';
}

xBool GetGetTypeOut( const Get *get )
{
   return get ? get->typeOut : F;
}

xBool GetSetBuffer( Get *get, const char *buffer )
{
   uint32_t *chars;
   int       count;

   if( !get || !get->hasFocus || !buffer )
      return F;

   chars = xgrab( ( strlen( buffer ) + 1 ) * sizeof( uint32_t ) );
   count = transformDecode( buffer, chars );
   for( int i = 0; i < get->length; ++i )
      get->chars[ i ] = IIF( i < count, chars[ i ], ' ' );

   xfree( chars );
   getSync( get );

   return T;
}

xBool GetSetCapCol( Get *get, int capCol )
{
   if( !get )
      return F;

   get->capCol = capCol;

   return T;
}

xBool GetSetCapRow( Get *get, int capRow )
{
   if( !get )
      return F;

   get->capRow = capRow;

   return T;
}

xBool GetSetCaption( Get *get, const char *caption )
{
   if( !get )
      return F;

   getText( &get->caption, caption, "" );

   return T;
}

xBool GetSetCargo( Get *get, void *cargo )
{
   if( !get )
      return F;

   get->cargo = cargo;

   return T;
}

xBool GetSetCheckBox( Get *get, CheckBox *checkBox )
{
   return getSetControl( get, GET_CONTROL_CHECKBOX, checkBox, 'L' );
}

xBool GetSetClear( Get *get, xBool clear )
{
   if( !get )
      return F;

   get->clear = clear;

   return T;
}

xBool GetSetCol( Get *get, int col )
{
   if( !get )
      return F;

   get->col = col;

   return T;
}

xBool GetSetColorSpec( Get *get, const char *colorSpec )
{
   if( !get )
      return F;

   if( colorSpec )
      getText( &get->colorSpec, colorSpec, NULL );
   else
   {
      xfree( get->colorSpec );
      get->colorSpec = getDefaultColor();
   }

   return T;
}

xBool GetSetExitState( Get *get, int exitState )
{
   if( !get )
      return F;

   get->exitState = exitState;

   return T;
}

xBool GetSetListBox( Get *get, ListBox *listBox )
{
   return getSetControl( get, GET_CONTROL_LISTBOX, listBox, IIF( get && get->type == 'C', 'C', 'N' ) );
}

xBool GetSetMessage( Get *get, const char *message )
{
   if( !get )
      return F;

   getText( &get->message, message, "" );

   return T;
}

xBool GetSetMinus( Get *get, xBool minus )
{
   if( !get )
      return F;

   get->minus = minus;

   return T;
}

xBool GetSetName( Get *get, const char *name )
{
   if( !get )
      return F;

   getText( &get->name, name, "" );

   return T;
}

xBool GetSetPicture( Get *get, const char *picture )
{
   if( !get )
      return F;

   getText( &get->picture, picture, NULL );
   if( get->hasFocus )
   {
      getPicture( get );
      getPutVariable( get, F, T );
      getSetPosition( get, getFirstEditable( get ) );
      getSync( get );
   }

   return T;
}

xBool GetSetPostBlock( Get *get, GetBlock postBlock )
{
   if( !get )
      return F;

   get->postBlock = postBlock;

   return T;
}

xBool GetSetPreBlock( Get *get, GetBlock preBlock )
{
   if( !get )
      return F;

   get->preBlock = preBlock;

   return T;
}

xBool GetSetPushButton( Get *get, PushButton *pushButton )
{
   return getSetControl( get, GET_CONTROL_PUSHBUTTON, pushButton, 'L' );
}

xBool GetSetRadioGroup( Get *get, RadioGroup *radioGroup )
{
   return getSetControl( get, GET_CONTROL_RADIOGROUP, radioGroup, IIF( get && get->type == 'C', 'C', 'N' ) );
}

xBool GetSetReader( Get *get, GetReaderBlock reader )
{
   if( !get )
      return F;

   get->reader = reader;

   return T;
}

xBool GetSetRow( Get *get, int row )
{
   if( !get )
      return F;

   get->row = row;

   return T;
}

xBool GetSetTBrowse( Get *get, TBrowse *browse )
{
   return getSetControl( get, GET_CONTROL_TBROWSE, browse, 0 );
}

xBool GetAssign( Get *get )
{
   uint32_t *chars;
   int       count;

   if( !get || !get->hasFocus )
      return F;

   switch( get->type )
   {
   case 'N':
      *get->value.n = getUnTransformNumber( get );
      break;

   case 'D':
      *get->value.d = getUnTransformDate( get );
      break;

   case 'L':
      *get->value.l = getUnTransformLogical( get );
      break;

   default:
      chars = getAssemble( get, &count );
      getStoreText( get, chars, count );
      xfree( chars );
   }

   return T;
}

xBool GetColorDisp( Get *get, const char *colorSpec )
{
   if( !get )
      return F;

   if( colorSpec )
      getText( &get->colorSpec, colorSpec, NULL );

   return GetDisplay( get );
}

static xBool getSameTrimmed( const char *left, const char *right )
{
   size_t leftLength  = strlen( left );
   size_t rightLength = strlen( right );

   while( leftLength > 0 && left[ leftLength - 1 ] == ' ' )
      --leftLength;

   while( rightLength > 0 && right[ rightLength - 1 ] == ' ' )
      --rightLength;

   return leftLength == rightLength && memcmp( left, right, leftLength ) == 0;
}

int getControlPosition( Get *get )
{
   const char *value;
   int         count;

   if( get->type == 'N' )
   {
      double number = GetVarGetN( get );

      count = IIF( get->controlType == GET_CONTROL_LISTBOX, ListBoxGetItemCount( get->control ),
                   IIF( get->controlType == GET_CONTROL_RADIOGROUP, RadioGroupGetItemCount( get->control ), 0 ) );

      return IIF( number >= 1 && number <= count, ( int )number, 0 );
   }

   if( get->type != 'C' )
      return 0;

   value = get->value.c;
   if( get->controlType == GET_CONTROL_LISTBOX )
   {
      count = ListBoxGetItemCount( get->control );
      for( int i = 1; i <= count; ++i )
      {
         const char *data = ListBoxGetData( get->control, i );

         if( getSameTrimmed( IIF( data, data, ListBoxGetText( get->control, i ) ), value ) )
            return i;
      }
   }
   else if( get->controlType == GET_CONTROL_RADIOGROUP )
   {
      count = RadioGroupGetItemCount( get->control );
      for( int i = 1; i <= count; ++i )
      {
         RadioButto *radioButto = RadioGroupGetItem( get->control, i );
         const char *data       = RadioButtoGetData( radioButto );
         char       *caption;
         char       *accel;
         xBool       same;

         if( data )
         {
            if( getSameTrimmed( data, value ) )
               return i;

            continue;
         }

         caption = xstrdup( RadioButtoGetCaption( radioButto ) );
         if( ( accel = strchr( caption, '&' ) ) != NULL )
            memmove( accel, accel + 1, strlen( accel ) );

         same = getSameTrimmed( caption, value );
         xfree( caption );
         if( same )
            return i;
      }
   }

   return 0;
}

static xBool getDisplayControl( Get *get )
{
   int position = getControlPosition( get );

   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      if( !CheckBoxGetHasFocus( get->control ) )
         CheckBoxSelect( get->control, GetVarGetL( get ) );

      return CheckBoxDisplay( get->control );

   case GET_CONTROL_LISTBOX:
      if( !ListBoxGetHasFocus( get->control ) )
         ListBoxSelect( get->control, position );

      return ListBoxDisplay( get->control );

   case GET_CONTROL_PUSHBUTTON:
      return PushButtonDisplay( get->control );

   case GET_CONTROL_RADIOGROUP:
      if( !RadioGroupGetHasFocus( get->control ) )
         RadioGroupSelect( get->control, position );

      return RadioGroupDisplay( get->control );

   case GET_CONTROL_TBROWSE:
      return TBrowseForceStable( get->control );

   default:
      return F;
   }
}

xBool GetDisplay( Get *get )
{
   char      color[ CLRSTR_LEN ];
   int       dispPos = 1;
   int       endCol  = 0;
   xBool     placed  = F;
   uint32_t *shown;

   if( !get )
      return F;

   if( get->controlType != GET_CONTROL_NONE )
      return getDisplayControl( get );

   if( !get->hasFocus )
   {
      getPicture( get );
      getPutVariable( get, F, F );
   }

   shown = xgrab( ( size_t )( get->length + 1 ) * sizeof( uint32_t ) );
   memcpy( shown, get->chars, ( size_t )get->length * sizeof( uint32_t ) );
   if( get->type == 'N' && get->hasFocus && !get->minusPrinted && get->decPos >= 2 && get->decPos <= get->length && get->minus2 &&
       get->pos > get->decPos )
   {
      xBool zero = T;

      for( int i = 0; i < get->decPos - 1; ++i )
      {
         if( shown[ i ] >= '1' && shown[ i ] <= '9' )
            zero = F;
      }

      if( zero )
      {
         shown[ get->decPos - 2 ] = '-';
         shown[ get->decPos - 1 ] = '.';
      }
   }

   get->dispLen = IIF( get->width > 0, get->width, get->length );
   if( get->dispLen != get->length && get->pos != NIL )
   {
      int last = get->length - get->dispLen + 1;

      if( get->dispLen > 8 )
         dispPos = get->pos - get->dispLen + 4;
      else
         dispPos = get->pos - get->dispLen / 2;

      dispPos = IIF( dispPos > last, last, dispPos );
      dispPos = IIF( dispPos < 1, 1, dispPos );
   }

   DispBegin();
   if( *get->caption )
   {
      uint32_t *caption = xgrab( ( strlen( get->caption ) + 1 ) * sizeof( uint32_t ) );
      int       count   = transformDecode( get->caption, caption );
      int       accel   = -1;

      for( int i = 0; i < count - 1; ++i )
      {
         if( caption[ i ] == '&' )
         {
            memmove( &caption[ i ], &caption[ i + 1 ], ( size_t )( count - i - 1 ) * sizeof( uint32_t ) );
            --count;
            accel = i;
            break;
         }
      }

      getWrite( get->capRow, get->capCol, caption, count, getColor( get, 3, color, sizeof( color ) ) );
      if( accel >= 0 )
         getWrite( get->capRow, get->capCol + accel, &caption[ accel ], 1, getColor( get, 4, color, sizeof( color ) ) );

      xfree( caption );
   }

   if( !get->suppress || dispPos != get->oldDisp )
   {
      int count = get->length - dispPos + 1;

      count = IIF( count > get->dispLen, get->dispLen, count );
      getWrite( get->row, get->col, &shown[ dispPos - 1 ], count, getColor( get, IIF( get->hasFocus, 2, 1 ), color, sizeof( color ) ) );
      endCol = get->col + IIF( get->dispLen < get->length, get->dispLen, get->length );
      placed = T;
   }

   if( get->pos != NIL )
      SetPos( get->row, get->col + get->pos - dispPos );
   else if( placed )
      SetPos( get->row, endCol );

   DispEnd();
   xfree( shown );
   get->oldDisp  = dispPos;
   get->suppress = F;
   getSync( get );

   return T;
}

xBool GetKillFocus( Get *get )
{
   xBool hadFocus;

   if( !get )
      return F;

   hadFocus      = get->hasFocus;
   get->hasFocus = F;
   get->pos      = NIL;
   get->decPos   = NIL;
   get->clear    = F;
   get->minus    = F;
   get->changed  = F;
   get->typeOut  = F;
   if( hadFocus )
      GetDisplay( get );

   if( get->type == 'C' )
   {
      xfree( get->original.c );
      get->original.c = NULL;
   }

   getSync( get );

   return T;
}

xBool GetReset( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   getPutVariable( get, F, T );
   getSetPosition( get, getFirstEditable( get ) );
   get->clear    = getHasFunction( get, 'K' ) || get->type == 'N';
   get->edit     = F;
   get->minus    = F;
   get->rejected = F;
   get->typeOut  = get->pos == NIL;

   return GetDisplay( get );
}

xBool GetSetFocus( Get *get )
{
   if( !get )
      return F;

   if( get->hasFocus )
      return T;

   get->hasFocus = T;
   get->rejected = F;
   switch( get->type )
   {
   case 'N':
      get->original.n = *get->value.n;
      break;

   case 'D':
      get->original.d = *get->value.d;
      break;

   case 'L':
      get->original.l = *get->value.l;
      break;

   default:
      xfree( get->original.c );
      get->original.c = xstrdup( get->value.c );
   }

   getPicture( get );
   getPutVariable( get, F, F );
   get->changed = F;
   get->clear   = getHasFunction( get, 'K' ) || get->type == 'N';
   get->edit    = F;
   get->pos     = NIL;
   getSetPosition( get, 1 );
   get->minusPrinted = F;
   get->minus        = F;
   get->decPos       = NIL;
   if( get->type == 'N' )
   {
      uint32_t point = IIF( getHasFunction( get, 'E' ), ',', '.' );

      get->decPos = get->length + 1;
      for( int i = 0; i < get->length; ++i )
      {
         if( get->chars[ i ] == point )
         {
            get->decPos = i + 1;
            break;
         }
      }

      get->minus2 = *get->value.n < 0;
   }

   return GetDisplay( get );
}

xBool GetUndo( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   switch( get->type )
   {
   case 'N':
      *get->value.n = get->original.n;
      break;

   case 'D':
      *get->value.d = get->original.d;
      break;

   case 'L':
      *get->value.l = get->original.l;
      break;

   default:
      GetVarPutC( get, get->original.c );
   }

   getPutVariable( get, F, F );
   GetReset( get );
   get->changed = F;

   return T;
}

const char *GetUnTransformC( Get *get )
{
   static char *text;
   uint32_t    *chars;
   int          count;

   if( !get || !get->hasFocus || get->type != 'C' )
      return NULL;

   chars = xgrab( ( size_t )( get->length + 1 ) * sizeof( uint32_t ) );
   count = getUnTransform( get, chars );
   xfree( text );
   text = getEncode( chars, count );
   xfree( chars );

   return text;
}

int GetUnTransformD( Get *get )
{
   return get && get->hasFocus && get->type == 'D' ? getUnTransformDate( get ) : 0;
}

xBool GetUnTransformL( Get *get )
{
   return get && get->hasFocus && get->type == 'L' && getUnTransformLogical( get );
}

double GetUnTransformN( Get *get )
{
   return get && get->hasFocus && get->type == 'N' ? getUnTransformNumber( get ) : 0;
}

xBool GetUpdateBuffer( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   getPutVariable( get, T, T );

   return GetDisplay( get );
}

const char *GetVarGetC( Get *get )
{
   return get && get->type == 'C' ? get->value.c : NULL;
}

int GetVarGetD( Get *get )
{
   return get && get->type == 'D' ? *get->value.d : 0;
}

xBool GetVarGetL( Get *get )
{
   return get && get->type == 'L' ? *get->value.l : F;
}

double GetVarGetN( Get *get )
{
   return get && get->type == 'N' ? *get->value.n : 0;
}

xBool GetVarPutC( Get *get, const char *value )
{
   uint32_t *chars;
   int       count;

   if( !get || get->type != 'C' || !value )
      return F;

   chars = xgrab( ( strlen( value ) + 1 ) * sizeof( uint32_t ) );
   count = transformDecode( value, chars );
   getStoreText( get, chars, count );
   xfree( chars );

   return T;
}

xBool GetVarPutD( Get *get, int value )
{
   if( !get || get->type != 'D' )
      return F;

   *get->value.d = value;

   return T;
}

xBool GetVarPutL( Get *get, xBool value )
{
   if( !get || get->type != 'L' )
      return F;

   *get->value.l = IIF( value, T, F );

   return T;
}

xBool GetVarPutN( Get *get, double value )
{
   if( !get || get->type != 'N' )
      return F;

   *get->value.n = value;

   return T;
}

int GetHitTest( Get *get, int row, int col )
{
   if( !get )
      return HTNOWHERE;

   switch( get->controlType )
   {
   case GET_CONTROL_CHECKBOX:
      return CheckBoxHitTest( get->control, row, col );

   case GET_CONTROL_LISTBOX:
      return ListBoxHitTest( get->control, row, col );

   case GET_CONTROL_PUSHBUTTON:
      return PushButtonHitTest( get->control, row, col );

   case GET_CONTROL_RADIOGROUP:
      return RadioGroupHitTest( get->control, row, col );

   case GET_CONTROL_TBROWSE:
      return TBrowseHitTest( get->control, row, col );

   default:
      break;
   }

   if( row == get->row && col >= get->col && col < get->col + get->dispLen )
      return HTCLIENT;

   if( *get->caption && row == get->capRow && col >= get->capCol && col < get->capCol + getCaptionLength( get->caption ) )
      return HTCAPTION;

   return HTNOWHERE;
}

xBool GetEnd( Get *get )
{
   int last;
   int pos;

   if( !get || !get->hasFocus )
      return F;

   last = get->length;
   while( last > 0 && get->chars[ last - 1 ] == ' ' )
      --last;

   ++last;
   if( last > 2 && !getIsEditable( get, last - 1 ) )
   {
      for( int i = last - 2; i >= getFirstEditable( get ) && i >= 1; --i )
      {
         if( getIsEditable( get, i ) )
         {
            if( get->chars[ i - 1 ] != ' ' )
               break;

            last = i;
         }
      }
   }

   last = IIF( last > get->maxEdit, get->maxEdit, last );
   pos  = IIF( get->pos < last || get->pos == getLastEditable( get ), last, get->maxEdit );
   for( int i = pos; i >= getFirstEditable( get ) && i > 0; --i )
   {
      if( getIsEditable( get, i ) )
      {
         getSetPosition( get, i );
         break;
      }
   }

   get->clear    = F;
   get->typeOut  = get->pos == NIL;
   get->suppress = T;

   return GetDisplay( get );
}

xBool GetHome( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   getSetPosition( get, getFirstEditable( get ) );
   get->clear    = F;
   get->typeOut  = get->pos == NIL;
   get->suppress = T;

   return GetDisplay( get );
}

xBool GetLeft( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( getLeftLow( get ) )
   {
      get->suppress = T;
      GetDisplay( get );
   }

   return T;
}

xBool GetRight( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( getRightLow( get ) )
   {
      get->suppress = T;
      GetDisplay( get );
   }

   return T;
}

xBool GetToDecPos( Get *get )
{
   if( !get || !get->hasFocus || get->type != 'N' )
      return F;

   if( get->clear )
      GetDelEnd( get );

   getPutNumber( get, getUnTransformNumber( get ), F );
   getSetPosition( get, get->decPos );
   get->changed = T;
   if( get->minus && getUnTransformNumber( get ) == 0 )
   {
      GetBackspace( get );
      GetOverStrike( get, "-" );
   }

   return GetDisplay( get );
}

xBool GetWordLeft( Get *get )
{
   int pos;

   if( !get || !get->hasFocus )
      return F;

   get->clear = F;
   if( get->pos == getFirstEditable( get ) )
   {
      get->typeOut = T;
      return T;
   }

   get->typeOut = F;
   pos          = IIF( get->pos >= 1 && get->pos <= get->length && get->chars[ get->pos - 1 ] == ' ', get->pos, get->pos - 1 );
   while( pos > 1 && get->chars[ pos - 1 ] == ' ' )
      --pos;

   while( pos > 1 && get->chars[ pos - 1 ] != ' ' )
      --pos;

   getSetPosition( get, IIF( pos > 1, pos + 1, 1 ) );
   get->suppress = T;

   return GetDisplay( get );
}

xBool GetWordRight( Get *get )
{
   int pos;

   if( !get || !get->hasFocus )
      return F;

   get->clear = F;
   if( get->pos == get->maxEdit )
   {
      get->typeOut = T;
      return T;
   }

   get->typeOut = F;
   pos          = get->pos;
   while( pos < get->maxEdit && get->chars[ pos - 1 ] != ' ' )
      ++pos;

   while( pos < get->maxEdit && get->chars[ pos - 1 ] == ' ' )
      ++pos;

   getSetPosition( get, pos );
   get->suppress = T;

   return GetDisplay( get );
}

xBool GetBackspace( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( getBackspaceLow( get ) )
      GetDisplay( get );

   return T;
}

xBool GetDelete( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   getDeleteLow( get );

   return GetDisplay( get );
}

xBool GetDelEnd( Get *get )
{
   int pos;

   if( !get || !get->hasFocus )
      return F;

   pos = get->pos;
   getSetPosition( get, get->maxEdit );
   getDeleteLow( get );
   while( get->pos > pos )
   {
      if( !getBackspaceLow( get ) )
         break;
   }

   return GetDisplay( get );
}

xBool GetDelLeft( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( getLeftLow( get ) )
   {
      getDeleteLow( get );
      GetRight( get );
   }

   return GetDisplay( get );
}

xBool GetDelRight( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( getRightLow( get ) )
   {
      getDeleteLow( get );
      GetLeft( get );
   }

   return GetDisplay( get );
}

xBool GetDelWordLeft( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   if( get->pos < 1 || get->pos > get->length )
      return T;

   if( get->chars[ get->pos - 1 ] != ' ' )
   {
      if( get->pos > 1 && get->chars[ get->pos - 2 ] == ' ' )
         getBackspaceLow( get );
      else
      {
         GetWordRight( get );
         GetLeft( get );
      }
   }

   if( get->pos <= get->length && get->chars[ get->pos - 1 ] == ' ' )
      getDeleteLow( get );

   while( get->pos > 1 && get->pos <= get->length + 1 && get->chars[ get->pos - 2 ] != ' ' )
   {
      if( !getBackspaceLow( get ) )
         break;
   }

   return GetDisplay( get );
}

xBool GetDelWordRight( Get *get )
{
   if( !get || !get->hasFocus )
      return F;

   get->clear = F;
   if( get->pos == get->maxEdit )
   {
      get->typeOut = T;
      return T;
   }

   get->typeOut = F;
   for( int guard = get->length; get->pos <= get->maxEdit && get->chars[ get->pos - 1 ] != ' ' && guard > 0; --guard )
      getDeleteLow( get );

   if( get->pos <= get->maxEdit )
      getDeleteLow( get );

   return GetDisplay( get );
}

xBool GetInsert( Get *get, const char *text )
{
   if( !get || !get->hasFocus || !text )
      return F;

   getEnter( get, text, T );

   return T;
}

xBool GetOverStrike( Get *get, const char *text )
{
   if( !get || !get->hasFocus || !text )
      return F;

   getEnter( get, text, F );

   return T;
}

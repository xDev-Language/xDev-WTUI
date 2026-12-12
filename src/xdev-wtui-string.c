#include "xdev-wtui-internal.h"

static size_t stringOffset( const char *text, size_t length, int position )
{
   size_t   offset = 0;
   uint32_t character;

   while( position-- > 0 && offset < length )
      utf8Decode( text, length, &offset, &character );

   return offset;
}

static const char *stringKeep( char **buffer, char *result )
{
   xfree( *buffer );
   *buffer = result;

   return result;
}

static const char *stringPad( char **buffer, const char *text, int length, const char *fill, char side )
{
   size_t   bytes;
   size_t   cut = 0;
   size_t   fillBytes;
   size_t   pad = 0;
   size_t   left;
   char    *result;
   uint32_t character;
   int      count = 0;

   if( length <= 0 )
      return "";

   text  = IIF( text, text, "" );
   fill  = IIF( fill && *fill, fill, " " );
   bytes = strlen( text );
   while( count < length && cut < bytes )
   {
      utf8Decode( text, bytes, &cut, &character );
      ++count;
   }

   if( count < length )
      pad = ( size_t )( length - count );

   left      = IIF( side == 'L', pad, IIF( side == 'C', pad / 2, 0 ) );
   fillBytes = stringOffset( fill, strlen( fill ), 1 );
   result    = xgrab( cut + pad * fillBytes + 1 );
   for( size_t i = 0; i < left; ++i )
      memcpy( result + i * fillBytes, fill, fillBytes );

   memcpy( result + left * fillBytes, text, cut );
   for( size_t i = left; i < pad; ++i )
      memcpy( result + cut + i * fillBytes, fill, fillBytes );

   result[ cut + pad * fillBytes ] = '\0';

   return stringKeep( buffer, result );
}

static size_t stringDelimiter( const char *text, size_t length, const char *delimiter, size_t delimiterLength )
{
   if( !delimiter )
   {
      if( *text != '\r' && *text != '\n' )
         return 0;

      return IIF( length > 1 && text[ 1 ] == IIF( *text == '\r', '\n', '\r' ), 2, 1 );
   }

   if( delimiterLength == 0 || length < delimiterLength )
      return 0;

   return IIF( memcmp( text, delimiter, delimiterLength ) == 0, delimiterLength, 0 );
}

static const char *stringCopy( char **buffer, const char *text, size_t bytes )
{
   char *result = xgrab( bytes + 1 );

   memcpy( result, text, bytes );
   result[ bytes ] = '\0';

   return stringKeep( buffer, result );
}

static size_t stringTrimmed( const char *text )
{
   size_t length = strlen( text );

   while( length > 0 && text[ length - 1 ] == ' ' )
      --length;

   return length;
}

static const char *stringCase( char **buffer, const char *text, xBool upper )
{
   size_t   length;
   size_t   offset = 0;
   size_t   used   = 0;
   char    *result;
   uint32_t character;

   text   = IIF( text, text, "" );
   length = strlen( text );
   result = xgrab( length + 1 );
   while( offset < length )
   {
      size_t   start = offset;
      uint32_t changed;

      utf8Decode( text, length, &offset, &character );
      changed = IIF( upper, transformUpper( character ), transformLower( character ) );
      if( changed == character )
      {
         memcpy( result + used, text + start, offset - start );
         used += offset - start;
      }
      else
         used += utf8Encode( result + used, changed );
   }

   result[ used ] = '\0';

   return stringKeep( buffer, result );
}

const char *AllTrim( const char *text )
{
   static char *buffer;

   text = LTrim( text );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

int Asc( const char *text )
{
   size_t   offset = 0;
   uint32_t character;

   if( !text || !*text )
      return 0;

   utf8Decode( text, strlen( text ), &offset, &character );

   return ( int )character;
}

int At( const char *search, const char *text, int start )
{
   size_t   length;
   size_t   searchLength;
   size_t   offset;
   uint32_t character;
   int      position;

   if( !search || !*search || !text )
      return 0;

   position     = IIF( start == NIL || start < 1, 1, start );
   length       = strlen( text );
   searchLength = strlen( search );
   offset       = stringOffset( text, length, position - 1 );
   while( offset < length && searchLength <= length - offset )
   {
      if( memcmp( text + offset, search, searchLength ) == 0 )
         return position;

      utf8Decode( text, length, &offset, &character );
      ++position;
   }

   return 0;
}

ITEM *ATokens( const char *text, const char *delimiter )
{
   ITEM  *array = ItemArrayNew( 0 );
   ITEM  *token = ItemNew( NULL );
   size_t length;
   size_t delimiterLength = IIF( delimiter, strlen( delimiter ), 0 );
   size_t start           = 0;
   size_t offset          = 0;

   text   = IIF( text, text, "" );
   length = strlen( text );
   while( offset < length )
   {
      size_t skip = stringDelimiter( text + offset, length - offset, delimiter, delimiterLength );

      if( skip == 0 )
      {
         ++offset;
         continue;
      }

      ItemPutCL( token, text + start, offset - start );
      ArrayAdd( array, token );
      offset += skip;
      start = offset;
   }

   ItemPutCL( token, text + start, length - start );
   ArrayAdd( array, token );
   ItemRelease( token );

   return array;
}

const char *Chr( int code )
{
   static char buffer[ 5 ];

   if( code <= 0 )
      return "";

   buffer[ utf8Encode( buffer, ( uint32_t )code ) ] = '\0';

   return buffer;
}

const char *Eol( const char *text )
{
   size_t   length = IIF( text, strlen( text ), 0 );
   size_t   offset = 0;
   uint32_t character;
   xBool    lf = F;
   xBool    cr = F;

   while( offset < length )
   {
      const unsigned char *p = ( const unsigned char * )text + offset;

      if( p[ 0 ] == 0xC2 && p[ 1 ] == 0x8D && p[ 2 ] == '\n' )
         offset += 3;
      else if( p[ 0 ] == 0x8D && p[ 1 ] == '\n' )
         offset += 2;
      else if( p[ 0 ] == '\r' && p[ 1 ] == '\n' )
         return "\r\n";
      else
      {
         if( p[ 0 ] == '\n' )
            lf = T;
         else if( p[ 0 ] == '\r' )
            cr = T;

         utf8Decode( text, length, &offset, &character );
      }
   }

   if( lf )
      return "\n";

   if( cr )
      return "\r";

#if defined( _WIN32 )
   return "\r\n";
#else
   return "\n";
#endif
}

static xBool stringIsLower( uint32_t character )
{
   return transformUpper( character ) != character || character == 0xDF || character == 0x138 || character == 0x149;
}

xBool IsAlpha( const char *text )
{
   int character = Asc( text );

   return IIF( transformLower( ( uint32_t )character ) != ( uint32_t )character || stringIsLower( ( uint32_t )character ), T, F );
}

xBool IsDigit( const char *text )
{
   return transformIsDigit( ( uint32_t )Asc( text ) );
}

xBool IsLower( const char *text )
{
   return IIF( stringIsLower( ( uint32_t )Asc( text ) ), T, F );
}

xBool IsUpper( const char *text )
{
   uint32_t character = ( uint32_t )Asc( text );

   return IIF( transformLower( character ) != character, T, F );
}

const char *Left( const char *text, int count )
{
   static char *buffer;

   if( !text || count <= 0 )
      return "";

   return stringCopy( &buffer, text, stringOffset( text, strlen( text ), count ) );
}

int Len( const char *text )
{
   size_t   length;
   size_t   offset = 0;
   uint32_t character;
   int      count = 0;

   if( !text )
      return 0;

   length = strlen( text );
   while( offset < length && count < INT_MAX )
   {
      utf8Decode( text, length, &offset, &character );
      ++count;
   }

   return count;
}

const char *Lower( const char *text )
{
   static char *buffer;

   return stringCase( &buffer, text, F );
}

const char *LTrim( const char *text )
{
   if( !text )
      return "";

   while( *text == ' ' )
      ++text;

   return text;
}

const char *OsTrim( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

const char *PadC( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'C' );
}

const char *PadL( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'L' );
}

const char *PadR( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'R' );
}

int RAt( const char *search, const char *text )
{
   size_t   length;
   size_t   searchLength;
   size_t   offset = 0;
   uint32_t character;
   int      position = 1;
   int      found    = 0;

   if( !search || !*search || !text )
      return 0;

   length       = strlen( text );
   searchLength = strlen( search );
   while( offset < length && searchLength <= length - offset )
   {
      if( memcmp( text + offset, search, searchLength ) == 0 )
         found = position;

      utf8Decode( text, length, &offset, &character );
      ++position;
   }

   return found;
}

const char *Replicate( const char *text, int count )
{
   static char *buffer;
   size_t       length = IIF( text, strlen( text ), 0 );
   char        *result;

   if( count <= 0 || length == 0 || length > ( SIZE_MAX - 1 ) / ( size_t )count )
      return "";

   result = xgrab( length * ( size_t )count + 1 );
   for( int i = 0; i < count; ++i )
      memcpy( result + ( size_t )i * length, text, length );

   result[ length * ( size_t )count ] = '\0';

   return stringKeep( &buffer, result );
}

const char *Right( const char *text, int count )
{
   int total;

   if( !text || count == 0 )
      return "";

   total = Len( text );
   if( count < 0 || count >= total )
      return text;

   return text + stringOffset( text, strlen( text ), total - count );
}

const char *RTrim( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

const char *Space( int count )
{
   static char *buffer;
   char        *result;

   if( count <= 0 )
      return "";

   result = xgrab( ( size_t )count + 1 );
   memset( result, ' ', ( size_t )count );
   result[ count ] = '\0';

   return stringKeep( &buffer, result );
}

const char *Str( double number, int length, int decimals )
{
   static char *buffer;
   int          width;
   int          places;
   char        *result;

   transformNumberSize( number, &width, &places );
   if( places > 0 )
      width -= places + 1;

   if( decimals != NIL )
      places = IIF( decimals < 0, 0, MIN( decimals, 255 ) );
   else if( length != NIL && length >= 1 )
      places = 0;

   if( length != NIL && length >= 1 )
      width = length;
   else if( places > 0 )
      width += places + 1;

   result = xgrab( ( size_t )width + 1 );
   transformStr( number, width, places, result );
   while( result[ 0 ] == '*' && places > 0 && isfinite( number ) )
   {
      int over = snprintf( NULL, 0, "%.*f", places, Round( number, places ) ) - width;

      places = IIF( over < places, places - MAX( over, 1 ), 0 );
      transformStr( number, width, places, result );
   }

   return stringKeep( &buffer, result );
}

const char *StrF( const char *format, ... )
{
   va_list     args;
   const char *result;

   va_start( args, format );
   result = StrV( format, args );
   va_end( args );

   return result;
}

const char *StrTran( const char *text, const char *search, const char *replace, int start, int count )
{
   static char *buffer;
   size_t       length;
   size_t       searchLength;
   size_t       replaceLength;
   size_t       offset = 0;
   size_t       used   = 0;
   size_t       size;
   char        *result;
   int          occurrence = 0;
   int          replaced   = 0;

   text          = IIF( text, text, "" );
   replace       = IIF( replace, replace, "" );
   length        = strlen( text );
   searchLength  = IIF( search, strlen( search ), 0 );
   replaceLength = strlen( replace );
   start         = IIF( start == NIL || start < 1, 1, start );

   size   = length + 1;
   result = xgrab( size );
   while( offset < length )
   {
      if( searchLength && ( count == NIL || replaced < count ) && searchLength <= length - offset &&
          memcmp( text + offset, search, searchLength ) == 0 )
      {
         if( ++occurrence >= start )
         {
            if( replaceLength > searchLength )
            {
               size += replaceLength - searchLength;
               result = xrealloc( result, size );
            }

            memcpy( result + used, replace, replaceLength );
            used += replaceLength;
            ++replaced;
         }
         else
         {
            memcpy( result + used, text + offset, searchLength );
            used += searchLength;
         }

         offset += searchLength;
      }
      else
         result[ used++ ] = text[ offset++ ];
   }

   result[ used ] = '\0';

   return stringKeep( &buffer, result );
}

const char *StrV( const char *format, va_list args )
{
   static char *buffer;
   va_list      copy;
   char        *result;
   int          length;

   if( !format )
      return "";

   va_copy( copy, args );
   length = vsnprintf( NULL, 0, format, copy );
   va_end( copy );
   if( length < 0 )
      return "";

   result = xgrab( ( size_t )length + 1 );
   vsnprintf( result, ( size_t )length + 1, format, args );

   return stringKeep( &buffer, result );
}

const char *Stuff( const char *text, int start, int count, const char *insert )
{
   static char *buffer;
   size_t       length;
   size_t       insertLength;
   size_t       position;
   size_t       end;
   char        *result;

   text         = IIF( text, text, "" );
   insert       = IIF( insert, insert, "" );
   length       = strlen( text );
   insertLength = strlen( insert );
   position     = IIF( start < 0, length, stringOffset( text, length, start - 1 ) );
   end          = IIF( count < 0, length, position + stringOffset( text + position, length - position, count ) );

   result = xgrab( length - ( end - position ) + insertLength + 1 );
   memcpy( result, text, position );
   memcpy( result + position, insert, insertLength );
   memcpy( result + position + insertLength, text + end, length - end + 1 );

   return stringKeep( &buffer, result );
}

const char *SubStr( const char *text, int start, int count )
{
   static char *buffer;
   size_t       length;
   size_t       first;
   size_t       end;
   char        *result;

   if( count != NIL && count <= 0 )
      return "";

   text = IIF( text, text, "" );
   if( start < 0 )
   {
      int total = Len( text );

      start = IIF( start < -total, 1, total + start + 1 );
   }
   else if( start == 0 )
      start = 1;

   length = strlen( text );
   first  = stringOffset( text, length, start - 1 );
   if( first == length )
      return "";

   end    = IIF( count == NIL, length, first + stringOffset( text + first, length - first, count ) );
   result = xgrab( end - first + 1 );
   memcpy( result, text + first, end - first );
   result[ end - first ] = '\0';

   return stringKeep( &buffer, result );
}

const char *Upper( const char *text )
{
   static char *buffer;

   return stringCase( &buffer, text, T );
}

double Val( const char *text )
{
   enum
   {
      VAL_DIGITS = 20
   };

   double value  = 0;
   int    places = 0;
   int    digits = 0;
   xBool  negative;

   if( !text )
      return 0;

   while( *text == ' ' )
      ++text;

   negative = *text == '-';
   if( *text == '+' || *text == '-' )
      ++text;

   for( ; *text >= '0' && *text <= '9'; ++text )
   {
      if( digits < VAL_DIGITS )
      {
         value = value * 10 + ( *text - '0' );
         if( value != 0 )
            ++digits;
      }
      else
         --places;
   }

   if( *text == '.' )
   {
      for( ++text; *text >= '0' && *text <= '9'; ++text )
      {
         if( digits < VAL_DIGITS )
         {
            value = value * 10 + ( *text - '0' );
            if( value != 0 )
               ++digits;
            ++places;
         }
      }
   }

   if( places >= 0 )
      value /= pow( 10, places );
   else
      value *= pow( 10, -places );

   return IIF( negative, -value, value );
}

int Bin2I( const char *bytes )
{
   const unsigned char *p = ( const unsigned char * )bytes;

   return IIF( p, ( int )( int16_t )( uint16_t )( p[ 0 ] | ( p[ 1 ] << 8 ) ), 0 );
}

int Bin2L( const char *bytes )
{
   const unsigned char *p = ( const unsigned char * )bytes;

   return IIF(
      p,
      ( int )( int32_t )( ( uint32_t )p[ 0 ] | ( ( uint32_t )p[ 1 ] << 8 ) | ( ( uint32_t )p[ 2 ] << 16 ) | ( ( uint32_t )p[ 3 ] << 24 ) ),
      0 );
}

int Bin2W( const char *bytes )
{
   const unsigned char *p = ( const unsigned char * )bytes;

   return IIF( p, p[ 0 ] | ( p[ 1 ] << 8 ), 0 );
}

const char *I2Bin( int number )
{
   static char bytes[ 3 ];

   bytes[ 0 ] = ( char )( number & 0xFF );
   bytes[ 1 ] = ( char )( ( number >> 8 ) & 0xFF );

   return bytes;
}

const char *L2Bin( int number )
{
   static char bytes[ 5 ];
   uint32_t    value = ( uint32_t )number;

   for( int i = 0; i < 4; ++i )
      bytes[ i ] = ( char )( ( value >> ( 8 * i ) ) & 0xFF );

   return bytes;
}

const char *Descend( const char *text )
{
   static char *buffer;
   size_t       length;
   char        *result;

   text   = IIF( text, text, "" );
   length = strlen( text );
   result = xgrab( length + 1 );
   for( size_t i = 0; i < length; ++i )
      result[ i ] = ( char )( 256 - ( unsigned char )text[ i ] );

   result[ length ] = '\0';

   return stringKeep( &buffer, result );
}

static char stringSoundexLetter( uint32_t character )
{
   static const struct
   {
      uint32_t character;
      char     letter;
   } polish[] = {
      { 0x104, 'A' },
      { 0x106, 'C' },
      { 0x118, 'E' },
      { 0x141, 'L' },
      { 0x143, 'N' },
      { 0xD3,  'O' },
      { 0x15A, 'S' },
      { 0x179, 'Z' },
      { 0x17B, 'Z' }
   };

   character = transformUpper( character );
   if( character >= 'A' && character <= 'Z' )
      return ( char )character;

   for( size_t i = 0; i < sizeof( polish ) / sizeof( polish[ 0 ] ); ++i )
   {
      if( polish[ i ].character == character )
         return polish[ i ].letter;
   }

   return 0;
}

const char *Soundex( const char *text )
{
   static const char digits[] = "01230120022455012623010202";
   static char       result[ 5 ];
   size_t            length;
   size_t            offset   = 0;
   int               used     = 0;
   char              previous = 0;

   memcpy( result, "0000", 5 );
   text   = IIF( text, text, "" );
   length = strlen( text );
   while( offset < length && used < 4 )
   {
      uint32_t character;
      char     letter;
      char     digit;

      utf8Decode( text, length, &offset, &character );
      if( ( letter = stringSoundexLetter( character ) ) == 0 )
         continue;

      digit = digits[ letter - 'A' ];
      if( used == 0 )
         result[ used++ ] = letter;
      else if( digit != '0' && digit != previous )
         result[ used++ ] = digit;

      if( letter != 'H' && letter != 'W' )
         previous = digit;
   }

   return result;
}

/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-string.c
 *
 */

/* The text functions: they count characters of UTF-8, one character is one cell of the screen;
   a wrong byte of UTF-8 counts as one character. A text NULL works as "". A function that gives
   a new text keeps it in a buffer of its own: the result is valid until the next call of the same
   function and is not freed */

#include "xdev-wtui-internal.h"

/* ---------------------------------------------------------------------------------------------
   String: helpers
   --------------------------------------------------------------------------------------------- */

// The byte offset of the character at position, from 0, in text of length bytes; length when the
// text has fewer characters
static size_t stringOffset( const char *text, size_t length, int position )
{
   size_t   offset = 0;
   uint32_t character;

   while( position-- > 0 && offset < length )
      utf8Decode( text, length, &offset, &character );

   return offset;
}

// Keep result in the buffer of a function in place of the old one, which is freed only now, so
// that the new result may be made from the old one; result
static const char *stringKeep( char **buffer, char *result )
{
   xfree( *buffer );
   *buffer = result;

   return result;
}

// Text filled with the first character of fill (NULL or "": a space) to length characters: side
// 'L' on the left, 'C' on both sides (the odd one on the right), 'R' on the right; or cut to its
// first length characters when it is longer; "" for length 0 or less. The result is kept in
// *buffer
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

   text = IIF( text, text, "" );
   fill = IIF( fill && *fill, fill, " " );
   bytes = strlen( text );
   while( count < length && cut < bytes )
   {
      utf8Decode( text, bytes, &cut, &character );
      ++count;
   }

   if( count < length )
      pad = ( size_t )( length - count );

   left = IIF( side == 'L', pad, IIF( side == 'C', pad / 2, 0 ) );
   fillBytes = stringOffset( fill, strlen( fill ), 1 );
   result = xgrab( cut + pad * fillBytes + 1 );
   for( size_t i = 0; i < left; ++i )
      memcpy( result + i * fillBytes, fill, fillBytes );

   memcpy( result + left * fillBytes, text, cut );
   for( size_t i = left; i < pad; ++i )
      memcpy( result + cut + i * fillBytes, fill, fillBytes );

   result[ cut + pad * fillBytes ] = '\0';

   return stringKeep( buffer, result );
}

// The bytes of the delimiter at the start of text of length bytes, 0 when there is none: with
// delimiter NULL a line end (CR LF, LF CR, LF or CR), otherwise delimiter itself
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

// The first bytes of text as a new text kept in *buffer
static const char *stringCopy( char **buffer, const char *text, size_t bytes )
{
   char *result = xgrab( bytes + 1 );

   memcpy( result, text, bytes );
   result[ bytes ] = '\0';

   return stringKeep( buffer, result );
}

// The bytes of text without the spaces at its end
static size_t stringTrimmed( const char *text )
{
   size_t length = strlen( text );

   while( length > 0 && text[ length - 1 ] == ' ' )
      --length;

   return length;
}

// Text in upper case (upper T) or in lower case, letter by letter as transformUpper() and
// transformLower(); a wrong byte of UTF-8 stays as it is. The result is kept in *buffer
static const char *stringCase( char **buffer, const char *text, xBool upper )
{
   size_t   length;
   size_t   offset = 0;
   size_t   used = 0;
   char    *result;
   uint32_t character;

   text = IIF( text, text, "" );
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

/* ---------------------------------------------------------------------------------------------
   String
   --------------------------------------------------------------------------------------------- */

// Text without the spaces at its beginning and at its end. The result is valid until the next
// call of AllTrim()
const char *AllTrim( const char *text )
{
   static char *buffer;

   text = LTrim( text );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

// The code (Unicode) of the first character of text; 0 for "", 0xFFFD for a wrong byte of UTF-8
int Asc( const char *text )
{
   size_t   offset = 0;
   uint32_t character;

   if( !text || !*text )
      return 0;

   utf8Decode( text, strlen( text ), &offset, &character );

   return ( int )character;
}

// The position (from 1, in characters) of the first search in text from the character start (NIL
// or less than 1: from the beginning); 0 when it is not there or search is empty
int At( const char *search, const char *text, int start )
{
   size_t   length;
   size_t   searchLength;
   size_t   offset;
   uint32_t character;
   int      position;

   if( !search || !*search || !text )
      return 0;

   position = IIF( start == NIL || start < 1, 1, start );
   length = strlen( text );
   searchLength = strlen( search );
   offset = stringOffset( text, length, position - 1 );
   while( offset < length && searchLength <= length - offset )
   {
      if( memcmp( text + offset, search, searchLength ) == 0 )
         return position;

      utf8Decode( text, length, &offset, &character );
      ++position;
   }

   return 0;
}

// Split text into a new array of texts at each delimiter (NULL: at each line end, CR LF, LF CR,
// LF or CR); empty parts stay, so a text that ends with a delimiter gives an empty last element;
// the array has at least one element, "" for an empty text. The array is freed with
// ItemRelease()
ITEM *ATokens( const char *text, const char *delimiter )
{
   ITEM  *array = ItemArrayNew( 0 );
   ITEM  *token = ItemNew( NULL );
   size_t length;
   size_t delimiterLength = IIF( delimiter, strlen( delimiter ), 0 );
   size_t start = 0;
   size_t offset = 0;

   text = IIF( text, text, "" );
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

// The character of the code (Unicode) as UTF-8; "" for code 0 or less, which a text of C cannot
// hold; U+FFFD for a code that is not a character. The result is valid until the next call of
// Chr()
const char *Chr( int code )
{
   static char buffer[ 5 ];

   if( code <= 0 )
      return "";

   buffer[ utf8Encode( buffer, ( uint32_t )code ) ] = '\0';

   return buffer;
}

// The line end of text: "\r\n" when it has a CR LF, otherwise "\n" when it has an LF, otherwise
// "\r" when it has a CR; the line end of the system ("\r\n" on Windows, "\n" on other systems)
// when it has none or is NULL. The result is a constant text
const char *Eol( const char *text )
{
   xBool lf = F;
   xBool cr = F;

   for( ; text && *text; ++text )
   {
      if( text[ 0 ] == '\r' && text[ 1 ] == '\n' )
         return "\r\n";

      if( *text == '\n' )
         lf = T;
      else if( *text == '\r' )
         cr = T;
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

// T: character is a lower case letter, as IsLower() takes them
static xBool stringIsLower( uint32_t character )
{
   return transformUpper( character ) != character || character == 0xDF || character == 0x138 || character == 0x149;
}

// T: the first character of text is a letter: of ASCII, Latin-1, Latin Extended-A (Polish
// letters among them), Greek or Cyrillic, as Upper() and Lower() know them; F for ""
xBool IsAlpha( const char *text )
{
   int character = Asc( text );

   return IIF( transformLower( ( uint32_t )character ) != ( uint32_t )character || stringIsLower( ( uint32_t )character ), T, F );
}

// T: the first character of text is a digit, 0 to 9; F for ""
xBool IsDigit( const char *text )
{
   return transformIsDigit( ( uint32_t )Asc( text ) );
}

// T: the first character of text is a lower case letter (as IsAlpha() takes the letters; U+00DF,
// U+0138 and U+0149, which have no upper case, too); F for ""
xBool IsLower( const char *text )
{
   return IIF( stringIsLower( ( uint32_t )Asc( text ) ), T, F );
}

// T: the first character of text is an upper case letter (as IsAlpha() takes the letters); F
// for ""
xBool IsUpper( const char *text )
{
   uint32_t character = ( uint32_t )Asc( text );

   return IIF( transformLower( character ) != character, T, F );
}

// The first count characters of text: "" for count 0 or less, the whole text when count is not
// less than its length. The result is valid until the next call of Left()
const char *Left( const char *text, int count )
{
   static char *buffer;

   if( !text || count <= 0 )
      return "";

   return stringCopy( &buffer, text, stringOffset( text, strlen( text ), count ) );
}

// The number of characters of text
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

// Text in lower case: ASCII, Latin-1, Latin Extended-A (Polish letters among them), Greek and
// Cyrillic, the same with every locale. The result is valid until the next call of Lower()
const char *Lower( const char *text )
{
   static char *buffer;

   return stringCase( &buffer, text, F );
}

// Text without the spaces at its beginning. The result points into text and is valid as long as
// text is; "" for NULL
const char *LTrim( const char *text )
{
   if( !text )
      return "";

   while( *text == ' ' )
      ++text;

   return text;
}

// Text without the spaces at its end, as RTrim(); Trim() of xBase (the name Trim collides on
// Linux). The result is valid until the next call of OsTrim()
const char *OsTrim( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

// Text centered in length characters, filled on both sides with the first character of fill
// (NULL or "": a space), the odd one on the right, or cut to its first length characters when it
// is longer; "" for length 0 or less. The result is valid until the next call of PadC()
const char *PadC( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'C' );
}

// Text filled on the left with the first character of fill (NULL or "": a space) to length
// characters, or cut to its first length characters when it is longer; "" for length 0 or less.
// The result is valid until the next call of PadL()
const char *PadL( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'L' );
}

// Text filled on the right with the first character of fill (NULL or "": a space) to length
// characters, or cut to them when it is longer; "" for length 0 or less. The result is valid
// until the next call of PadR()
const char *PadR( const char *text, int length, const char *fill )
{
   static char *buffer;

   return stringPad( &buffer, text, length, fill, 'R' );
}

// The position (from 1, in characters) of the last search in text; 0 when it is not there or
// search is empty
int RAt( const char *search, const char *text )
{
   size_t   length;
   size_t   searchLength;
   size_t   offset = 0;
   uint32_t character;
   int      position = 1;
   int      found = 0;

   if( !search || !*search || !text )
      return 0;

   length = strlen( text );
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

// Text repeated count times; "" for count 0 or less. The result is valid until the next call of
// Replicate()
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

// The last count characters of text: "" for count 0, the whole text for count less than 0 or
// not less than its length. The result points into text and is valid as long as text is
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

// Text without the spaces at its end. The result is valid until the next call of RTrim()
const char *RTrim( const char *text )
{
   static char *buffer;

   text = IIF( text, text, "" );

   return stringCopy( &buffer, text, stringTrimmed( text ) );
}

// count spaces; "" for count 0 or less. The result is valid until the next call of Space()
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

// number as text of length characters with decimals places, right aligned; rounded to fewer
// places when they do not fit, stars when the whole part does not fit. With length and decimals
// NIL as TransformN() with no picture: 10 digits (20 for big numbers), the decimals of
// Set( _SET_DECIMALS ) when the number has a fraction or Set( _SET_FIXED ) is on; length without
// decimals rounds to a whole number; decimals without length: 10 (20) digits and the point and
// the decimals. length less than 1 works as NIL. The result is valid until the next call of
// Str()
const char *Str( double number, int length, int decimals )
{
   static char *buffer;
   int          width;
   int          places;
   char        *result;

   transformNumberSize( number, &width, &places );
   if( places > 0 )
      width -= places + 1;   /* the digits of the whole part */

   if( decimals != NIL )
      places = IIF( decimals < 0, 0, decimals );
   else if( length != NIL && length >= 1 )
      places = 0;

   if( length != NIL && length >= 1 )
      width = length;
   else if( places > 0 )
      width += places + 1;

   result = xgrab( ( size_t )width + 1 );
   transformStr( number, width, places, result );
   while( result[ 0 ] == '*' && places > 0 )
      transformStr( number, width, --places, result );   /* fewer decimals when they do not fit */

   return stringKeep( &buffer, result );
}

// Text with search replaced by replace (NULL: ""), from the occurrence start (NIL or less than
// 1: the first), count times (NIL: every one, 0 or less: none); the occurrences do not overlap;
// the text as it is when search is empty. The result is valid until the next call of StrTran(),
// which may take it as text
const char *StrTran( const char *text, const char *search, const char *replace, int start, int count )
{
   static char *buffer;
   size_t       length;
   size_t       searchLength;
   size_t       replaceLength;
   size_t       offset = 0;
   size_t       used = 0;
   size_t       size;
   char        *result;
   int          occurrence = 0;
   int          replaced = 0;

   text = IIF( text, text, "" );
   replace = IIF( replace, replace, "" );
   length = strlen( text );
   searchLength = IIF( search, strlen( search ), 0 );
   replaceLength = strlen( replace );
   start = IIF( start == NIL || start < 1, 1, start );

   size = length + 1;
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

// Text with count characters from start (from 1) deleted and insert put in their place: start 0
// or 1 is the beginning, less than 0 or past the end of the text the end; count 0 deletes
// nothing, less than 0 or past the end of the text deletes to the end. The result is valid until
// the next call of Stuff(), which may take it as text
const char *Stuff( const char *text, int start, int count, const char *insert )
{
   static char *buffer;
   size_t       length;
   size_t       insertLength;
   size_t       position;
   size_t       end;
   char        *result;

   text = IIF( text, text, "" );
   insert = IIF( insert, insert, "" );
   length = strlen( text );
   insertLength = strlen( insert );
   position = IIF( start < 0, length, stringOffset( text, length, start - 1 ) );
   end = IIF( count < 0, length, position + stringOffset( text + position, length - position, count ) );

   result = xgrab( length - ( end - position ) + insertLength + 1 );
   memcpy( result, text, position );
   memcpy( result + position, insert, insertLength );
   memcpy( result + position + insertLength, text + end, length - end + 1 );

   return stringKeep( &buffer, result );
}

// The count characters of text from start (from 1), count NIL: to the end. start less than 0
// counts from the end (-1 is the last character), before the beginning it is the first; start 0
// is 1; past the end of the text it gives "". count past the end takes the text to the end,
// count 0 or less gives "". The result is valid until the next call of SubStr(), which may take
// it as text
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
   first = stringOffset( text, length, start - 1 );
   if( first == length )
      return "";

   end = IIF( count == NIL, length, first + stringOffset( text + first, length - first, count ) );
   result = xgrab( end - first + 1 );
   memcpy( result, text + first, end - first );
   result[ end - first ] = '\0';

   return stringKeep( &buffer, result );
}

// Text in upper case: ASCII, Latin-1, Latin Extended-A (Polish letters among them), Greek and
// Cyrillic, the same with every locale. The result is valid until the next call of Upper()
const char *Upper( const char *text )
{
   static char *buffer;

   return stringCase( &buffer, text, T );
}

// The number at the beginning of text: spaces, a sign, digits, a point and digits; it ends at
// the first other character; 0 when there is no digit. The point is always ".", whatever the
// locale
double Val( const char *text )
{
   double value = 0;
   int    places = 0;
   xBool  negative;

   if( !text )
      return 0;

   while( *text == ' ' )
      ++text;

   negative = *text == '-';
   if( *text == '+' || *text == '-' )
      ++text;

   for( ; *text >= '0' && *text <= '9'; ++text )
      value = value * 10 + ( *text - '0' );

   if( *text == '.' )
   {
      for( ++text; *text >= '0' && *text <= '9'; ++text )
      {
         value = value * 10 + ( *text - '0' );
         ++places;
      }
   }

   value /= pow( 10, places );

   return IIF( negative, -value, value );
}

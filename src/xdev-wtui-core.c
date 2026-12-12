#include "xdev-wtui-internal.h"

int gtBlockKey( ITEM *code, int key, int filter )
{
   ItemBlock block = ItemGetBlock( code );

   ( void )filter;

   return IIF( block, block( key ), 0 );
}

void gtBlockResize( ITEM *code )
{
   ItemBlock block = ItemGetBlock( code );

   if( block )
      block( 0 );
}

void gtBlockRaise( void )
{
}

const char *gtDriverName( void )
{
   gtRegister( gtDriver );

   return gtDriver->id;
}

int wtuiEventMask = INKEY_KEYBOARD;
int wtuiEpoch     = 1900;

static void wtuiStop( void )
{
   gtExit();
}

void wtuiStart( void )
{
   static int started = 0;

   if( !started )
   {
      started = 1;
      if( gtInit( 0, 1, 2 ) != 0 )
         exit( 1 );

      atexit( wtuiStop );
   }
}

void wtuiInfoBlock( int type, ItemBlock block )
{
   ITEM value = ITEM_NIL_INIT;

   if( block )
      ItemPutBlock( &value, block );

   wtuiInfo( type, &value, NULL );
   ItemClear( &value );
}

int wtuiDaysInMonth( int year, int month )
{
   static const int days[ 12 ] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

   if( month == 2 && ( ( year % 4 == 0 && year % 100 != 0 ) || year % 400 == 0 ) )
      return 29;

   return days[ month - 1 ];
}

void wtuiDateFormat( int date, const char *format, char *text )
{
   size_t   bytes  = strlen( format );
   size_t   offset = 0;
   uint32_t character;
   int      size;
   int      count = 0;
   char     digits[ 12 ];
   xBool    usedDay = F, usedMonth = F, usedYear = F;

   for( int i = 0; i < 10 && offset < bytes; ++i )
      utf8Decode( format, bytes, &offset, &character );

   size = ( int )offset;
   if( date <= 0 )
   {
      for( ; count < size; ++count )
         text[ count ] = ( char )IIF( strchr( "DdMmYy", format[ count ] ), ' ', format[ count ] );

      text[ count ] = 0;
      return;
   }

   snprintf( digits, sizeof( digits ), "%08d", date );
   while( count < size )
   {
      int letter = toupper( ( unsigned char )*format++ );
      int length = 1;

      while( toupper( ( unsigned char )*format ) == letter && count < size )
      {
         ++format;
         if( count + length < size )
            ++length;
      }

      if( letter == 'D' || letter == 'M' )
      {
         xBool      *used = IIF( letter == 'D', &usedDay, &usedMonth );
         const char *part = IIF( letter == 'D', digits + 6, digits + 4 );

         if( !*used )
         {
            for( int i = IIF( length > 4, 1, length ); i > 1 && count < size; --i )
            {
               text[ count++ ] = part[ 0 ];
               --length;
            }

            if( count < size )
            {
               text[ count++ ] = part[ 1 ];
               --length;
            }
         }

         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;

         *used = T;
      }
      else if( letter == 'Y' )
      {
         static const int first[ 5 ] = { 3, 3, 2, 1, 0 };

         if( !usedYear )
         {
            for( int i = first[ IIF( length > 4, 1, length ) ]; i < 4 && count < size; ++i )
            {
               text[ count++ ] = digits[ i ];
               --length;
            }
         }

         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;

         usedYear = T;
      }
      else
      {
         while( length-- > 0 && count < size )
            text[ count++ ] = ( char )letter;
      }
   }

   text[ count ] = 0;
}

int wtuiDateUnformat( const char *text, const char *format, int epochYear )
{
   int day = 0, month = 0, year = 0;
   int dayPos = 0, monthPos = 0, yearPos = 0;
   int used      = 0;
   int separator = 1;

   for( const char *p = format; *p && used < 3; ++p )
   {
      int letter = toupper( ( unsigned char )*p );
      int found  = ( dayPos != 0 ) + ( monthPos != 0 ) + ( yearPos != 0 );

      if( letter == 'D' && dayPos == 0 )
         dayPos = found + 1;
      else if( letter == 'M' && monthPos == 0 )
         monthPos = found + 1;
      else if( letter == 'Y' && yearPos == 0 )
         yearPos = found + 1;
      else
         continue;

      ++used;
   }

   used = 0;
   for( const char *p = text; *p; ++p )
   {
      if( isdigit( ( unsigned char )*p ) )
      {
         if( dayPos == 1 )
            day = IIF( day < 100000, day * 10 + *p - '0', day );
         else if( monthPos == 1 )
            month = IIF( month < 100000, month * 10 + *p - '0', month );
         else if( yearPos == 1 )
            year = IIF( year < 100000, year * 10 + *p - '0', year );

         separator = 0;
      }
      else if( separator == 0 )
      {
         separator = 1;
         --dayPos;
         --monthPos;
         --yearPos;
         if( ++used >= 3 )
            break;
      }
   }

   if( year >= 0 && year < 100 )
      year += ( epochYear / 100 + IIF( year < epochYear % 100, 1, 0 ) ) * 100;

   if( year < 0 || year > 9999 || month < 1 || month > 12 || day < 1 || day > wtuiDaysInMonth( year, month ) )
      return 0;

   return year * 10000 + month * 100 + day;
}

int wtuiDaysToDate( long days )
{
   long     z         = days + 719468;
   long     era       = IIF( z >= 0, z, z - 146096 ) / 146097;
   unsigned dayOfEra  = ( unsigned )( z - era * 146097 );
   unsigned yearOfEra = ( dayOfEra - dayOfEra / 1460 + dayOfEra / 36524 - dayOfEra / 146096 ) / 365;
   unsigned dayOfYear = dayOfEra - ( 365 * yearOfEra + yearOfEra / 4 - yearOfEra / 100 );
   unsigned shifted   = ( 5 * dayOfYear + 2 ) / 153;
   unsigned day       = dayOfYear - ( 153 * shifted + 2 ) / 5 + 1;
   unsigned month     = IIF( shifted < 10, shifted + 3, shifted - 9 );
   long     year      = ( long )yearOfEra + era * 400 + ( month <= 2 );

   if( year < 1 || year > 9999 )
      return 0;

   return ( int )( year * 10000 + ( long )month * 100 + ( long )day );
}

long wtuiDays( int date )
{
   int      year  = date / 10000;
   unsigned month = ( unsigned )( date / 100 % 100 );
   unsigned day   = ( unsigned )( date % 100 );
   int      era;
   unsigned yearOfEra, dayOfYear, dayOfEra;

   year -= month <= 2;
   era       = IIF( year >= 0, year, year - 399 ) / 400;
   yearOfEra = ( unsigned )( year - era * 400 );
   dayOfYear = ( 153 * IIF( month > 2, month - 3, month + 9 ) + 2 ) / 5 + day - 1;
   dayOfEra  = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;

   return ( long )era * 146097 + ( long )dayOfEra - 719468;
}

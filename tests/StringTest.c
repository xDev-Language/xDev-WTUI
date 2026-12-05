/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: StringTest.c
 *
 */

// The checks of the text functions Len(), Stuff(), PadR(), PadC(), Right(), Replicate(),
// ATokens(), SubStr(), Eol(), LTrim(), At() and Str(): characters of UTF-8 (Polish letters, a
// character of four bytes, wrong bytes), the edges of the numbers, NULL, the nesting of a
// function in itself, line ends CR LF, LF CR, LF and CR, the examples of the documentation of
// Str(), Set( _SET_DECIMALS ) and Set( _SET_FIXED ), and the editing of a line as in an editor.
// The results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 240

static char results[ MAX_RESULTS ][ 96 ];
static int  resultCount = 0;
static int  failures = 0;

// Keep the result of one check
static void Check( const char *name, int passed )
{
   if( resultCount < MAX_RESULTS )
      snprintf( results[ resultCount++ ], sizeof( results[ 0 ] ), "%s %s", IIF( passed, "OK  ", "BŁĄD" ), name );

   if( !passed )
      ++failures;
}

// T: text is not NULL and equal to expected
static int Same( const char *text, const char *expected )
{
   return text && strcmp( text, expected ) == 0;
}

// T: ATokens( text, delimiter ) gives the count texts of expected; the array is released
static int Tokens( const char *text, const char *delimiter, const char *expected[], int count )
{
   ITEM *array = ATokens( text, delimiter );
   int   passed = ArrayLen( array ) == count;

   for( int i = 0; passed && i < count; ++i )
      passed = Same( ArrayGetCPtr( array, ( size_t )i + 1 ), expected[ i ] );

   ItemRelease( array );

   return passed;
}

#define TOKENS( text, delimiter, ... ) \
   Tokens( text, delimiter, ( const char *[] ){ __VA_ARGS__ }, ( int )( sizeof( ( const char *[] ){ __VA_ARGS__ } ) / sizeof( const char * ) ) )

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestLen( void )
{
   Check( "Len NULL i \"\": 0",                       Len( NULL ) == 0 && Len( "" ) == 0 );
   Check( "Len \"abc\": 3",                           Len( "abc" ) == 3 );
   Check( "Len \"Łódź\": 4 (7 bajtów)",               Len( "Łódź" ) == 4 && strlen( "Łódź" ) == 7 );
   Check( "Len \"zażółć gęślą jaźń\": 17",            Len( "zażółć gęślą jaźń" ) == 17 );
   Check( "Len \"─\": 1",                             Len( "─" ) == 1 );
   Check( "Len znaku 4-bajtowego: 1",                 Len( "\xF0\x9F\x98\x80" ) == 1 );
   Check( "Len błędnych bajtów: każdy to znak",       Len( "\xFF\xFE" "a" ) == 3 && Len( "\xC5" ) == 1 );
}

static void TestStuff( void )
{
   static const char *dog = "My dog has fleas.";

   Check( "Stuff wstawia",                            Same( Stuff( dog, 12, 0, "no " ), "My dog has no fleas." ) );
   Check( "Stuff zastępuje",                          Same( Stuff( dog, 12, 5, "bones" ), "My dog has bones." ) );
   Check( "Stuff usuwa",                              Same( Stuff( dog, 1, 3, "" ), "dog has fleas." ) );
   Check( "Stuff zastępuje i wstawia",                Same( Stuff( dog, 8, 3, "does not have" ), "My dog does not have fleas." ) );
   Check( "Stuff zastępuje i usuwa",                  Same( Stuff( dog, 8, 3, "is" ), "My dog is fleas." ) );
   Check( "Stuff zastępuje cały tekst",               Same( Stuff( "abc", 1, 3, "xyz" ), "xyz" ) );
   Check( "Stuff liczy znaki: \"Łódź\"",              Same( Stuff( "Łódź", 2, 1, "o" ), "Łodź" ) );
   Check( "Stuff liczy znaki: \"zażółć\"",            Same( Stuff( "zażółć", 3, 4, "XX" ), "zaXX" ) );
   Check( "Stuff start 0: na początku",               Same( Stuff( "abc", 0, 0, "X" ), "Xabc" ) );
   Check( "Stuff start ujemny: na końcu",             Same( Stuff( "abc", -1, 0, "X" ), "abcX" ) );
   Check( "Stuff start za końcem: na końcu",          Same( Stuff( "abc", 10, 2, "X" ), "abcX" ) && Same( Stuff( "abc", 4, 0, "X" ), "abcX" ) );
   Check( "Stuff count ujemny: do końca",             Same( Stuff( "abcdef", 3, -1, "X" ), "abX" ) );
   Check( "Stuff count za długi: do końca",           Same( Stuff( "abcdef", 3, 99, "" ), "ab" ) );
   Check( "Stuff NULL jak \"\"",                      Same( Stuff( NULL, 1, 0, "X" ), "X" ) && Same( Stuff( "abc", 2, 1, NULL ), "ac" ) );
   Check( "Stuff pusty wynik",                        Same( Stuff( "abc", 1, 3, "" ), "" ) );
   Check( "Stuff w Stuff",                            Same( Stuff( Stuff( "abc", 2, 0, "X" ), 1, 1, "Y" ), "YXbc" ) );
}

static void TestPadR( void )
{
   Check( "PadR dopełnia spacją",                     Same( PadR( "abc", 5, NULL ), "abc  " ) );
   Check( "PadR obcina",                              Same( PadR( "abcdef", 3, NULL ), "abc" ) );
   Check( "PadR ta sama długość",                     Same( PadR( "abc", 3, NULL ), "abc" ) );
   Check( "PadR długość 0 i ujemna: \"\"",            Same( PadR( "abc", 0, NULL ), "" ) && Same( PadR( "abc", -2, NULL ), "" ) );
   Check( "PadR NULL: same spacje",                   Same( PadR( NULL, 3, NULL ), "   " ) );
   Check( "PadR fill \"*\"",                          Same( PadR( "ab", 5, "*" ), "ab***" ) );
   Check( "PadR fill \"─x\": pierwszy znak",          Same( PadR( "ab", 4, "─x" ), "ab──" ) );
   Check( "PadR fill \"ż\"",                          Same( PadR( "ab", 4, "ż" ), "abżż" ) );
   Check( "PadR fill \"\": spacja",                   Same( PadR( "ab", 4, "" ), "ab  " ) );
   Check( "PadR liczy znaki: \"Łódź\"",               Same( PadR( "Łódź", 6, NULL ), "Łódź  " ) && Len( PadR( "Łódź", 6, NULL ) ) == 6 );
   Check( "PadR obcina po znakach: \"zażółć\"",       Same( PadR( "zażółć", 4, NULL ), "zażó" ) );
   Check( "PadR błędny bajt to znak",                 Same( PadR( "\xFF" "a", 1, NULL ), "\xFF" ) );
   Check( "PadR w PadR",                              Same( PadR( PadR( "abcdef", 4, NULL ), 6, "." ), "abcd.." ) );
}

static void TestPadC( void )
{
   Check( "PadC parzysta reszta",                     Same( PadC( "ab", 6, NULL ), "  ab  " ) );
   Check( "PadC nieparzysta reszta: więcej na prawo", Same( PadC( "ab", 5, NULL ), " ab  " ) && Same( PadC( "a", 4, NULL ), " a  " ) );
   Check( "PadC obcina: zostaje początek",            Same( PadC( "abcdef", 3, NULL ), "abc" ) );
   Check( "PadC ta sama długość",                     Same( PadC( "abc", 3, NULL ), "abc" ) );
   Check( "PadC długość 0 i ujemna: \"\"",            Same( PadC( "abc", 0, NULL ), "" ) && Same( PadC( "abc", -2, NULL ), "" ) );
   Check( "PadC NULL: same spacje",                   Same( PadC( NULL, 3, NULL ), "   " ) );
   Check( "PadC fill \"─x\": pierwszy znak",          Same( PadC( "ab", 5, "─x" ), "─ab──" ) );
   Check( "PadC fill \"\": spacja",                   Same( PadC( "ab", 4, "" ), " ab " ) );
   Check( "PadC liczy znaki: \"Łódź\"",               Same( PadC( "Łódź", 8, "*" ), "**Łódź**" ) && Len( PadC( "Łódź", 7, NULL ) ) == 7 );
   Check( "PadC obcina po znakach: \"zażółć\"",       Same( PadC( "zażółć", 4, NULL ), "zażó" ) );
   Check( "PadC jak w przykładzie kolorów",           Same( PadC( "W+/B", 8, NULL ), "  W+/B  " ) && Same( PadC( "1f", 8, NULL ), "   1f   " ) );
   Check( "PadC w PadC",                              Same( PadC( PadC( "ab", 4, "." ), 6, "*" ), "*.ab.*" ) );
   Check( "PadC nie psuje wyniku PadR",               Same( PadR( "ab", 4, "-" ), "ab--" ) );
}

static void TestRight( void )
{
   static const char *text = "abcdef";

   Check( "Right 2",                                  Same( Right( text, 2 ), "ef" ) );
   Check( "Right wskazuje w tekst",                   Right( text, 2 ) == text + 4 );
   Check( "Right 0: \"\"",                            Same( Right( text, 0 ), "" ) );
   Check( "Right ujemny: cały tekst",                 Right( text, -1 ) == text );
   Check( "Right za długi i równy: cały tekst",       Right( text, 9 ) == text && Right( text, 6 ) == text );
   Check( "Right NULL: \"\"",                         Same( Right( NULL, 2 ), "" ) );
   Check( "Right liczy znaki: \"Łódź\"",              Same( Right( "Łódź", 2 ), "dź" ) && Same( Right( "zażółć", 3 ), "ółć" ) );
}

static void TestReplicate( void )
{
   Check( "Replicate \"*\" 5",                        Same( Replicate( "*", 5 ), "*****" ) );
   Check( "Replicate \"Hi \" 2",                      Same( Replicate( "Hi ", 2 ), "Hi Hi " ) );
   Check( "Replicate \"─\" 3",                        Same( Replicate( "─", 3 ), "───" ) && Len( Replicate( "─", 3 ) ) == 3 );
   Check( "Replicate 0 i ujemny: \"\"",               Same( Replicate( "ab", 0 ), "" ) && Same( Replicate( "ab", -1 ), "" ) );
   Check( "Replicate NULL i \"\": \"\"",              Same( Replicate( NULL, 3 ), "" ) && Same( Replicate( "", 3 ), "" ) );
   Check( "Replicate w Replicate",                    Same( Replicate( Replicate( "ab", 2 ), 2 ), "abababab" ) );
}

static void TestAt( void )
{
   Check( "At \"a\" w \"abcde\": 1",                  At( "a", "abcde", NIL ) == 1 );
   Check( "At \"bcd\" w \"abcde\": 2",                At( "bcd", "abcde", NIL ) == 2 );
   Check( "At \"a\" w \"bcde\": 0",                   At( "a", "bcde", NIL ) == 0 );
   Check( "At od startu",                             At( "a", "banana", 3 ) == 4 && At( "a", "banana", 4 ) == 4 && At( "a", "banana", 5 ) == 6 );
   Check( "At start za końcem: 0",                    At( "a", "banana", 7 ) == 0 && At( "a", "banana", 99 ) == 0 );
   Check( "At start 0 i ujemny: od początku",         At( "a", "banana", 0 ) == 2 && At( "a", "banana", -5 ) == 2 );
   Check( "At ostatni znak",                          At( "c", "abc", 3 ) == 3 && At( "c", "abc", NIL ) == 3 );
   Check( "At szukany dłuższy niż tekst: 0",          At( "abcd", "abc", NIL ) == 0 );
   Check( "At puste, NULL: 0",                        At( "", "abc", NIL ) == 0 && At( NULL, "abc", NIL ) == 0 && At( "a", NULL, NIL ) == 0 );
   Check( "At liczy znaki: \"Łódź\"",                 At( "ź", "Łódź", NIL ) == 4 && At( "dź", "Łódź", NIL ) == 3 && At( "ó", "Łódź", 3 ) == 0 );
   Check( "At start w znakach: \"zażółć\"",           At( "ć", "zażółć", 4 ) == 6 && At( "ż", "zażółć", 4 ) == 0 );
   Check( "At nie trafia w środek znaku",             At( "\x9B", "ś", NIL ) == 0 && At( "\x9B", "a\x9B", NIL ) == 2 );
   Check( "At jak w przykładzie kolorów",             At( "/", "W+/B*", NIL ) == 3 && At( "*", SubStr( "W+/B*", 3, NIL ), NIL ) > 0 &&
                                                      At( "*", SubStr( "W+/B", 3, NIL ), NIL ) == 0 );
}

static void TestStr( void )
{
   Check( "Str 123.45: 13 znaków, 2 miejsca",         Same( Str( 123.45, NIL, NIL ), "       123.45" ) );
   Check( "Str 5: 10 znaków",                         Same( Str( 5, NIL, NIL ), "         5" ) );
   Check( "Str 123.45, 4: \" 123\"",                  Same( Str( 123.45, 4, NIL ), " 123" ) );
   Check( "Str 123.45, 2: \"**\"",                    Same( Str( 123.45, 2, NIL ), "**" ) );
   Check( "Str 1234.5, 7, 2: \"1234.50\"",            Same( Str( 1234.5, 7, 2 ), "1234.50" ) );
   Check( "Str 1234.5, 12, 4",                        Same( Str( 1234.5, 12, 4 ), "   1234.5000" ) );
   Check( "Str 123.45, 10, 1: zaokrąglenie",          Same( Str( 123.45, 10, 1 ), "     123.5" ) );
   Check( "Str długość bez miejsc: całkowita",        Same( Str( 2.5, 3, NIL ), "  3" ) && Same( Str( -2.5, 3, NIL ), " -3" ) );
   Check( "Str mniej miejsc, gdy się nie mieszczą",   Same( Str( 1.5, 3, 2 ), "1.5" ) && Same( Str( 12.5, 3, 2 ), " 13" ) );
   Check( "Str gwiazdki: część całkowita za długa",   Same( Str( 12345, 3, NIL ), "***" ) && Same( Str( 1234.5, 3, 2 ), "***" ) );
   Check( "Str ujemna",                               Same( Str( -5, 4, NIL ), "  -5" ) && Same( Str( -1.25, 6, 2 ), " -1.25" ) );
   Check( "Str -0 jako 0",                            Same( Str( -0.4, 3, NIL ), "  0" ) && Same( Str( -0.001, 5, 2 ), " 0.00" ) );
   Check( "Str duża liczba: 20 znaków",               Same( Str( 12345678901.0, NIL, NIL ), "         12345678901" ) );
   Check( "Str miejsca bez długości",                 Same( Str( 5, NIL, 1 ), "         5.0" ) && Same( Str( 5, NIL, 0 ), "         5" ) );
   Check( "Str długość mniejsza niż 1 jak NIL",       Same( Str( 5, 0, NIL ), "         5" ) && Same( Str( 5, -3, NIL ), "         5" ) );

   Set( _SET_DECIMALS, 3 );
   Check( "Str _SET_DECIMALS 3",                      Same( Str( 1.5, NIL, NIL ), "         1.500" ) && Same( Str( 5, NIL, NIL ), "         5" ) );
   Set( _SET_DECIMALS, 2 );
   Set( _SET_FIXED, T );
   Check( "Str _SET_FIXED: miejsca też przy całkowitej", Same( Str( 5, NIL, NIL ), "         5.00" ) );
   Set( _SET_FIXED, F );

   Check( "Str jak w przykładzie kolorów",            Same( LTrim( Str( 9, NIL, NIL ) ), "9" ) && Same( LTrim( Str( 15, NIL, NIL ) ), "15" ) );
   Check( "Str w Str (bufor)",                        Same( LTrim( Str( Len( Str( 1, NIL, NIL ) ), NIL, NIL ) ), "10" ) );
}

static void TestATokens( void )
{
   Check( "ATokens linie LF",                         TOKENS( "a\nb\nc", NULL, "a", "b", "c" ) );
   Check( "ATokens linie CR LF",                      TOKENS( "a\r\nb", NULL, "a", "b" ) );
   Check( "ATokens linie CR",                         TOKENS( "a\rb", NULL, "a", "b" ) );
   Check( "ATokens linie LF CR",                      TOKENS( "a\n\rb", NULL, "a", "b" ) );
   Check( "ATokens pusta linia CR LF",                TOKENS( "a\r\n\r\nb", NULL, "a", "", "b" ) );
   Check( "ATokens pusta linia LF",                   TOKENS( "a\n\nb", NULL, "a", "", "b" ) );
   Check( "ATokens LF na końcu: pusty ostatni",       TOKENS( "a\n", NULL, "a", "" ) );
   Check( "ATokens bez końca linii: jeden",           TOKENS( "abc", NULL, "abc" ) );
   Check( "ATokens \"\" i NULL: { \"\" }",            TOKENS( "", NULL, "" ) && TOKENS( NULL, NULL, "" ) );
   Check( "ATokens polskie linie",                    TOKENS( "Łódź\nKraków", NULL, "Łódź", "Kraków" ) );
   Check( "ATokens \",\": puste kawałki zostają",     TOKENS( "a,b,,c", ",", "a", "b", "", "c" ) );
   Check( "ATokens \",\" na brzegach",                TOKENS( ",a,", ",", "", "a", "" ) );
   Check( "ATokens \"::\"",                           TOKENS( "a::b", "::", "a", "b" ) );
   Check( "ATokens \"—\" (UTF-8)",                    TOKENS( "Łódź—Kraków", "—", "Łódź", "Kraków" ) );
   Check( "ATokens \"\": cały tekst",                 TOKENS( "a b", "", "a b" ) );
   Check( "ATokens \",\" nie dzieli linii",           TOKENS( "a\nb", ",", "a\nb" ) );
}

static void TestSubStr( void )
{
   static const char *name = "Biff Styvesent";

   Check( "SubStr 1, 4: \"Biff\"",                    Same( SubStr( name, 1, 4 ), "Biff" ) );
   Check( "SubStr 6: \"Styvesent\"",                  Same( SubStr( name, 6, NIL ), "Styvesent" ) );
   Check( "SubStr Len + 2: \"\"",                     Same( SubStr( name, Len( name ) + 2, NIL ), "" ) );
   Check( "SubStr -9: \"Styvesent\"",                 Same( SubStr( name, -9, NIL ), "Styvesent" ) );
   Check( "SubStr -9, 3: \"Sty\"",                    Same( SubStr( name, -9, 3 ), "Sty" ) );
   Check( "SubStr -1: ostatni znak",                  Same( SubStr( "abc", -1, NIL ), "c" ) );
   Check( "SubStr przed początkiem: od pierwszego",   Same( SubStr( "abc", -10, NIL ), "abc" ) && Same( SubStr( "abc", -10, 2 ), "ab" ) );
   Check( "SubStr start 0 jak 1",                     Same( SubStr( "abc", 0, 2 ), "ab" ) );
   Check( "SubStr ostatni znak i za końcem",          Same( SubStr( "abc", 3, NIL ), "c" ) && Same( SubStr( "abc", 4, NIL ), "" ) );
   Check( "SubStr count za długi: do końca",          Same( SubStr( "abcdef", 3, 99 ), "cdef" ) );
   Check( "SubStr count 0 i ujemny: \"\"",            Same( SubStr( "abc", 1, 0 ), "" ) && Same( SubStr( "abc", 1, -1 ), "" ) );
   Check( "SubStr NULL i \"\": \"\"",                 Same( SubStr( NULL, 1, NIL ), "" ) && Same( SubStr( "", 1, NIL ), "" ) && Same( SubStr( "", -1, NIL ), "" ) );
   Check( "SubStr liczy znaki: \"zażółć gęślą jaźń\"", Same( SubStr( "zażółć gęślą jaźń", 3, 4 ), "żółć" ) );
   Check( "SubStr liczy znaki: \"Łódź\"",             Same( SubStr( "Łódź", 2, 2 ), "ód" ) && Same( SubStr( "Łódź", -2, NIL ), "dź" ) );
   Check( "SubStr znaku 4-bajtowego",                 Same( SubStr( "a\xF0\x9F\x98\x80" "b", 2, 1 ), "\xF0\x9F\x98\x80" ) );
   Check( "SubStr błędny bajt to znak",               Same( SubStr( "\xFF" "a\xFE", 2, NIL ), "a\xFE" ) && Same( SubStr( "\xFF\xFE", 2, 1 ), "\xFE" ) );
   Check( "SubStr w SubStr",                          Same( SubStr( SubStr( "abcdef", 2, NIL ), 2, 3 ), "cde" ) );
   Check( "SubStr: przewijanie linii w bok",          Same( SubStr( "zażółć gęślą jaźń", 4 + 1, NIL ), "łć gęślą jaźń" ) );
}

static void TestEol( void )
{
#if defined( _WIN32 )
   static const char *systemEol = "\r\n";
#else
   static const char *systemEol = "\n";
#endif

   Check( "Eol CR LF",                                Same( Eol( "a\r\nb" ), "\r\n" ) );
   Check( "Eol LF",                                   Same( Eol( "a\nb" ), "\n" ) );
   Check( "Eol CR",                                   Same( Eol( "a\rb" ), "\r" ) && Same( Eol( "a\r" ), "\r" ) );
   Check( "Eol LF CR: LF",                            Same( Eol( "a\n\rb" ), "\n" ) );
   Check( "Eol mieszane: CR LF wygrywa",              Same( Eol( "a\nb\r\nc" ), "\r\n" ) );
   Check( "Eol mieszane: LF przed CR",                Same( Eol( "a\rb\nc" ), "\n" ) );
   Check( "Eol bez końca linii: systemu",             Same( Eol( "abc" ), systemEol ) && Same( Eol( "" ), systemEol ) );
   Check( "Eol NULL: systemu",                        Same( Eol( NULL ), systemEol ) );
}

static void TestLTrim( void )
{
   static const char *text = "   abc";

   Check( "LTrim usuwa spacje z początku",            Same( LTrim( text ), "abc" ) );
   Check( "LTrim wskazuje w tekst",                   LTrim( text ) == text + 3 );
   Check( "LTrim bez spacji: ten sam tekst",          LTrim( "abc" ) != NULL && Same( LTrim( "abc" ), "abc" ) );
   Check( "LTrim spacje w środku i na końcu zostają", Same( LTrim( "  a b  " ), "a b  " ) );
   Check( "LTrim same spacje i \"\": \"\"",           Same( LTrim( "    " ), "" ) && Same( LTrim( "" ), "" ) );
   Check( "LTrim NULL: \"\"",                         Same( LTrim( NULL ), "" ) );
   Check( "LTrim tabulator zostaje",                  Same( LTrim( " \tabc" ), "\tabc" ) );
   Check( "LTrim polskie litery",                     Same( LTrim( "  Łódź" ), "Łódź" ) );
   Check( "LTrim liczby z Transform",                 Same( LTrim( TransformN( 1234567, "9 999 999 999" ) ), "1 234 567" ) );
}

// The editing of a line with the cursor after the second character, as in an editor
static void TestEditing( void )
{
   static const char *line = "zażółć";
   int                col = 2;

   Check( "edycja: wpisanie znaku",                   Same( Stuff( line, col + 1, 0, "X" ), "zaXżółć" ) );
   Check( "edycja: nadpisanie znaku",                 Same( Stuff( line, col + 1, 1, "X" ), "zaXółć" ) );
   Check( "edycja: Del",                              Same( Stuff( line, col + 1, 1, "" ), "zaółć" ) );
   Check( "edycja: Backspace",                        Same( Stuff( line, col, 1, "" ), "zżółć" ) );
   Check( "edycja: Enter, reszta linii",              Same( Right( line, Len( line ) - col ), "żółć" ) );
   Check( "edycja: Enter, początek linii",            Same( Stuff( line, col + 1, Len( line ) - col, "" ), "za" ) );
   Check( "edycja: linia na szerokość ekranu",        Len( PadR( line, 80, NULL ) ) == 80 );
}

int main( void )
{
   char text[ 64 ];

   TestLen();
   TestStuff();
   TestPadR();
   TestPadC();
   TestRight();
   TestReplicate();
   TestATokens();
   TestSubStr();
   TestEol();
   TestLTrim();
   TestAt();
   TestStr();
   TestEditing();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < resultCount; ++i )
   {
      if( i > 0 && i % PAGE_LINES == 0 )
      {
         SetPos( MaxRow() - 1, 0 );
         DispOut( "Naciśnij klawisz: następna strona", "N/W" );
         Inkey( 0, NIL );
         Scroll( NIL, NIL, NIL, NIL, 0, 0 );
         SetPos( 0, 0 );
      }

      QOut( results[ i ] );
   }

   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow() - 1, 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}

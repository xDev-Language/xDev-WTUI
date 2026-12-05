/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: FileTest.c
 *
 */

// The checks of the file functions MemoRead(), MemoWrit() and File(): writing and reading as they
// are (line ends, no Ctrl+Z), a Ctrl+Z at the end of a file, a missing file, a large file, a name
// with Polish letters (checked also with the functions of the system), the wildcards * and ?,
// directories that do not count, Set( _SET_DEFAULT ) and Set( _SET_PATH ). Then FOpen(), FRead(),
// FSeek(), FClose() and FError(): reading in pieces to the end, the three origins of FSeek() and
// its limits, a missing file, a directory, a wrong number of a file, a Polish name and the sharing
// on Windows. The files are made in the directory filetest.tmp of the current directory, which is
// removed at the end. The results are kept and shown at the end.

#if !defined( _WIN32 )
   #define _POSIX_C_SOURCE 200809L
#endif

#include "xdev-wtui.h"
#include "xdev-wtui-fileio.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#if defined( _WIN32 )
   #include <direct.h>
   #include <wchar.h>

   /* A name for the functions of the system: UTF-16 on Windows */
   #define NAME( text ) L##text
   typedef wchar_t NameChar;

   static int MakeDir( const NameChar *name )                     { return _wmkdir( name ); }
   static int RemoveDir( const NameChar *name )                   { return _wrmdir( name ); }
   static int RemoveFile( const NameChar *name )                  { return _wremove( name ); }
   static FILE *OpenRaw( const NameChar *name, const NameChar *mode ) { return _wfopen( name, mode ); }
#else
   #include <sys/stat.h>
   #include <unistd.h>

   /* A name for the functions of the system: UTF-8 on other systems */
   #define NAME( text ) text
   typedef char NameChar;

   static int MakeDir( const NameChar *name )                     { return mkdir( name, 0755 ); }
   static int RemoveDir( const NameChar *name )                   { return rmdir( name ); }
   static int RemoveFile( const NameChar *name )                  { return remove( name ); }
   static FILE *OpenRaw( const NameChar *name, const NameChar *mode ) { return fopen( name, mode ); }
#endif

#define PAGE_LINES  20
#define MAX_RESULTS 160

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

/* ---------------------------------------------------------------------------------------------
   The files of the checks, with the functions of the system
   --------------------------------------------------------------------------------------------- */

// Write length bytes of text to a file with the functions of the system
static void WriteRaw( const NameChar *name, const char *text, size_t length )
{
   FILE *file = OpenRaw( name, NAME( "wb" ) );

   if( file )
   {
      fwrite( text, 1, length, file );
      fclose( file );
   }
}

// The size of a file in bytes, -1 when it cannot be opened, with the functions of the system
static long SizeRaw( const NameChar *name )
{
   FILE *file = OpenRaw( name, NAME( "rb" ) );
   long  size;

   if( !file )
      return -1;

   fseek( file, 0, SEEK_END );
   size = ftell( file );
   fclose( file );

   return size;
}

// Remove the files and directories of the checks; the ones that are not there are skipped
static void CleanUp( void )
{
   static const NameChar *files[] = { NAME( "filetest.tmp/a.txt" ), NAME( "filetest.tmp/Łódź.txt" ), NAME( "filetest.tmp/crlf.txt" ),
                                      NAME( "filetest.tmp/eof.txt" ), NAME( "filetest.tmp/eof2.txt" ), NAME( "filetest.tmp/empty.txt" ),
                                      NAME( "filetest.tmp/big.txt" ), NAME( "filetest.tmp/over.txt" ), NAME( "filetest.tmp/p2/w-p2.txt" ),
                                      NAME( "filetest.tmp/strona.html" ), NAME( "filetest.tmp/low.txt" ), NAME( "filetest.tmp/chunks.bin" ) };
   static const NameChar *dirs[] = { NAME( "filetest.tmp/sub" ), NAME( "filetest.tmp/katalog.txt" ), NAME( "filetest.tmp/p1" ),
                                     NAME( "filetest.tmp/p2" ), NAME( "filetest.tmp" ) };

   for( size_t i = 0; i < sizeof( files ) / sizeof( files[ 0 ] ); ++i )
      RemoveFile( files[ i ] );

   for( size_t i = 0; i < sizeof( dirs ) / sizeof( dirs[ 0 ] ); ++i )
      RemoveDir( dirs[ i ] );
}

// Make the directories of the checks: filetest.tmp with sub, katalog.txt (a directory), p1 and p2
static void SetUp( void )
{
   CleanUp();
   MakeDir( NAME( "filetest.tmp" ) );
   MakeDir( NAME( "filetest.tmp/sub" ) );
   MakeDir( NAME( "filetest.tmp/katalog.txt" ) );
   MakeDir( NAME( "filetest.tmp/p1" ) );
   MakeDir( NAME( "filetest.tmp/p2" ) );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestMemo( void )
{
   const char *big;

   Check( "MemoWrit: T",                              MemoWrit( "filetest.tmp/a.txt", "Ala\nma kota" ) );
   Check( "MemoRead: ten sam tekst",                  Same( MemoRead( "filetest.tmp/a.txt" ), "Ala\nma kota" ) );
   Check( "MemoWrit bez Ctrl+Z",                      SizeRaw( NAME( "filetest.tmp/a.txt" ) ) == 11 );

   Check( "polska nazwa: zapis",                      MemoWrit( "filetest.tmp/Łódź.txt", "zażółć gęślą jaźń" ) );
   Check( "polska nazwa: odczyt",                     Same( MemoRead( "filetest.tmp/Łódź.txt" ), "zażółć gęślą jaźń" ) );
   Check( "polska nazwa widoczna dla systemu",        SizeRaw( NAME( "filetest.tmp/Łódź.txt" ) ) == ( long )strlen( "zażółć gęślą jaźń" ) );

   Check( "CR LF bez zmian: zapis",                   MemoWrit( "filetest.tmp/crlf.txt", "a\r\nb\r\n" ) && SizeRaw( NAME( "filetest.tmp/crlf.txt" ) ) == 6 );
   Check( "CR LF bez zmian: odczyt",                  Same( MemoRead( "filetest.tmp/crlf.txt" ), "a\r\nb\r\n" ) );

   WriteRaw( NAME( "filetest.tmp/eof.txt" ), "abc\x1A", 4 );
   Check( "Ctrl+Z na końcu zdjęty",                   Same( MemoRead( "filetest.tmp/eof.txt" ), "abc" ) );
   WriteRaw( NAME( "filetest.tmp/eof2.txt" ), "a\x1A" "b\x1A", 4 );
   Check( "Ctrl+Z w środku zostaje",                  Same( MemoRead( "filetest.tmp/eof2.txt" ), "a\x1A" "b" ) );

   Check( "brak pliku: \"\"",                         Same( MemoRead( "filetest.tmp/brak.txt" ), "" ) );
   Check( "MemoRead NULL i \"\": \"\"",               Same( MemoRead( NULL ), "" ) && Same( MemoRead( "" ), "" ) );
   Check( "MemoRead katalogu: \"\"",                  Same( MemoRead( "filetest.tmp/sub" ), "" ) );

   MemoWrit( "filetest.tmp/over.txt", "długi tekst do nadpisania" );
   Check( "MemoWrit nadpisuje",                       MemoWrit( "filetest.tmp/over.txt", "krótki" ) && Same( MemoRead( "filetest.tmp/over.txt" ), "krótki" ) );

   Check( "MemoWrit NULL: pusty plik",                MemoWrit( "filetest.tmp/empty.txt", NULL ) && SizeRaw( NAME( "filetest.tmp/empty.txt" ) ) == 0 );
   Check( "MemoRead pustego pliku: \"\"",             Same( MemoRead( "filetest.tmp/empty.txt" ), "" ) );

   Check( "MemoWrit do katalogu: F",                  !MemoWrit( "filetest.tmp/sub", "x" ) );
   Check( "MemoWrit do braku katalogu: F",            !MemoWrit( "filetest.tmp/brak/x.txt", "x" ) );
   Check( "MemoWrit NULL i \"\" jako nazwa: F",       !MemoWrit( NULL, "x" ) && !MemoWrit( "", "x" ) );

   big = Replicate( "0123456789", 20000 );
   Check( "duży plik (200000 bajtów): zapis",         MemoWrit( "filetest.tmp/big.txt", big ) && SizeRaw( NAME( "filetest.tmp/big.txt" ) ) == 200000 );
   Check( "duży plik: odczyt",                        Same( MemoRead( "filetest.tmp/big.txt" ), big ) );
}

static void TestFile( void )
{
   Check( "File: jest",                               File( "filetest.tmp/a.txt" ) );
   Check( "File: nie ma",                             !File( "filetest.tmp/brak.txt" ) );
   Check( "File NULL i \"\": F",                      !File( NULL ) && !File( "" ) );
   Check( "File: polska nazwa",                       File( "filetest.tmp/Łódź.txt" ) );
   Check( "File: katalog to nie plik",                !File( "filetest.tmp/sub" ) && !File( "filetest.tmp/katalog.txt" ) );
   Check( "File: wzorzec pasuje tylko do katalogu",   !File( "filetest.tmp/katalog.*" ) );
   Check( "File: *.txt",                              File( "filetest.tmp/*.txt" ) );
   Check( "File: *.xyz",                              !File( "filetest.tmp/*.xyz" ) );
   Check( "File: ?.txt (a.txt)",                      File( "filetest.tmp/?.txt" ) );
   Check( "File: ??.txt (? to zawsze jeden znak)",    !File( "filetest.tmp/??.txt" ) );
   MemoWrit( "filetest.tmp/strona.html", "x" );
   Check( "File: *.htm nie łapie .html",              !File( "filetest.tmp/*.htm" ) && File( "filetest.tmp/*.html" ) );
   Check( "File: ? na polskiej literze",              File( "filetest.tmp/?ódź.txt" ) && File( "filetest.tmp/Ł?dź.txt" ) );
   Check( "File: *ódź*",                              File( "filetest.tmp/*ódź*" ) );
   Check( "File: * w środku",                         File( "filetest.tmp/c*f.txt" ) && !File( "filetest.tmp/c*g.txt" ) );
#if defined( _WIN32 )
   Check( "File: wielkość liter bez znaczenia",       File( "filetest.tmp/A.TXT" ) );
#else
   Check( "File: wielkość liter ma znaczenie",        !File( "filetest.tmp/A.TXT" ) );
#endif
}

static void TestDefaultPath( void )
{
   Check( "SetC _SET_DEFAULT: na starcie \"\"",       Same( SetC( _SET_DEFAULT, "filetest.tmp" ), "" ) );
   Check( "SetC _SET_DEFAULT: nowa wartość",          Same( SetC( _SET_DEFAULT, NULL ), "filetest.tmp" ) );
   Check( "_SET_DEFAULT: plik",                       File( "a.txt" ) && File( "Łódź.txt" ) );
   Check( "_SET_DEFAULT: wzorzec",                    File( "?ódź.*" ) );
   Check( "_SET_DEFAULT: nazwa z katalogiem obok",    File( "filetest.tmp/a.txt" ) );
   SetC( _SET_DEFAULT, "filetest.tmp/" );
   Check( "_SET_DEFAULT z / na końcu",                File( "a.txt" ) );
   Check( "SetC _SET_DEFAULT: stara wartość",         Same( SetC( _SET_DEFAULT, "" ), "filetest.tmp/" ) );
   Check( "_SET_DEFAULT pusty: bieżący katalog",      !File( "a.txt" ) );

   WriteRaw( NAME( "filetest.tmp/p2/w-p2.txt" ), "x", 1 );
   Check( "SetC _SET_PATH: na starcie \"\"",          Same( SetC( _SET_PATH, "filetest.tmp/p1; filetest.tmp/p2" ), "" ) );
   Check( "_SET_PATH z ;",                            File( "w-p2.txt" ) );
   Check( "_SET_PATH: wzorzec",                       File( "w-*.txt" ) );
   SetC( _SET_PATH, "filetest.tmp/p1,filetest.tmp/p2" );
   Check( "_SET_PATH z ,",                            File( "w-p2.txt" ) );
   SetC( _SET_PATH, "filetest.tmp/p1" );
   Check( "_SET_PATH bez tego katalogu: F",           !File( "w-p2.txt" ) );
   SetC( _SET_PATH, " ; ,filetest.tmp/p2;" );
   Check( "_SET_PATH z pustymi miejscami",            File( "w-p2.txt" ) );
   Check( "SetC _SET_PATH: stara wartość",            Same( SetC( _SET_PATH, "" ), " ; ,filetest.tmp/p2;" ) );
   Check( "_SET_PATH pusty: F",                       !File( "w-p2.txt" ) );
}

// T: the file handle is read from its position to the end in pieces of piece bytes, and the bytes
// are the first length bytes of expected; at the end FRead() gives 0 and FError() 0
static int ReadAll( int handle, int piece, const char *expected, int length )
{
   char buffer[ 4096 ];
   int  total = 0;
   int  count;

   while( ( count = FRead( handle, buffer, piece ) ) > 0 )
   {
      if( total + count > length || memcmp( buffer, expected + total, ( size_t )count ) != 0 )
         return 0;

      total += count;
   }

   return total == length && FError() == 0;
}

static void TestLowLevel( void )
{
   static char data[ 100000 ];
   char        buffer[ 64 ];
   int         handle;
   int         other;

   for( int i = 0; i < ( int )sizeof( data ); ++i )
      data[ i ] = ( char )( i * 7 % 256 );   /* all the bytes, with 0, CR, LF and Ctrl+Z */

   WriteRaw( NAME( "filetest.tmp/chunks.bin" ), data, sizeof( data ) );
   WriteRaw( NAME( "filetest.tmp/low.txt" ), "0123456789", 10 );

   handle = FOpen( "filetest.tmp/chunks.bin", NIL );
   Check( "FOpen NIL: otwarty, FError 0",             handle >= 0 && FError() == 0 );
   Check( "FRead kawałkami do końca (bajty bez zmian)", ReadAll( handle, 4093, data, sizeof( data ) ) );
   Check( "FRead za końcem: 0",                       FRead( handle, buffer, 10 ) == 0 && FError() == 0 );
   Check( "FSeek na początek i odczyt jeszcze raz",   FSeek( handle, 0, FS_SET ) == 0 && ReadAll( handle, 1000, data, sizeof( data ) ) );
   Check( "FRead 0 bajtów i NULL: 0",                 FRead( handle, buffer, 0 ) == 0 && FRead( handle, NULL, 10 ) == 0 );
   Check( "FClose: T, FError 0",                      FClose( handle ) && FError() == 0 );

   handle = FOpen( "filetest.tmp/low.txt", FO_READ );
   Check( "FSeek FS_SET",                             FSeek( handle, 3, FS_SET ) == 3 && FRead( handle, buffer, 2 ) == 2 && memcmp( buffer, "34", 2 ) == 0 );
   Check( "FSeek FS_RELATIVE 0: bieżąca pozycja",     FSeek( handle, 0, FS_RELATIVE ) == 5 );
   Check( "FSeek FS_RELATIVE wstecz",                 FSeek( handle, -2, FS_RELATIVE ) == 3 && FRead( handle, buffer, 1 ) == 1 && buffer[ 0 ] == '3' );
   Check( "FSeek FS_END",                             FSeek( handle, -1, FS_END ) == 9 && FRead( handle, buffer, 5 ) == 1 && buffer[ 0 ] == '9' );
   Check( "FSeek FS_END 0: rozmiar pliku",            FSeek( handle, 0, FS_END ) == 10 );
   Check( "FSeek origin NIL: od początku",            FSeek( handle, 4, NIL ) == 4 );
   Check( "FSeek za końcem: koniec pliku",            FSeek( handle, 100, FS_SET ) == 10 && FSeek( handle, 5, FS_END ) == 10 && FSeek( handle, 1, FS_RELATIVE ) == 10 );
   Check( "FSeek przed początkiem: 0",                FSeek( handle, -100, FS_END ) == 0 && FSeek( handle, -1, FS_SET ) == 0 && FSeek( handle, -1, FS_RELATIVE ) == 0 );
   Check( "FSeek przycięty: FError 0",                FError() == 0 && FRead( handle, buffer, 1 ) == 1 && buffer[ 0 ] == '0' );
   FClose( handle );

   handle = FOpen( "filetest.tmp/Łódź.txt", FO_READ );
   Check( "FOpen: polska nazwa",                      handle >= 0 && FRead( handle, buffer, sizeof( buffer ) ) == ( int )strlen( "zażółć gęślą jaźń" ) &&
                                                      memcmp( buffer, "zażółć gęślą jaźń", strlen( "zażółć gęślą jaźń" ) ) == 0 );
   FClose( handle );

   Check( "FOpen brak pliku: -1, FError 2",           FOpen( "filetest.tmp/brak.txt", FO_READ ) == F_ERROR && FError() == 2 );
   Check( "FOpen nie tworzy pliku",                   SizeRaw( NAME( "filetest.tmp/brak.txt" ) ) == -1 );
#if defined( _WIN32 )
   Check( "FOpen brak katalogu: -1, FError 3",        FOpen( "filetest.tmp/brak/x.txt", FO_READ ) == F_ERROR && FError() == 3 );
#else
   Check( "FOpen brak katalogu: -1, FError 2",        FOpen( "filetest.tmp/brak/x.txt", FO_READ ) == F_ERROR && FError() == 2 );
#endif
   Check( "FOpen NULL i \"\": -1, FError 2",          FOpen( NULL, NIL ) == F_ERROR && FError() == 2 && FOpen( "", NIL ) == F_ERROR && FError() == 2 );
   Check( "FOpen katalogu: -1, FError 5",             FOpen( "filetest.tmp/sub", FO_READ ) == F_ERROR && FError() == 5 );
   Check( "FError 0 po udanym FOpen",                 ( handle = FOpen( "filetest.tmp/low.txt", FO_READ ) ) >= 0 && FError() == 0 );
   FClose( handle );

   Check( "zły uchwyt: FRead 0, FError 6",            FRead( F_ERROR, buffer, 10 ) == 0 && FError() == 6 && FRead( 9999, buffer, 10 ) == 0 && FError() == 6 );
   Check( "zły uchwyt: FSeek -1, FError 6",           FSeek( F_ERROR, 0, FS_SET ) == -1 && FError() == 6 );
   Check( "zły uchwyt: FClose F, FError 6",           !FClose( 9999 ) && FError() == 6 );
   handle = FOpen( "filetest.tmp/low.txt", FO_READ );
   FClose( handle );
   Check( "drugi FClose: F, FError 6",                !FClose( handle ) && FError() == 6 );

   handle = FOpen( "filetest.tmp/low.txt", FO_WRITE );
   Check( "FO_WRITE: FRead daje błąd",                handle >= 0 && FRead( handle, buffer, 5 ) == 0 && FError() != 0 );
   FClose( handle );
   Check( "FO_WRITE nie obcina pliku",                SizeRaw( NAME( "filetest.tmp/low.txt" ) ) == 10 );
   handle = FOpen( "filetest.tmp/low.txt", FO_READWRITE );
   Check( "FO_READWRITE: odczyt",                     handle >= 0 && FRead( handle, buffer, 3 ) == 3 && memcmp( buffer, "012", 3 ) == 0 );
   FClose( handle );

#if defined( _WIN32 )
   handle = FOpen( "filetest.tmp/low.txt", FO_READ + FO_EXCLUSIVE );
   Check( "FO_EXCLUSIVE: drugi FOpen -1, FError 32",  handle >= 0 && FOpen( "filetest.tmp/low.txt", FO_READ ) == F_ERROR && FError() == 32 );
   FClose( handle );

   handle = FOpen( "filetest.tmp/low.txt", FO_READ + FO_DENYWRITE );
   other = FOpen( "filetest.tmp/low.txt", FO_READ );
   Check( "FO_DENYWRITE: drugi odczyt tak",           handle >= 0 && other >= 0 );
   FClose( other );
   Check( "FO_DENYWRITE: drugi zapis nie",            FOpen( "filetest.tmp/low.txt", FO_WRITE ) == F_ERROR && FError() == 32 );
   FClose( handle );

   handle = FOpen( "filetest.tmp/low.txt", FO_READ + FO_DENYREAD );
   Check( "FO_DENYREAD: drugi odczyt nie",            handle >= 0 && FOpen( "filetest.tmp/low.txt", FO_READ ) == F_ERROR && FError() == 32 );
   FClose( handle );

   handle = FOpen( "filetest.tmp/low.txt", FO_READWRITE + FO_COMPAT );
   other = FOpen( "filetest.tmp/low.txt", FO_READWRITE + FO_DENYNONE );
   Check( "FO_COMPAT i FO_DENYNONE: oba otwarte",     handle >= 0 && other >= 0 );
   FClose( other );
   FClose( handle );
#else
   UNUSED( other );
#endif
}

int main( void )
{
   char text[ 64 ];

   SetUp();
   TestMemo();
   TestFile();
   TestDefaultPath();
   TestLowLevel();
   CleanUp();
   Check( "sprzątanie: katalog usunięty",             !File( "filetest.tmp/a.txt" ) && SizeRaw( NAME( "filetest.tmp/a.txt" ) ) == -1 );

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

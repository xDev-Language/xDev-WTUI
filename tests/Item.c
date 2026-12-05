/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: Item.c
 *
 */


#include "xdev-wtui.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

/* The results are shown in the window, PAGE_LINES lines a page */

#define PAGE_LINES 20

static int failures = 0;
static int lines = 0;

// Pause after a full page and start the next one on a clear screen
// Page() --> NIL
static void Page( void )
{
   if( lines < PAGE_LINES )
      return;

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: następna strona", "N/W" );
   Inkey( 0, NIL );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   lines = 0;
}

// Display the result of one check
// Check( cName, lPassed ) --> NIL
static void Check( const char *name, int passed )
{
   char text[ 256 ];

   Page();
   snprintf( text, sizeof( text ), "%s %s", IIF( passed, "OK  ", "BŁĄD" ), name );
   QOut( text );
   ++lines;
   if( !passed )
      ++failures;
}

static int Block( int value )
{
   return value;
}

/* An array of count integers 1, 2, 3... */
static ITEM *Numbers( int count )
{
   ITEM *array = ItemArrayNew( ( size_t )count );

   for( int i = 1; i <= count; ++i )
      ArraySetNI( array, ( size_t )i, i );

   return array;
}

static void TestTypes( void )
{
   ITEM *item = ItemNew( NULL );
   int   value = 0;

   Check( "ItemType( NULL ) == IT_NIL",            ItemType( NULL ) == IT_NIL );
   Check( "ItemType( ItemNew( NULL ) ) == IT_NIL", ItemType( item ) == IT_NIL );
   Check( "ItemType: IT_LOGICAL",                  ItemType( ItemPutL( item, 1 ) ) == IT_LOGICAL );
   Check( "ItemType: IT_INTEGER",                  ItemType( ItemPutNI( item, 7 ) ) == IT_INTEGER );
   Check( "ItemType: IT_INTEGER w IT_NUMERIC",   ( ItemType( item ) & IT_NUMERIC ) != 0 );
   Check( "ItemType: IT_DOUBLE",                   ItemType( ItemPutND( item, 1.5 ) ) == IT_DOUBLE );
   Check( "ItemType: IT_DOUBLE w IT_NUMERIC",    ( ItemType( item ) & IT_NUMERIC ) != 0 );
   Check( "ItemType: IT_DATE",                     ItemType( ItemPutD( item, 20261201 ) ) == IT_DATE );
   Check( "ItemType: IT_DATE poza IT_NUMERIC",   ( ItemType( item ) & IT_NUMERIC ) == 0 );
   Check( "ItemType: IT_STRING",                   ItemType( ItemPutC( item, "abc" ) ) == IT_STRING );
   Check( "ItemType: IT_POINTER",                  ItemType( ItemPutPtr( item, &value ) ) == IT_POINTER );
   Check( "ItemType: IT_BLOCK",                    ItemType( ItemPutBlock( item, Block ) ) == IT_BLOCK );

   Check( "ItemType: IT_ARRAY",                    ArrayNew( item, 2 ) && ItemType( item ) == IT_ARRAY );
   ItemClear( item );
   Check( "ItemType po ItemClear == IT_NIL",       ItemType( item ) == IT_NIL );

   ItemRelease( item );
}

static void TestDates( void )
{
   ITEM *date   = ItemPutD( NULL, 20261201 );
   ITEM *copy   = ItemNew( date );
   ITEM *number = ItemPutNI( NULL, 20261201 );

   Check( "ItemPutD( NULL, d ) daje nową wartość", date != NULL );
   Check( "ItemGetD == 20261201", ItemGetD( date ) == 20261201 );
   Check( "ItemGetD( NULL ) == 0", ItemGetD( NULL ) == 0 );
   Check( "ItemGetD z liczby == 0", ItemGetD( number ) == 0 );
   Check( "ItemGetNInt z daty == 0", ItemGetNInt( date ) == 0 );
   Check( "ItemCopy daty: typ i wartość", ItemType( copy ) == IT_DATE && ItemGetD( copy ) == 20261201 );
   Check( "ItemPutD: pusta data 0", ItemType( ItemPutD( copy, 0 ) ) == IT_DATE && ItemGetD( copy ) == 0 );
   Check( "ItemPutD zastępuje tekst", ItemGetD( ItemPutD( ItemPutC( number, "tekst" ), 19991231 ) ) == 19991231 );
   ItemClear( date );
   Check( "ItemClear daty == IT_NIL", ItemType( date ) == IT_NIL && ItemGetD( date ) == 0 );

   ItemRelease( number );
   ItemRelease( copy );
   ItemRelease( date );
}

static void TestArrayNew( void )
{
   ITEM *item = ItemNew( NULL );

   Check( "ArrayNew( NULL, 3 ) == 0", ArrayNew( NULL, 3 ) == 0 );
   Check( "ArrayNew( item, -1 ) == 0", ArrayNew( item, -1 ) == 0 );
   Check( "ArrayNew( item, -1 ) nie zmienia wartości", ItemType( item ) == IT_NIL );
   Check( "ArrayNew( item, 0 ) == 1", ArrayNew( item, 0 ) == 1 && ArrayLen( item ) == 0 );

   ItemRelease( item );
}

static void TestGetSet( void )
{
   ITEM       *array = ItemArrayNew( 6 );
   ITEM       *scalar = ItemPutNI( NULL, 1 );
   const char *text = "Zażółć gęślą jaźń";

   Check( "ArraySetL / ArrayGetL", ArraySetL( array, 1, 1 ) && ArrayGetL( array, 1 ) == 1 );
   Check( "ArraySetNInt / ArrayGetNInt", ArraySetNInt( array, 2, INT64_C( 9000000000 ) ) && ArrayGetNInt( array, 2 ) == INT64_C( 9000000000 ) );
   Check( "ArraySetND / ArrayGetND", ArraySetND( array, 3, 2.5 ) && ArrayGetND( array, 3 ) == 2.5 );
   Check( "ArraySetD / ArrayGetD", ArraySetD( array, 4, 20261201 ) && ArrayGetD( array, 4 ) == 20261201 );
   Check( "ArraySetD: typ IT_DATE", ItemType( ArrayGetItemPtr( array, 4 ) ) == IT_DATE );
   Check( "ArraySetC / ArrayGetCPtr", ArraySetC( array, 5, text ) && strcmp( ArrayGetCPtr( array, 5 ), text ) == 0 );
   Check( "ArrayGetCLen == strlen (bajty UTF-8)", ArrayGetCLen( array, 5 ) == strlen( text ) );
   Check( "ArraySetC( NULL ) daje \"\"", ArraySetC( array, 6, NULL ) && strcmp( ArrayGetCPtr( array, 6 ), "" ) == 0 );
   Check( "ArraySetC zastępuje tekst", ArraySetC( array, 5, "x" ) && ArrayGetCLen( array, 5 ) == 1 );

   Check( "ArrayGetCPtr: element nie tekst == \"\"", strcmp( ArrayGetCPtr( array, 1 ), "" ) == 0 );
   Check( "ArrayGetD: element nie data == 0", ArrayGetD( array, 2 ) == 0 );
   Check( "ArrayGetND z liczby całkowitej", ArrayGetND( array, 2 ) == 9000000000.0 );

   /* indeks 0 */
   Check( "indeks 0: gettery 0 / NULL", ArrayGetL( array, 0 ) == 0 && ArrayGetNInt( array, 0 ) == 0 && ArrayGetND( array, 0 ) == 0.0 && ArrayGetD( array, 0 ) == 0 && ArrayGetCPtr( array, 0 ) == NULL && ArrayGetCLen( array, 0 ) == 0 );
   Check( "indeks 0: settery 0", ArraySetL( array, 0, 1 ) == 0 && ArraySetNInt( array, 0, 1 ) == 0 && ArraySetND( array, 0, 1.0 ) == 0 && ArraySetD( array, 0, 20261201 ) == 0 && ArraySetC( array, 0, "a" ) == 0 );

   /* indeks > długość */
   Check( "indeks 7 > 6: gettery 0 / NULL", ArrayGetL( array, 7 ) == 0 && ArrayGetNInt( array, 7 ) == 0 && ArrayGetND( array, 7 ) == 0.0 && ArrayGetD( array, 7 ) == 0 && ArrayGetCPtr( array, 7 ) == NULL && ArrayGetCLen( array, 7 ) == 0 );
   Check( "indeks 7 > 6: settery 0", ArraySetL( array, 7, 1 ) == 0 && ArraySetNInt( array, 7, 1 ) == 0 && ArraySetND( array, 7, 1.0 ) == 0 && ArraySetD( array, 7, 20261201 ) == 0 && ArraySetC( array, 7, "a" ) == 0 );
   Check( "settery poza zakresem nie zmieniają długości", ArrayLen( array ) == 6 );

   /* NULL i wartość, która nie jest tablicą */
   Check( "NULL: gettery 0 / NULL", ArrayGetL( NULL, 1 ) == 0 && ArrayGetNInt( NULL, 1 ) == 0 && ArrayGetND( NULL, 1 ) == 0.0 && ArrayGetD( NULL, 1 ) == 0 && ArrayGetCPtr( NULL, 1 ) == NULL && ArrayGetCLen( NULL, 1 ) == 0 );
   Check( "NULL: settery 0", ArraySetL( NULL, 1, 1 ) == 0 && ArraySetNInt( NULL, 1, 1 ) == 0 && ArraySetND( NULL, 1, 1.0 ) == 0 && ArraySetD( NULL, 1, 20261201 ) == 0 && ArraySetC( NULL, 1, "a" ) == 0 );
   Check( "nie tablica: getter NULL, setter 0", ArrayGetCPtr( scalar, 1 ) == NULL && ArraySetC( scalar, 1, "a" ) == 0 && ItemGetNI( scalar ) == 1 );

   ItemRelease( scalar );
   ItemRelease( array );
}

static void TestArraySize( void )
{
   ITEM *array = Numbers( 3 );
   ITEM *scalar = ItemPutNI( NULL, 1 );

   ArraySetC( array, 3, "tekst" );

   Check( "ArraySize 3 -> 5", ArraySize( array, 5 ) == 1 && ArrayLen( array ) == 5 );
   Check( "ArraySize: stare elementy zostają", ArrayGetNI( array, 1 ) == 1 && ArrayGetNI( array, 2 ) == 2 && strcmp( ArrayGetCPtr( array, 3 ), "tekst" ) == 0 );
   Check( "ArraySize: nowe elementy NIL", ItemType( ArrayGetItemPtr( array, 4 ) ) == IT_NIL && ItemType( ArrayGetItemPtr( array, 5 ) ) == IT_NIL );
   Check( "ArraySize 5 -> 2 (zwalnia tekst)", ArraySize( array, 2 ) == 1 && ArrayLen( array ) == 2 && ArrayGetNI( array, 2 ) == 2 );
   Check( "ArraySize: element 3 poza tablicą", ArrayGetItemPtr( array, 3 ) == NULL );
   Check( "ArraySize 2 -> 2", ArraySize( array, 2 ) == 1 && ArrayLen( array ) == 2 );
   Check( "ArraySize 2 -> 0", ArraySize( array, 0 ) == 1 && ArrayLen( array ) == 0 );
   Check( "ArraySize 0: element 1 poza tablicą", ArrayGetItemPtr( array, 1 ) == NULL );
   Check( "ArraySize 0 -> 2: same NIL", ArraySize( array, 2 ) == 1 && ArrayLen( array ) == 2 && ItemType( ArrayGetItemPtr( array, 1 ) ) == IT_NIL && ItemType( ArrayGetItemPtr( array, 2 ) ) == IT_NIL );
   Check( "ArraySize( NULL ) == 0", ArraySize( NULL, 3 ) == 0 );
   Check( "ArraySize( nie tablica ) == 0", ArraySize( scalar, 3 ) == 0 && ItemType( scalar ) == IT_INTEGER );

   ItemRelease( scalar );
   ItemRelease( array );
}

static void TestArrayDel( void )
{
   ITEM *array = Numbers( 4 );
   ITEM *empty = ItemArrayNew( 0 );

   ArraySetC( array, 2, "dwa" );

   Check( "ArrayDel( 2 ): { 1, \"dwa\", 3, 4 } -> { 1, 3, 4, NIL }", ArrayDel( array, 2 ) == 1 && ArrayGetNI( array, 1 ) == 1 && ArrayGetNI( array, 2 ) == 3 && ArrayGetNI( array, 3 ) == 4 && ItemType( ArrayGetItemPtr( array, 4 ) ) == IT_NIL );
   Check( "ArrayDel: długość bez zmian", ArrayLen( array ) == 4 );
   Check( "ArrayDel( 3 ): { 1, 3, NIL, NIL }", ArrayDel( array, 3 ) == 1 && ArrayGetNI( array, 2 ) == 3 && ItemType( ArrayGetItemPtr( array, 3 ) ) == IT_NIL && ItemType( ArrayGetItemPtr( array, 4 ) ) == IT_NIL );
   Check( "ArrayDel( 0 ) == 0", ArrayDel( array, 0 ) == 0 );
   Check( "ArrayDel( 5 > 4 ) == 0", ArrayDel( array, 5 ) == 0 );
   Check( "ArrayDel( NULL ) == 0", ArrayDel( NULL, 1 ) == 0 );
   Check( "ArrayDel( pusta tablica ) == 0", ArrayDel( empty, 1 ) == 0 );
   Check( "ArrayDel: długość nadal 4", ArrayLen( array ) == 4 );

   ItemRelease( empty );
   ItemRelease( array );
}

static void TestArrayIns( void )
{
   ITEM *array = Numbers( 4 );
   ITEM *empty = ItemArrayNew( 0 );

   ArraySetC( array, 4, "cztery" );

   Check( "ArrayIns( 2 ): { 1, 2, 3, \"cztery\" } -> { 1, NIL, 2, 3 }", ArrayIns( array, 2 ) == 1 && ArrayGetNI( array, 1 ) == 1 && ItemType( ArrayGetItemPtr( array, 2 ) ) == IT_NIL && ArrayGetNI( array, 3 ) == 2 && ArrayGetNI( array, 4 ) == 3 );
   Check( "ArrayIns: długość bez zmian", ArrayLen( array ) == 4 );
   Check( "ArrayIns( 4 ): { 1, NIL, 2, NIL }", ArrayIns( array, 4 ) == 1 && ArrayGetNI( array, 3 ) == 2 && ItemType( ArrayGetItemPtr( array, 4 ) ) == IT_NIL );
   Check( "ArrayIns( 1 ): { NIL, 1, NIL, 2 }", ArrayIns( array, 1 ) == 1 && ItemType( ArrayGetItemPtr( array, 1 ) ) == IT_NIL && ArrayGetNI( array, 2 ) == 1 && ArrayGetNI( array, 4 ) == 2 );
   Check( "ArrayIns( 0 ) == 0", ArrayIns( array, 0 ) == 0 );
   Check( "ArrayIns( 5 > 4 ) == 0", ArrayIns( array, 5 ) == 0 );
   Check( "ArrayIns( NULL ) == 0", ArrayIns( NULL, 1 ) == 0 );
   Check( "ArrayIns( pusta tablica ) == 0", ArrayIns( empty, 1 ) == 0 );
   Check( "ArrayIns: długość nadal 4", ArrayLen( array ) == 4 );

   ItemRelease( empty );
   ItemRelease( array );
}

/* Tablica jest referencją: ArraySet, ArrayAdd, ItemNew i ItemCopy dają tę samą tablicę */
static void TestArrayCopy( void )
{
   ITEM *inner = Numbers( 2 );
   ITEM *outer = ItemArrayNew( 1 );
   ITEM *other;
   ITEM *holder = ItemNew( NULL );

   Check( "ArraySet( outer, 1, inner )", ArraySet( outer, 1, inner ) == 1 );
   Check( "ArrayAdd( outer, inner )", ArrayAdd( outer, inner ) == 1 && ArrayLen( outer ) == 2 );
   ArraySetNI( inner, 1, 99 );
   ArraySize( inner, 5 );
   Check( "referencja: ArraySet widzi zmiany oryginału", ArrayGetNI( ArrayGetItemPtr( outer, 1 ), 1 ) == 99 && ArrayLen( ArrayGetItemPtr( outer, 1 ) ) == 5 );
   Check( "referencja: ArrayAdd widzi zmiany oryginału", ArrayGetNI( ArrayGetItemPtr( outer, 2 ), 1 ) == 99 && ArrayLen( ArrayGetItemPtr( outer, 2 ) ) == 5 );

   other = ItemNew( inner );
   ItemCopy( holder, inner );
   ArraySetNI( other, 2, 77 );
   Check( "referencja: ItemNew i ItemCopy",            ArrayGetNI( inner, 2 ) == 77 && ArrayGetNI( holder, 2 ) == 77 );

   /* zwolnienie jednej referencji nie zwalnia tablicy */
   ItemRelease( inner );
   ItemRelease( other );
   Check( "po ItemRelease innych referencji tablica żyje", ArrayLen( holder ) == 5 && ArrayGetNI( holder, 1 ) == 99 && ArrayGetNI( ArrayGetItemPtr( outer, 2 ), 2 ) == 77 );
   ItemClear( holder );
   Check( "ItemClear: NIL, element nadal żyje",        ItemType( holder ) == IT_NIL && ArrayLen( ArrayGetItemPtr( outer, 1 ) ) == 5 );

   ItemRelease( holder );
   ItemRelease( outer );
}

/* AClone(): pełna kopia; podtablica dwa razy w źródle jest dwa razy w kopii; tablica, która zawiera
   samą siebie, nie zapętla */
static void TestAClone( void )
{
   ITEM *source = Numbers( 2 );
   ITEM *inner = Numbers( 2 );
   ITEM *scalar = ItemPutNI( NULL, 1 );
   ITEM *clone;
   ITEM *empty;

   ArrayAdd( source, inner );
   ArrayAdd( source, inner );
   clone = AClone( source );
   Check( "AClone: długość i wartości",               ArrayLen( clone ) == 4 && ArrayGetNI( clone, 1 ) == 1 && ArrayGetNI( clone, 2 ) == 2 && ArrayLen( ArrayGetItemPtr( clone, 3 ) ) == 2 );
   ArraySetNI( source, 1, 99 );
   ArraySetNI( inner, 1, 88 );
   Check( "AClone: zmiana źródła nie dociera do kopii", ArrayGetNI( clone, 1 ) == 1 && ArrayGetNI( ArrayGetItemPtr( clone, 3 ), 1 ) == 1 );
   ArraySetNI( ArrayGetItemPtr( clone, 3 ), 2, 7 );
   Check( "AClone: podtablica dwa razy = jedna kopia", ArrayGetNI( ArrayGetItemPtr( clone, 4 ), 2 ) == 7 && ArrayGetNI( inner, 2 ) == 2 );
   ItemRelease( clone );

   empty = ItemArrayNew( 0 );
   clone = AClone( empty );
   Check( "AClone( {} ): pusta tablica",              ItemType( clone ) == IT_ARRAY && ArrayLen( clone ) == 0 );
   ItemRelease( clone );
   ItemRelease( empty );
   Check( "AClone( nie tablica ) i AClone( NULL ) == NULL", AClone( scalar ) == NULL && AClone( NULL ) == NULL );

   /* tablica, która zawiera samą siebie; cykl rozpinany przed zwolnieniem, bo bez odśmiecacza
      taka tablica zostaje w pamięci */
   ArraySize( source, 1 );
   ArrayAdd( source, source );
   clone = AClone( source );
   Check( "AClone: tablica zawierająca samą siebie",   ArrayLen( clone ) == 2 && ArrayLen( ArrayGetItemPtr( clone, 2 ) ) == 2 );
   ArraySetNI( clone, 1, 5 );
   Check( "AClone: kopia zawiera samą siebie",        ArrayGetNI( ArrayGetItemPtr( clone, 2 ), 1 ) == 5 && ArrayGetNI( source, 1 ) == 99 );
   ArraySet( clone, 2, NULL );
   ArraySet( source, 2, NULL );

   ItemRelease( clone );
   ItemRelease( scalar );
   ItemRelease( inner );
   ItemRelease( source );
}

/* ArrayAdd z elementem tej samej tablicy: xrealloc może przenieść bufor przed kopiowaniem;
   ItemCopy do NULL */
static void TestSelfCopy( void )
{
   ITEM *array = ItemArrayNew( 1 );
   ITEM *text = ItemPutC( NULL, "tekst" );
   int   same = 1;

   ArraySetC( array, 1, "element pierwszy" );
   for( int i = 0; i < 200; ++i )
      ArrayAdd( array, ArrayGetItemPtr( array, 1 ) );

   for( size_t i = 1; i <= 201; ++i )
      same = same && strcmp( ArrayGetCPtr( array, i ), "element pierwszy" ) == 0;

   Check( "ArrayAdd( a, element a ) x200", ArrayLen( array ) == 201 && same );
   Check( "ArrayAdd( a, a ): element to ta sama tablica", ArrayAdd( array, array ) == 1 && ArrayLen( array ) == 202 && ArrayLen( ArrayGetItemPtr( array, 202 ) ) == 202 );
   Check( "ArrayAdd( a, NULL ): element NIL", ArrayAdd( array, NULL ) == 1 && ItemType( ArrayGetItemPtr( array, 203 ) ) == IT_NIL && ArrayLen( ArrayGetItemPtr( array, 202 ) ) == 203 );

   /* cykl rozpinany przed zwolnieniem: bez odśmiecacza tablica zostałaby w pamięci */
   ArraySet( array, 202, NULL );

   ItemCopy( NULL, text );
   Check( "ItemCopy( NULL, source ) nie wywraca się", strcmp( ItemGetCPtr( text ), "tekst" ) == 0 );

   ItemRelease( text );
   ItemRelease( array );
}

// Does the array hold these integers? NIL in values is a NIL element
// Same( aArray, aValues, nCount ) --> lSame
static int Same( const ITEM *array, const int *values, int count )
{
   if( ArrayLen( array ) != count )
      return 0;

   for( int i = 0; i < count; ++i )
   {
      const ITEM *element = ArrayGetItemPtr( array, ( size_t )i + 1 );

      if( values[ i ] == NIL )
      {
         if( ItemType( element ) != IT_NIL )
            return 0;
      }
      else if( ItemType( element ) != IT_INTEGER || ItemGetNI( element ) != values[ i ] )
         return 0;
   }

   return 1;
}

// The xBase functions: AAdd(), ASize(), ADel(), AIns(), ATail(), AFill(), ACopy(), Array()
static void TestXBaseArrays( void )
{
   ITEM *array = ItemArrayNew( 0 );
   ITEM *value = ItemPutNI( NULL, 5 );
   ITEM *scalar = ItemPutNI( NULL, 1 );
   ITEM *source = Numbers( 5 );
   ITEM *target = ItemArrayNew( 3 );
   ITEM *matrix;

   /* AAdd() */
   Check( "AAdd( a, 5 ) zwraca wartość",                AAdd( array, value ) == value && Same( array, ( int[] ){ 5 }, 1 ) );
   Check( "AAdd( a, NULL ) dodaje NIL i zwraca NULL",   AAdd( array, NULL ) == NULL && Same( array, ( int[] ){ 5, NIL }, 2 ) );
   Check( "AAdd( nie tablica ) == NULL",                AAdd( scalar, value ) == NULL && ItemGetNI( scalar ) == 1 );

   /* ASize() */
   Check( "ASize( a, 4 ) zwraca a",                     ASize( array, 4 ) == array && Same( array, ( int[] ){ 5, NIL, NIL, NIL }, 4 ) );
   Check( "ASize( a, -1 ) nic nie zmienia",             ASize( array, -1 ) == array && ArrayLen( array ) == 4 );
   Check( "ASize( a, 0 )",                              ASize( array, 0 ) == array && ArrayLen( array ) == 0 );
   Check( "ASize( nie tablica ) == NULL",               ASize( scalar, 3 ) == NULL );
   ItemRelease( array );

   /* ADel() i AIns() */
   array = Numbers( 4 );
   Check( "ADel( { 1, 2, 3, 4 }, 2 ) -> { 1, 3, 4, NIL }", ADel( array, 2 ) == array && Same( array, ( int[] ){ 1, 3, 4, NIL }, 4 ) );
   Check( "ADel( a, 0 ) i ADel( a, 9 ) nic nie zmieniają", ADel( array, 0 ) == array && ADel( array, 9 ) == array && Same( array, ( int[] ){ 1, 3, 4, NIL }, 4 ) );
   Check( "AIns( a, 1 ) -> { NIL, 1, 3, 4 }",           AIns( array, 1 ) == array && Same( array, ( int[] ){ NIL, 1, 3, 4 }, 4 ) );
   Check( "AIns( a, 0 ) i AIns( a, 9 ) nic nie zmieniają", AIns( array, 0 ) == array && AIns( array, 9 ) == array && Same( array, ( int[] ){ NIL, 1, 3, 4 }, 4 ) );
   Check( "ADel / AIns( nie tablica ) == NULL",         ADel( scalar, 1 ) == NULL && AIns( scalar, 1 ) == NULL );

   /* ATail() */
   Check( "ATail( a ) == ostatni element",              ItemGetNI( ATail( array ) ) == 4 && ArrayLen( array ) == 4 );
   Check( "ATail( NULL ) i ATail( nie tablica ) == NULL", ATail( NULL ) == NULL && ATail( scalar ) == NULL );
   ItemRelease( array );
   array = ItemArrayNew( 0 );
   Check( "ATail( pusta tablica ) == NULL",             ATail( array ) == NULL );
   ItemRelease( array );

   /* AFill() */
   array = Numbers( 5 );
   ItemPutNI( value, 7 );
   Check( "AFill( a, 7 ) wypełnia wszystko",            AFill( array, value, NIL, NIL ) == array && Same( array, ( int[] ){ 7, 7, 7, 7, 7 }, 5 ) );
   ItemPutNI( value, 9 );
   Check( "AFill( a, 9, 2, 2 )",                        AFill( array, value, 2, 2 ) == array && Same( array, ( int[] ){ 7, 9, 9, 7, 7 }, 5 ) );
   ItemPutNI( value, 1 );
   Check( "AFill( a, 1, 4 ) do końca",                  AFill( array, value, 4, NIL ) == array && Same( array, ( int[] ){ 7, 9, 9, 1, 1 }, 5 ) );
   Check( "AFill( a, NULL, 5, 1 ) wstawia NIL",         AFill( array, NULL, 5, 1 ) == array && Same( array, ( int[] ){ 7, 9, 9, 1, NIL }, 5 ) );
   Check( "AFill: start 0, start 9, count -1 bez zmian", AFill( array, value, 0, NIL ) == array && AFill( array, value, 9, NIL ) == array && AFill( array, value, 1, -1 ) == array && Same( array, ( int[] ){ 7, 9, 9, 1, NIL }, 5 ) );
   Check( "AFill( nie tablica ) == NULL",               AFill( scalar, value, NIL, NIL ) == NULL );
   ItemRelease( array );

   /* ACopy() */
   Check( "ACopy( { 1..5 }, cel 3 ) nie powiększa celu", ACopy( source, target, NIL, NIL, NIL ) == target && Same( target, ( int[] ){ 1, 2, 3 }, 3 ) );
   array = ItemArrayNew( 5 );
   Check( "ACopy( src, cel, 2, 2, 3 )",                 ACopy( source, array, 2, 2, 3 ) == array && Same( array, ( int[] ){ NIL, NIL, 2, 3, NIL }, 5 ) );
   Check( "ACopy: start 9 bez zmian",                   ACopy( source, array, 9, NIL, NIL ) == array && Same( array, ( int[] ){ NIL, NIL, 2, 3, NIL }, 5 ) );
   ItemRelease( array );
   array = Numbers( 5 );
   Check( "ACopy( a, a, 1, 3, 2 ) -> { 1, 1, 2, 3, 5 }", ACopy( array, array, 1, 3, 2 ) == array && Same( array, ( int[] ){ 1, 1, 2, 3, 5 }, 5 ) );
   ItemRelease( array );
   array = Numbers( 5 );
   Check( "ACopy( a, a, 2, 3, 1 ) -> { 2, 3, 4, 4, 5 }", ACopy( array, array, 2, 3, 1 ) == array && Same( array, ( int[] ){ 2, 3, 4, 4, 5 }, 5 ) );
   Check( "ACopy( nie tablica ) == NULL",               ACopy( scalar, array, NIL, NIL, NIL ) == NULL && ACopy( array, scalar, NIL, NIL, NIL ) == NULL );
   ItemRelease( array );

   /* Array() */
   matrix = Array( 3, 2 );
   Check( "Array( 3, 2 ): 3 x 2",                       ItemType( matrix ) == IT_ARRAY && ArrayLen( matrix ) == 3 && Same( ArrayGetItemPtr( matrix, 1 ), ( int[] ){ NIL, NIL }, 2 ) && Same( ArrayGetItemPtr( matrix, 3 ), ( int[] ){ NIL, NIL }, 2 ) );
   ItemRelease( matrix );
   matrix = Array( 4 );
   Check( "Array( 4 ): same NIL",                       Same( matrix, ( int[] ){ NIL, NIL, NIL, NIL }, 4 ) );
   ItemRelease( matrix );
   matrix = Array( 0 );
   Check( "Array( 0 ): pusta",                          ItemType( matrix ) == IT_ARRAY && ArrayLen( matrix ) == 0 );
   ItemRelease( matrix );
   Check( "Array( -1 ) i Array( 2, -1 ) == NULL",       Array( -1 ) == NULL && Array( 2, -1 ) == NULL );

   ItemRelease( target );
   ItemRelease( source );
   ItemRelease( scalar );
   ItemRelease( value );
}

/* The cargo of the blocks of TestArrayBlocks() */
typedef struct
{
   ITEM *array;
   int   calls;
   int   sum;
   int   indexes;
} BLOCKCARGO;

/* AEval(): adds the elements and their positions */
static void EvalSum( ITEM *element, int index, void *cargo )
{
   BLOCKCARGO *state = cargo;

   ++state->calls;
   state->sum += ItemGetNI( element );
   state->indexes = state->indexes * 10 + index;
}

/* AEval(): shortens the array to 2 elements at the first call */
static void EvalShrink( ITEM *element, int index, void *cargo )
{
   BLOCKCARGO *state = cargo;

   ( void )element;
   ( void )index;
   ++state->calls;
   ASize( state->array, 2 );
}

/* AEval(): the second element of each subarray becomes 0 */
static void EvalZeroSecond( ITEM *element, int index, void *cargo )
{
   ( void )index;
   ( void )cargo;
   ArraySetNI( element, 2, 0 );
}

/* AScan(): an element above the number in cargo */
static xBool ScanAbove( const ITEM *element, void *cargo )
{
   return IIF( ItemGetNI( element ) > *( int * )cargo, T, F );
}

/* ASort(): descending */
static xBool SortDescending( const ITEM *first, const ITEM *second, void *cargo )
{
   ( void )cargo;

   return IIF( ItemGetNI( first ) > ItemGetNI( second ), T, F );
}

/* ASort(): the subarrays by their second element */
static xBool SortBySecond( const ITEM *first, const ITEM *second, void *cargo )
{
   ( void )cargo;

   return IIF( ArrayGetNI( first, 2 ) < ArrayGetNI( second, 2 ), T, F );
}

/* ASort(): shortens the array to 1 element at the first call */
static xBool SortShrink( const ITEM *first, const ITEM *second, void *cargo )
{
   ( void )first;
   ( void )second;
   ASize( cargo, 1 );

   return T;
}

/* An array of texts */
static ITEM *Texts( const char **values, int count )
{
   ITEM *array = ItemArrayNew( ( size_t )count );

   for( int i = 1; i <= count; ++i )
      ArraySetC( array, ( size_t )i, values[ i - 1 ] );

   return array;
}

static int SameText( const ITEM *array, size_t index, const char *value )
{
   return ItemType( ArrayGetItemPtr( array, index ) ) == IT_STRING && strcmp( ArrayGetCPtr( array, index ), value ) == 0;
}

static void TestArrayBlocks( void )
{
   static const char *names[] = { "Tom", "Maryanne", "Sue" };
   BLOCKCARGO state = { NULL, 0, 0, 0 };
   ITEM *array = Numbers( 5 );
   ITEM *search = ItemNew( NULL );
   ITEM *scalar = ItemPutNI( NULL, 1 );
   int   limit = 3;
   int   exact;

   /* AEval() */
   Check( "AEval( { 1..5 } ): suma 15, pozycje 12345",  AEval( array, EvalSum, NIL, NIL, &state ) == array && state.sum == 15 && state.indexes == 12345 );
   state = ( BLOCKCARGO ){ NULL, 0, 0, 0 };
   Check( "AEval( a, b, 2, 2 ): elementy 2 i 3",        AEval( array, EvalSum, 2, 2, &state ) == array && state.sum == 5 && state.indexes == 23 );
   state = ( BLOCKCARGO ){ NULL, 0, 0, 0 };
   Check( "AEval( a, b, 0 ) zaczyna od 1",              AEval( array, EvalSum, 0, NIL, &state ) == array && state.calls == 5 );
   state = ( BLOCKCARGO ){ NULL, 0, 0, 0 };
   Check( "AEval: start 9 i count 0 bez wywołań",       AEval( array, EvalSum, 9, NIL, &state ) == array && AEval( array, EvalSum, 1, 0, &state ) == array && state.calls == 0 );
   Check( "AEval( a, NULL ) i AEval( nie tablica ) == NULL", AEval( array, NULL, NIL, NIL, NULL ) == NULL && AEval( scalar, EvalSum, NIL, NIL, &state ) == NULL );
   state = ( BLOCKCARGO ){ array, 0, 0, 0 };
   Check( "AEval: blok skraca tablicę do 2",            AEval( array, EvalShrink, NIL, NIL, &state ) == array && state.calls == 2 && ArrayLen( array ) == 2 );
   ItemRelease( array );
   array = Array( 2, 2 );
   ArraySetNI( ArrayGetItemPtr( array, 1 ), 2, 5 );
   ArraySetNI( ArrayGetItemPtr( array, 2 ), 2, 6 );
   AEval( array, EvalZeroSecond, NIL, NIL, NULL );
   Check( "AEval: zmiana podtablicy w bloku dociera do tablicy", ArrayGetNI( ArrayGetItemPtr( array, 1 ), 2 ) == 0 && ArrayGetNI( ArrayGetItemPtr( array, 2 ), 2 ) == 0 );
   ItemRelease( array );

   /* AScan() z wartością */
   array = Numbers( 5 );
   Check( "AScan( { 1..5 }, 3 ) == 3",                  AScan( array, ItemPutNI( search, 3 ), NIL, NIL, NULL, NULL ) == 3 );
   Check( "AScan( { 1..5 }, 3.0 ) == 3",                AScan( array, ItemPutND( search, 3.0 ), NIL, NIL, NULL, NULL ) == 3 );
   Check( "AScan( { 1..5 }, 9 ) == 0",                  AScan( array, ItemPutNI( search, 9 ), NIL, NIL, NULL, NULL ) == 0 );
   ItemPutNI( search, 3 );
   Check( "AScan: start 4 i count 2 pomijają 3",        AScan( array, search, 4, NIL, NULL, NULL ) == 0 && AScan( array, search, 1, 2, NULL, NULL ) == 0 );
   Check( "AScan( { 1..5 }, \"3\" ) == 0",              AScan( array, ItemPutC( search, "3" ), NIL, NIL, NULL, NULL ) == 0 );
   Check( "AScan( nie tablica ) == 0",                  AScan( scalar, scalar, NIL, NIL, NULL, NULL ) == 0 );
   ArraySetD( array, 2, 20261202 );
   ArraySetL( array, 3, T );
   ArraySet( array, 4, NULL );
   Check( "AScan: data, logiczna i NIL (NULL)",         AScan( array, ItemPutD( search, 20261202 ), NIL, NIL, NULL, NULL ) == 2 && AScan( array, ItemPutL( search, T ), NIL, NIL, NULL, NULL ) == 3 && AScan( array, NULL, NIL, NIL, NULL, NULL ) == 4 );
   ItemRelease( array );

   /* AScan() z tekstem i _SET_EXACT */
   array = Texts( names, 3 );
   Check( "AScan( a, \"Mary\" ) == 2",                  AScan( array, ItemPutC( search, "Mary" ), NIL, NIL, NULL, NULL ) == 2 );
   Check( "AScan( a, \"\" ) == 1",                      AScan( array, ItemPutC( search, "" ), NIL, NIL, NULL, NULL ) == 1 );
   Check( "AScan( a, \"Sue  \" ) == 0",                 AScan( array, ItemPutC( search, "Sue  " ), NIL, NIL, NULL, NULL ) == 0 );
   exact = Set( _SET_EXACT, T );
   Check( "Set( _SET_EXACT ) poprzednio 0",             exact == 0 && Set( _SET_EXACT, NIL ) == 1 );
   Check( "EXACT: AScan( a, \"Mary\" ) == 0",           AScan( array, ItemPutC( search, "Mary" ), NIL, NIL, NULL, NULL ) == 0 );
   Check( "EXACT: AScan( a, \"Sue  \" ) == 3",          AScan( array, ItemPutC( search, "Sue  " ), NIL, NIL, NULL, NULL ) == 3 );
   Set( _SET_EXACT, exact );
   ItemRelease( array );

   /* AScan() z blokiem */
   array = Numbers( 5 );
   Check( "AScan( a, , , , > 3 ) == 4",                 AScan( array, NULL, NIL, NIL, ScanAbove, &limit ) == 4 );
   Check( "AScan: blok, search pomijany",               AScan( array, ItemPutNI( search, 1 ), NIL, NIL, ScanAbove, &limit ) == 4 );
   limit = 9;
   Check( "AScan( a, , , , > 9 ) == 0",                 AScan( array, NULL, NIL, NIL, ScanAbove, &limit ) == 0 );
   ItemRelease( array );

   /* ASort() */
   array = Numbers( 5 );
   ArraySetNI( array, 1, 3 );
   ArraySetNI( array, 2, 5 );
   ArraySetNI( array, 3, 1 );
   ArraySetNI( array, 4, 2 );
   ArraySetNI( array, 5, 4 );
   Check( "ASort( { 3, 5, 1, 2, 4 } )",                 ASort( array, NIL, NIL, NULL, NULL ) == array && Same( array, ( int[] ){ 1, 2, 3, 4, 5 }, 5 ) );
   Check( "ASort( a, , , malejąco )",                   ASort( array, NIL, NIL, SortDescending, NULL ) == array && Same( array, ( int[] ){ 5, 4, 3, 2, 1 }, 5 ) );
   Check( "ASort( { 5..1 }, 2, 3 ) -> { 5, 2, 3, 4, 1 }", ASort( array, 2, 3, NULL, NULL ) == array && Same( array, ( int[] ){ 5, 2, 3, 4, 1 }, 5 ) );
   Check( "ASort: start 9 i count 1 bez zmian",         ASort( array, 9, NIL, NULL, NULL ) == array && ASort( array, 1, 1, NULL, NULL ) == array && Same( array, ( int[] ){ 5, 2, 3, 4, 1 }, 5 ) );
   Check( "ASort( nie tablica ) == NULL",               ASort( scalar, NIL, NIL, NULL, NULL ) == NULL );
   ItemRelease( array );

   array = ItemArrayNew( 3 );
   ArraySetNI( array, 1, 2 );
   ArraySetND( array, 2, 1.5 );
   ArraySetNI( array, 3, 1 );
   ASort( array, NIL, NIL, NULL, NULL );
   Check( "ASort( { 2, 1.5, 1 } ) -> { 1, 1.5, 2 }",    ArrayGetNI( array, 1 ) == 1 && ArrayGetND( array, 2 ) == 1.5 && ArrayGetNI( array, 3 ) == 2 );
   ItemRelease( array );

   array = ItemArrayNew( 5 );
   ArraySetNI( array, 1, 3 );
   ArraySetC( array, 2, "b" );
   ArraySetL( array, 3, T );
   ArraySetC( array, 4, "a" );
   ArraySetL( array, 5, F );
   ASort( array, NIL, NIL, NULL, NULL );
   Check( "ASort: teksty, logiczne, liczby",            SameText( array, 1, "a" ) && SameText( array, 2, "b" ) && ItemType( ArrayGetItemPtr( array, 3 ) ) == IT_LOGICAL && !ArrayGetL( array, 3 ) && ArrayGetL( array, 4 ) && ArrayGetNI( array, 5 ) == 3 );
   ItemRelease( array );

   array = Texts( ( const char *[] ){ "AB", "B", "A" }, 3 );
   ASort( array, NIL, NIL, NULL, NULL );
   Check( "ASort( { \"AB\", \"B\", \"A\" } ) -> A, AB, B", SameText( array, 1, "A" ) && SameText( array, 2, "AB" ) && SameText( array, 3, "B" ) );
   ItemRelease( array );

   array = Array( 3, 2 );
   for( int i = 1; i <= 3; ++i )
   {
      ArraySetC( ArrayGetItemPtr( array, ( size_t )i ), 1, names[ i - 1 ] );
      ArraySetNI( ArrayGetItemPtr( array, ( size_t )i ), 2, ( int[] ){ 14, 23, 16 }[ i - 1 ] );
   }
   ASort( array, NIL, NIL, SortBySecond, NULL );
   Check( "ASort: podtablice według drugiego elementu", SameText( ArrayGetItemPtr( array, 1 ), 1, "Tom" ) && SameText( ArrayGetItemPtr( array, 2 ), 1, "Sue" ) && SameText( ArrayGetItemPtr( array, 3 ), 1, "Maryanne" ) );
   ItemRelease( array );

   array = Numbers( 5 );
   Check( "ASort: blok skraca tablicę, sortowanie przerwane", ASort( array, NIL, NIL, SortShrink, array ) == array && Same( array, ( int[] ){ 1 }, 1 ) );
   ItemRelease( array );

   ItemRelease( scalar );
   ItemRelease( search );
}

int main( void )
{
   char text[ 64 ];

   TestTypes();
   TestDates();
   TestArrayNew();
   TestGetSet();
   TestArraySize();
   TestArrayDel();
   TestArrayIns();
   TestArrayCopy();
   TestSelfCopy();
   TestAClone();
   TestXBaseArrays();
   TestArrayBlocks();

   Page();
   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}

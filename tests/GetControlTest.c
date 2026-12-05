/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: GetControlTest.c
 *
 */

// The checks of the Gets with a control: GetGet/GetSet of the CheckBox, ListBox, PushButton and
// RadioGroup, GetHitTest() of a Get with a control, the Gui functions without a control, and
// ReadModal() with GuiReader(): keys, Esc, valid, the accelerator letter of a control, a drop-down
// list and clicks. The keys come from GtSetKeyRead(), a click moves the mouse first. The controls
// draw on the screen while the checks run, so the results are kept and shown at the end.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"

#include <stdio.h>
#include <string.h>

#define PAGE_LINES  20
#define MAX_RESULTS 256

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

/* ---------------------------------------------------------------------------------------------
   The keys of ReadModal(): GtSetKeyRead() gives them one by one, then Esc; a step with a row
   moves the mouse there first
   --------------------------------------------------------------------------------------------- */

typedef struct
{
   int key;
   int row;
   int col;
} Step;

#define KEY( key )        { key, NIL, NIL }
#define CLICK( row, col ) { K_LBUTTONDOWN, row, col }
#define END               { 0, NIL, NIL }

static const Step *script;
static int         scriptPos;

static int ScriptKey( int value )
{
   const Step *step = &script[ scriptPos ];

   ( void )value;

   if( !step->key )
      return K_ESC;

   if( step->row != NIL )
      MSetPos( step->row, step->col );

   ++scriptPos;

   return step->key;
}

static void Script( const Step *steps )
{
   script = steps;
   scriptPos = 0;
   GtSetKeyRead( ScriptKey );
}

/* ---------------------------------------------------------------------------------------------
   The blocks
   --------------------------------------------------------------------------------------------- */

static int   pushCalls = 0;
static xBool validValue = F;
static xBool validOpen = F;

static void Pushed( PushButton *pushButton )
{
   ( void )pushButton;
   ++pushCalls;
}

// valid of a CheckBox Get: keeps the variable as valid sees it
static xBool KeepValue( Get *get )
{
   validValue = GetVarGetL( get );

   return T;
}

// valid of a ListBox Get: keeps if the drop-down list is still open
static xBool KeepOpen( Get *get )
{
   validOpen = ListBoxGetIsOpen( GetGetListBox( get ) );

   return T;
}

static char keyVar[ 16 ];

// The block of SetKey(): counts its calls in the cargo, keeps ReadVar() and takes the key
static xBool KeyTake( const char *readVar, void *cargo )
{
   ++*( int * )cargo;
   snprintf( keyVar, sizeof( keyVar ), "%s", readVar );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   The controls: a check box at 5, 10, a radio group in a box 6, 10 to 10, 30, a list box in a
   box 12, 40 to 16, 55, a push button at 18, 10
   --------------------------------------------------------------------------------------------- */

static CheckBox *NewCheckBox( void )
{
   const CheckBoxInstance instance = { .message = "Zaznacz, jeśli się zgadzasz" };

   return CheckBoxNew( 5, 10, "&Zgoda", &instance );
}

static RadioGroup *NewRadioGroup( void )
{
   const RadioGroupInstance instance = { .caption = "&Tytuł", .message = "Wybierz tytuł" };
   RadioGroup              *radioGroup = RadioGroupNew( 6, 10, 10, 30, &instance );

   RadioGroupAddItem( radioGroup, RadioButtoNew( 7, 12, "&Pan", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 8, 12, "P&ani", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 9, 12, "&Doktor", NULL ) );

   return radioGroup;
}

static ListBox *NewListBox( int dropDown )
{
   const ListBoxInstance instance = { .caption = "&Owoc", .message = "Wybierz owoc" };
   ListBox              *listBox = ListBoxNew( 12, 40, 16, 55, dropDown, &instance );

   ListBoxAddItem( listBox, "Jabłko", NULL );
   ListBoxAddItem( listBox, "Banan", NULL );
   ListBoxAddItem( listBox, "Wiśnia", NULL );

   return listBox;
}

static PushButton *NewPushButton( void )
{
   const PushButtonInstance instance = { .sBlock = Pushed };

   return PushButtonNew( 18, 10, "&Zapisz", &instance );
}

/* ---------------------------------------------------------------------------------------------
   The checks
   --------------------------------------------------------------------------------------------- */

static void TestSet( void )
{
   xBool     agree = F;
   double    title = 1;
   Get      *getL = GetNewL( 20, 0, &agree, "agree", NULL );
   Get      *getN = GetNewN( 21, 0, &title, "title", NULL );
   CheckBox *checkBox = NewCheckBox();
   CheckBox *other;
   ListBox  *listBox = NewListBox( F );

   Check( "bez kontrolki: GetGet... NULL",            !GetGetCheckBox( getL ) && !GetGetListBox( getL ) && !GetGetPushButton( getL ) && !GetGetRadioGroup( getL ) );
   Check( "SetCheckBox dla L",                        GetSetCheckBox( getL, checkBox ) && GetGetCheckBox( getL ) == checkBox );
   Check( "GetGetListBox dla Geta z CheckBoxem NULL", GetGetListBox( getL ) == NULL );
   Check( "SetListBox dla L: F",                      !GetSetListBox( getL, listBox ) && GetGetCheckBox( getL ) == checkBox );
   other = NewCheckBox();
   Check( "SetCheckBox dla N: F",                     !GetSetCheckBox( getN, other ) && !GetGetCheckBox( getN ) );
   CheckBoxFree( other );
   Check( "SetListBox dla N",                         GetSetListBox( getN, listBox ) && GetGetListBox( getN ) == listBox );
   Check( "SetRadioGroup zamienia ListBox",           GetSetRadioGroup( getN, NewRadioGroup() ) && !GetGetListBox( getN ) && GetGetRadioGroup( getN ) );
   Check( "SetRadioGroup NULL: bez kontrolki",        GetSetRadioGroup( getN, NULL ) && !GetGetRadioGroup( getN ) );
   Check( "SetPushButton zamienia CheckBox",          GetSetPushButton( getL, NewPushButton() ) && !GetGetCheckBox( getL ) && GetGetPushButton( getL ) );
   Check( "GetSet... dla NULL: F",                    !GetSetCheckBox( NULL, NULL ) && !GetSetListBox( NULL, NULL ) );
   Check( "GetGet... dla NULL: NULL",                 !GetGetCheckBox( NULL ) && !GetGetRadioGroup( NULL ) );
   GetFree( getL );
   GetFree( getN );
}

static void TestHitTest( void )
{
   xBool   agree = F;
   double  title = 1;
   double  fruit = 1;
   Get    *getL = GetNewL( 20, 0, &agree, "agree", NULL );
   Get    *getN = GetNewN( 21, 0, &title, "title", NULL );
   Get    *getList = GetNewN( 22, 0, &fruit, "fruit", NULL );

   GetSetCheckBox( getL, NewCheckBox() );
   GetSetRadioGroup( getN, NewRadioGroup() );
   GetSetListBox( getList, NewListBox( F ) );
   Check( "HitTest: Get w miejscu Geta HTNOWHERE",    GetHitTest( getL, 20, 0 ) == HTNOWHERE );
   Check( "HitTest: pole CheckBoxa HTCLIENT",         GetHitTest( getL, 5, 11 ) == HTCLIENT );
   Check( "HitTest: podpis CheckBoxa HTCAPTION",      GetHitTest( getL, 5, 15 ) == HTCAPTION );
   Check( "HitTest: drugi przycisk RadioGroup 2",     GetHitTest( getN, 8, 13 ) == 2 );
   Check( "HitTest: trzecia pozycja ListBoxa 3",      GetHitTest( getList, 15, 45 ) == 3 );
   GetFree( getL );
   GetFree( getN );
   GetFree( getList );
}

static void TestDisplay( void )
{
   xBool  agree = T;
   double title = 2;
   Get   *getL = GetNewL( 20, 0, &agree, "agree", NULL );
   Get   *getN = GetNewN( 21, 0, &title, "title", NULL );

   GetSetCheckBox( getL, NewCheckBox() );
   GetSetRadioGroup( getN, NewRadioGroup() );
   Check( "Display: CheckBox pokazuje zmienną T",     GetDisplay( getL ) && CheckBoxGetBuffer( GetGetCheckBox( getL ) ) );
   Check( "Display: RadioGroup pokazuje zmienną 2",   GetDisplay( getN ) && RadioGroupGetBuffer( GetGetRadioGroup( getN ) ) == 2 );
   RadioGroupSetFocus( GetGetRadioGroup( getN ) );
   RadioGroupSelect( GetGetRadioGroup( getN ), 3 );
   Check( "Display z fokusem: zostaje wybór 3",       GetDisplay( getN ) && RadioGroupGetBuffer( GetGetRadioGroup( getN ) ) == 3 && title == 2 );
   RadioGroupKillFocus( GetGetRadioGroup( getN ) );
   GetFree( getL );
   GetFree( getN );
}

static void TestGuiAlone( void )
{
   char  name[ 6 ] = "Ewa";
   xBool agree = F;
   Get  *getC = GetNewC( 20, 0, name, sizeof( name ), "name", NULL );
   Get  *getL = GetNewL( 21, 0, &agree, "agree", NULL );

   Check( "GuiPreValidate( NULL ) F",                 !GuiPreValidate( NULL ) );
   Check( "GuiPostValidate( NULL ) T",                GuiPostValidate( NULL ) );
   Check( "GuiApplyKey( NULL ) F",                    !GuiApplyKey( NULL, K_ENTER, NULL, 0, NULL, NIL, NIL, NIL, NULL ) );
   Check( "GuiPreValidate bez kontrolki: GE_NOEXIT",  GuiPreValidate( getC ) && GetGetExitState( getC ) == GE_NOEXIT );

   GetSetCheckBox( getL, NewCheckBox() );
   CheckBoxSelect( GetGetCheckBox( getL ), T );
   ReadUpdated( F );
   Check( "GuiPostValidate: stan CheckBoxa w zmiennej", GuiPostValidate( getL ) && agree == T && ReadUpdated( NIL ) );
   GetFree( getC );
   GetFree( getL );
}

static void TestRead( void )
{
   static const Step keysMain[] = { KEY( K_SPACE ), KEY( K_TAB ), KEY( K_DOWN ), KEY( K_TAB ), KEY( 'w' ), KEY( K_TAB ), KEY( K_ENTER ), END };
   static const Step keysEsc[] = { KEY( K_SPACE ), KEY( K_ESC ), END };
   static const Step keysAccel[] = { KEY( K_ALT_O ), KEY( K_UP ), KEY( K_PGDN ), END };
   static const Step keysClick[] = { CLICK( 9, 13 ), CLICK( 5, 11 ), KEY( K_PGDN ), END };
   char              name[ 6 ] = "Ewa";
   xBool             agree = F;
   double            title = 1;
   double            fruit = 1;
   Get              *getList[ 4 ];
   xBool             updated;

   getList[ 0 ] = GetNewL( 20, 0, &agree, "agree", NULL );
   getList[ 1 ] = GetNewN( 20, 10, &title, "title", NULL );
   getList[ 2 ] = GetNewN( 20, 20, &fruit, "fruit", NULL );
   getList[ 3 ] = GetNewC( 20, 30, name, sizeof( name ), "name", NULL );
   GetSetCheckBox( getList[ 0 ], NewCheckBox() );
   GetSetRadioGroup( getList[ 1 ], NewRadioGroup() );
   GetSetListBox( getList[ 2 ], NewListBox( F ) );
   for( int i = 0; i < 4; ++i )
      GetDisplay( getList[ i ] );

   Script( keysMain );
   updated = ReadModal( getList, 4, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "READ: Space zaznacza CheckBox",            agree == T );
   Check( "READ: Down w RadioGroup: 2",               title == 2 );
   Check( "READ: litera w ListBoxie: \"Wiśnia\" 3",   fruit == 3 );
   Check( "READ: wynik T",                            updated );
   Check( "READ: wybór zostaje w kontrolkach",        CheckBoxGetBuffer( GetGetCheckBox( getList[ 0 ] ) ) && RadioGroupGetBuffer( GetGetRadioGroup( getList[ 1 ] ) ) == 2 );

   Script( keysEsc );
   updated = ReadModal( getList, 4, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "Esc: zmienna bez zmian",                   agree == T && !updated );
   Check( "Esc: CheckBox znów pokazuje zmienną",      CheckBoxGetBuffer( GetGetCheckBox( getList[ 0 ] ) ) );

   Script( keysAccel );
   updated = ReadModal( getList, 4, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "Alt+O: litera z podpisu ListBoxa",         fruit == 2 && title == 2 && updated );

   Set( _SET_EVENTMASK, INKEY_ALL );
   Script( keysClick );
   updated = ReadModal( getList, 4, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "klik w Doktor: RadioGroup 3",              title == 3 );
   Check( "klik w pole CheckBoxa: odznaczony",        agree == F && updated );
   Set( _SET_EVENTMASK, INKEY_KEYBOARD );

   GtSetKeyRead( NULL );
   for( int i = 0; i < 4; ++i )
      GetFree( getList[ i ] );
}

static void TestReadOne( void )
{
   static const Step keysValid[] = { KEY( K_SPACE ), KEY( K_ENTER ), END };
   static const Step keysDrop[] = { KEY( K_SPACE ), KEY( K_DOWN ), KEY( K_ENTER ), END };
   static const Step keysPush[] = { KEY( K_ENTER ), KEY( K_ENTER ), KEY( K_PGDN ), END };
   static const Step keysSetKey[] = { KEY( K_SPACE ), KEY( K_ENTER ), END };
   int               takes = 0;
   const GetInstance keepValue = { .postBlock = KeepValue };
   const GetInstance keepOpen = { .postBlock = KeepOpen };
   xBool             agree = F;
   xBool             save = F;
   double            fruit = 1;
   Get              *get;

   get = GetNewL( 20, 0, &agree, "agree", &keepValue );
   GetSetCheckBox( get, NewCheckBox() );
   Script( keysValid );
   ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "valid widzi nową wartość CheckBoxa",       validValue == T && agree == T );
   GetFree( get );

   get = GetNewN( 20, 0, &fruit, "fruit", &keepOpen );
   GetSetListBox( get, NewListBox( T ) );
   Script( keysDrop );
   ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "lista rozwijana: Space otwiera",           validOpen );
   Check( "lista rozwijana: Down wybiera 2",          fruit == 2 );
   Check( "lista rozwijana: po READ zamknięta",       !ListBoxGetIsOpen( GetGetListBox( get ) ) );
   GetFree( get );

   get = GetNewL( 20, 0, &save, "save", NULL );
   GetSetPushButton( get, NewPushButton() );
   Script( keysPush );
   ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "PushButton: Enter wciska 2 razy",          pushCalls == 2 );
   Check( "PushButton: zmienna F",                    save == F );
   GetFree( get );

   agree = F;
   get = GetNewL( 20, 0, &agree, "agree", NULL );
   GetSetCheckBox( get, NewCheckBox() );
   SetKey( K_SPACE, KeyTake, &takes );
   Script( keysSetKey );
   ReadModal( &get, 1, 0, NULL, NIL, NIL, NIL, NULL );
   Check( "SetKey w Gecie z kontrolką: ReadVar()",    takes == 1 && strcmp( keyVar, "AGREE" ) == 0 );
   Check( "SetKey bierze Spację: CheckBox bez zmian", agree == F );
   SetKey( K_SPACE, NULL, NULL );
   GetFree( get );

   GtSetKeyRead( NULL );
}

int main( void )
{
   char text[ 64 ];

   SetColor( "W/N,N/W,,,W/B" );
   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   TestSet();
   TestHitTest();
   TestDisplay();
   TestGuiAlone();
   TestRead();
   TestReadOne();

   Scroll( NIL, NIL, NIL, NIL, 0, 0 );
   SetPos( 0, 0 );
   for( int i = 0; i < resultCount; ++i )
   {
      if( i > 0 && i % PAGE_LINES == 0 )
      {
         SetPos( MaxRow(), 0 );
         DispOut( "Naciśnij klawisz: następna strona", "N/W" );
         Inkey( 0, NIL );
         Scroll( NIL, NIL, NIL, NIL, 0, 0 );
         SetPos( 0, 0 );
      }

      QOut( results[ i ] );
   }

   snprintf( text, sizeof( text ), "%s: %d błędów", IIF( failures, "BŁĄD", "OK" ), failures );
   QOut( text );

   SetPos( MaxRow(), 0 );
   DispOut( "Naciśnij klawisz: koniec", "N/W" );
   Inkey( 0, NIL );

   return IIF( failures, 1, 0 );
}

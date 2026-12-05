/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: GetControl.c
 *
 */

// A form of a customer with READ: text Gets and Gets with controls, a check box, radio buttons
// in a row without a box, a drop-down list, a list box and two push buttons; messages on the last
// row. The keys: Tab and Shift+Tab move, Space checks the box, opens the list or pushes the button,
// Up and Down choose a radio button or an item, a letter of a radio button or of an item chooses
// it, Alt+letter of a caption goes to its Get, Enter pushes a button; the mouse works on every
// control. Zapisz or PgDn saves, Anuluj or Esc leaves.

#include "xdev-wtui.h"
#include "xdev-wtui-classes.h"
#include "xdev-wtui-inkey.h"
#include "xdev-wtui-set.h"

#include <stdio.h>

// The macros of this program, not of the library: #var gives the name of the variable, like
// @ row, col GET var in xBase; a text takes the size of its array
#define GET_C( row, col, var, instance ) GetNewC( row, col, var, sizeof( var ), #var, instance )
#define GET_L( row, col, var, instance ) GetNewL( row, col, &var, #var, instance )
#define GET_N( row, col, var, instance ) GetNewN( row, col, &var, #var, instance )

#define GETS 9

static const char *titles[] = { "Pan", "Pani", "Dr" };
static const char *countries[] = { "Polska", "Niemcy", "Czechy", "Słowacja", "Litwa", "Ukraina" };
static const char *languages[] = { "polski", "angielski", "niemiecki", "francuski", "hiszpański", "włoski" };

static xBool cancelled = F;

// Zapisz: ends the READ
static void OnSave( PushButton *pushButton )
{
   ( void )pushButton;
   ReadKill( T );
}

// Anuluj: ends the READ; the program shows "Anulowane"
static void OnCancel( PushButton *pushButton )
{
   ( void )pushButton;
   cancelled = T;
   ReadKill( T );
}

// The name of a position, from 1, of names; "-" for none
static const char *Name( const char *names[], int count, double position )
{
   return position >= 1 && position <= count ? names[ ( int )position - 1 ] : "-";
}

int main( void )
{
   char                     company[ 31 ] = "Kowalski i Syn";
   char                     contact[ 26 ] = "Jan Kowalski";
   char                     city[ 21 ] = "Kraków";
   xBool                    active = T;
   double                   title = 1;
   double                   country = 1;
   double                   language = 2;
   xBool                    save = F;
   xBool                    cancel = F;
   const GetInstance        companyInstance = { .caption = "&Firma:", .message = "Nazwa firmy, do 30 znaków" };
   const GetInstance        contactInstance = { .caption = "Ko&ntakt:", .message = "Osoba do kontaktu" };
   const GetInstance        cityInstance = { .caption = "&Miasto:", .message = "Miasto" };
   const CheckBoxInstance   activeInstance = { .message = "Spacja: klient aktywny lub nie" };
   const RadioGroupInstance titleInstance = { .coldBox = "", .hotBox = "", .message = "Strzałki albo litera: P, A, D" };
   const ListBoxInstance    countryInstance = { .caption = "&Kraj:", .message = "Spacja otwiera listę, strzałki wybierają" };
   const ListBoxInstance    languageInstance = { .caption = "&Język:", .message = "Strzałki albo pierwsza litera" };
   const PushButtonInstance saveInstance = { .sBlock = OnSave, .message = "Enter albo Spacja: zapisz" };
   const PushButtonInstance cancelInstance = { .sBlock = OnCancel, .message = "Enter albo Spacja: anuluj" };
   Get                     *getList[ GETS ];
   CheckBox                *checkBox;
   RadioGroup              *radioGroup;
   ListBox                 *listBox;
   xBool                    updated;

   GtSetTitle( "xDev-WTUI Gety z kontrolkami" );
   Set( _SET_EVENTMASK, INKEY_ALL );
   SetColor( "W/B,N/BG,,,N/W" );
   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   DevPos( 1, 2 );
   DevOut( "Klient: Tab dalej, Alt+litera, mysz; Zapisz lub PgDn zapisuje, Anuluj lub Esc wychodzi", NULL );

   getList[ 0 ] = GET_C( 4, 12, company, &companyInstance );

   getList[ 1 ] = GET_L( 4, 60, active, NULL );
   checkBox = CheckBoxNew( 4, 60, "&Aktywny", &activeInstance );
   GetSetCheckBox( getList[ 1 ], checkBox );

   getList[ 2 ] = GET_C( 6, 12, contact, &contactInstance );

   getList[ 3 ] = GET_N( 6, 50, title, NULL );
   radioGroup = RadioGroupNew( 6, 50, 6, 75, &titleInstance );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 6, 50, "&Pan", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 6, 59, "P&ani", NULL ) );
   RadioGroupAddItem( radioGroup, RadioButtoNew( 6, 69, "&Dr", NULL ) );
   GetSetRadioGroup( getList[ 3 ], radioGroup );

   getList[ 4 ] = GET_C( 8, 12, city, &cityInstance );

   getList[ 5 ] = GET_N( 8, 50, country, NULL );
   listBox = ListBoxNew( 8, 50, 15, 68, T, &countryInstance );
   ListBoxSetCapRow( listBox, 8 );
   ListBoxSetCapCol( listBox, 44 );
   for( int i = 0; i < 6; ++i )
      ListBoxAddItem( listBox, countries[ i ], NULL );

   GetSetListBox( getList[ 5 ], listBox );

   getList[ 6 ] = GET_N( 11, 12, language, NULL );
   listBox = ListBoxNew( 11, 12, 16, 30, F, &languageInstance );
   ListBoxSetCapRow( listBox, 11 );
   ListBoxSetCapCol( listBox, 5 );
   for( int i = 0; i < 6; ++i )
      ListBoxAddItem( listBox, languages[ i ], NULL );

   GetSetListBox( getList[ 6 ], listBox );

   getList[ 7 ] = GET_L( 18, 50, save, NULL );
   GetSetPushButton( getList[ 7 ], PushButtonNew( 18, 50, "&Zapisz", &saveInstance ) );

   getList[ 8 ] = GET_L( 18, 62, cancel, NULL );
   GetSetPushButton( getList[ 8 ], PushButtonNew( 18, 62, "Anu&luj", &cancelInstance ) );

   /* GetDisplay() draws the control of a Get with the value of its variable */
   for( int i = 0; i < GETS; ++i )
      GetDisplay( getList[ i ] );

   updated = ReadModal( getList, GETS, 0, NULL, MaxRow(), 0, MaxCol(), "N/W" );

   for( int i = 0; i < GETS; ++i )
      GetFree( getList[ i ] );

   Scroll( 0, 0, MaxRow(), MaxCol(), 0, 0 );
   DevPos( 1, 2 );
   if( cancelled || LastKey() == K_ESC )
      DevOut( "Anulowane", NULL );
   else
      DevOut( updated ? "Zapisane (Updated() = T):" : "Bez zmian (Updated() = F):", NULL );

   DevPos( 3, 4 );
   DevOut( "Firma:    ", NULL );
   DevOut( company, NULL );
   DevPos( 4, 4 );
   DevOut( "Aktywny:  ", NULL );
   DevOutPictL( active, "Y", NULL );
   DevPos( 5, 4 );
   DevOut( "Kontakt:  ", NULL );
   DevOut( Name( titles, 3, title ), NULL );
   DevOut( " ", NULL );
   DevOut( contact, NULL );
   DevPos( 6, 4 );
   DevOut( "Miasto:   ", NULL );
   DevOut( city, NULL );
   DevPos( 7, 4 );
   DevOut( "Kraj:     ", NULL );
   DevOut( Name( countries, 6, country ), NULL );
   DevPos( 8, 4 );
   DevOut( "Język:    ", NULL );
   DevOut( Name( languages, 6, language ), NULL );
   DevPos( 10, 2 );
   DevOut( "Naciśnij klawisz", NULL );
   Inkey( 0, NIL );

   return 0;
}

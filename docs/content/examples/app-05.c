/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: app-05.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * app-05.c.png
 * $DOCEND$
 */

// The framework, xdev-app.h: a browse of customers and, over it, the dialog "Customer Edit"
// with every kind of control: text fields with pictures, a check box, radio buttons, a spin, a
// memo in a box, push buttons, its own menus and a status bar. Enter or a double click opens
// the dialog; in it Tab and Enter move, F2 or "OK" saves, Esc or "Cancel" leaves, Alt+Backspace
// puts back the field being edited (GetUndo() of the library on the Get of the field).

#include "xdev-app.h"
#include "xdev-classes.h"
#include "xdev-inkey.h"

#include <stdio.h>
#include <string.h>

#define CUSTOMERS 20

typedef struct
{
   char  number[ 7 ];
   char  company[ 35 ];
   char  contact[ 35 ];
   char  address[ 35 ];
   char  city[ 25 ];
   char  state[ 11 ];
   char  zip[ 11 ];
   char  division[ 16 ];
   char  country[ 23 ];
   char  home[ 15 ];
   char  work[ 15 ];
   char  car[ 15 ];
   char  fax[ 15 ];
   char  discount[ 3 ];
   char  notes[ 512 ];
   int   terms;
   int   title; /* 1 Mr., 2 Ms., 3 Dr. */
   xBool active;
} Customer;

static Customer customers[ CUSTOMERS ];

/* The customer that the dialog edits */
static Customer edit;

static Control *browse;
static Control *notes;

/* ---------------------------------------------------------------------------------------------
   The data
   --------------------------------------------------------------------------------------------- */

// Make up the customers
static void CustomersFill( void )
{
   static const int   numbers[ CUSTOMERS ] = { 10629, 10817, 11048, 12106, 12911, 13365, 13697, 13813, 14713, 15612,
                                               17121, 17207, 19571, 19585, 21062, 21344, 21377, 21395, 21446, 22310 };
   static const char *first[]  = { "Expensive", "Custom", "Specialty", "Master", "General", "Cheap", "Strong", "Applied", "Fast", "Quiet" };
   static const char *second[] = { "Publishing Int'l., Inc.", "Design, Inc.",   "Homemakers, Inc.",
                                   "Cleaning, UnLtd.",        "Repair, UnLtd.", "Programming, UnLtd." };
   static const char *people[] = { "S.S. Innervy", "V.K. Young",     "L.E. Young", "P.T. Xavier",
                                   "U.G. Jenkins", "S.Z. Christian", "C.B. Engles" };
   static const char *cities[] = {
      "Overland", "Greenville", "Liberty", "Sweet Springs", "West Lake", "Uniontown", "Fairview", "Riverside"
   };
   static const char *states[] = { "Kansas", "Ohio", "Texas", "Georgia", "Oregon" };

   for( int i = 0; i < CUSTOMERS; ++i )
   {
      Customer *customer = &customers[ i ];

      snprintf( customer->number, sizeof( customer->number ), "%d", numbers[ i ] );
      snprintf( customer->company, sizeof( customer->company ), "%s %s", first[ ( i / 3 ) % 10 ], second[ i % 6 ] );
      snprintf( customer->contact, sizeof( customer->contact ), "%s", people[ i % 7 ] );
      snprintf( customer->address, sizeof( customer->address ), "%d Main Street", 100 + i * 17 );
      snprintf( customer->city, sizeof( customer->city ), "%s", cities[ i % 8 ] );
      snprintf( customer->state, sizeof( customer->state ), "%s", states[ i % 5 ] );
      snprintf( customer->zip, sizeof( customer->zip ), "%05d", 10000 + i * 3571 );
      snprintf( customer->division, sizeof( customer->division ), "%s", IIF( i % 2, "West", "East" ) );
      snprintf( customer->country, sizeof( customer->country ), "USA" );
      snprintf( customer->home, sizeof( customer->home ), "(555) %03d-%04d", 200 + i, 1000 + i * 321 );
      snprintf( customer->discount, sizeof( customer->discount ), "%d", i % 10 );
      snprintf( customer->notes, sizeof( customer->notes ), "Customer since 19%02d.\nPays on time.", 70 + i );
      customer->terms  = ( i % 4 ) * 30;
      customer->title  = 1 + i % 3;
      customer->active = i % 6 != 3;
   }
}

static int CustomerCount( Control *ctrl )
{
   UNUSED( ctrl );

   return CUSTOMERS;
}

static const char *CustomerCell( Control *ctrl, int row, int col )
{
   UNUSED( ctrl );
   if( col == 1 )
      return customers[ row ].company;

   if( col == 2 )
      return customers[ row ].city;

   return StrF( "%6s", customers[ row ].number );
}

// A customer that is not active is shown dimmed
static xBool CustomerDim( Control *ctrl, int row )
{
   UNUSED( ctrl );

   return !customers[ row ].active;
}

/* ---------------------------------------------------------------------------------------------
   The dialog "Customer Edit"
   --------------------------------------------------------------------------------------------- */

// "Undo": the function of the library on the Get under the field that has the focus
static void OnUndo( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   GetUndo( FieldGetGet( WindowGetFocus( AppWindow( app ) ) ) );
}

// The status bar tells what the check box and the radio buttons say
static void OnChange( App *app, Control *ctrl )
{
   static const char *titles[] = { "", "Mr.", "Ms.", "Dr." };

   UNUSED( ctrl );
   WindowSetStatus( AppWindow( app ), StrF( "%s %s, %s", titles[ edit.title ], edit.contact, IIF( edit.active, "active", "not active" ) ) );
}

static APP( CustomerDialog ) FRAME( 2, 14, 23, 77 ) TITLE( "Customer Edit" ) STATUS( "F2 saves, Esc leaves, Tab and Enter move" )

   MENU( "Record", K_ALT_R ) MENU_ITEM( "Save", K_F2, CLOSE( 1 ) ) MENU_ITEM( "Cancel", 0, CLOSE( 0 ) ) END_MENU

   MENU( "Edit", K_ALT_E ) MENU_ITEM( "Undo", K_ALT_BS, ACTION( OnUndo ) ) MENU_LINE MENU_ITEM( "Cut", AK_SH_DEL, OPTS(.disabled = T ) )
      MENU_ITEM( "Copy", K_CTRL_INS, OPTS(.disabled = T ) ) MENU_ITEM( "Paste", AK_SH_INS, OPTS(.disabled = T ) )
         MENU_ITEM( "Delete", K_DEL, OPTS(.disabled = T ) ) END_MENU

   SAY( 0, 1, "Customer #:" ) FIELD( 0, 13, edit.number, sizeof edit.number, "999999" )
      CHECK( 0, 48, "Active", K_ALT_A, edit.active, OPTS(.change = OnChange ) )

         SAY( 1, 1, "Company:" ) FIELD( 2, 1, edit.company, sizeof edit.company, NULL ) SAY( 1, 37, "Division:" )
            FIELD( 2, 37, edit.division, sizeof edit.division, NULL )

               SAY( 3, 1, "Contact:" ) FIELD( 4, 1, edit.contact, sizeof edit.contact, NULL )
                  RADIO( 4, 37, "Mr.", 0, edit.title, 1, OPTS(.change = OnChange ) )
                     RADIO( 4, 44, "Ms.", 0, edit.title, 2, OPTS(.change = OnChange ) )
                        RADIO( 4, 51, "Dr.", 0, edit.title, 3, OPTS(.change = OnChange ) )

                           SAY( 5, 1, "Address:" ) FIELD( 6, 1, edit.address, sizeof edit.address, NULL )
                              FIELD( 7, 1, edit.city, sizeof edit.city, NULL ) SAY( 7, 25, "," )
                                 FIELD( 7, 27, edit.state, sizeof edit.state, NULL ) FIELD( 7, 38, edit.zip, sizeof edit.zip, NULL )
                                    SAY( 5, 37, "Country:" ) FIELD( 6, 37, edit.country, sizeof edit.country, NULL )

                                       SAY( 8, 1, "Phones:" ) SAY( 9, 1, " Home:" )
                                          FIELD( 9, 8, edit.home, sizeof edit.home, "(999) 999-9999" ) SAY( 10, 1, " Work:" )
                                             FIELD( 10, 8, edit.work, sizeof edit.work, "(999) 999-9999" ) SAY( 11, 1, "  Car:" )
                                                FIELD( 11, 8, edit.car, sizeof edit.car, "(999) 999-9999" ) SAY( 12, 1, "  FAX:" )
                                                   FIELD( 12, 8, edit.fax, sizeof edit.fax, "(999) 999-9999" ) SAY( 13, 3, "   Terms:" )
                                                      SPIN( 13, 13, edit.terms, 0, 90, NULL ) SAY( 14, 3, "Discount:" )
                                                         FIELD( 14, 13, edit.discount, sizeof edit.discount, "99" )

                                                            SAY( 8, 24, "Notes:" ) MEMO( 9, 24, 6, 26, edit.notes, OPTS(.frame = T ) )
                                                               NAME( notes )

                                                                  BUTTON( 10, 52, "  OK  ", K_F2, CLOSE( 1 ) )
                                                                     BUTTON( 13, 52, "Cancel", 0, CLOSE( 0 ) ) END_APP

   /* ---------------------------------------------------------------------------------------------
   The actions of the main window
   --------------------------------------------------------------------------------------------- */

   // Edit a copy of the customer of the cursor in the dialog and keep it when the dialog says so.
   // AppRun() and AppFree(), not AppExec(): the notes are read from the memo before it is released
   static void OnEdit( App *app, Control *ctrl )
{
   Customer *customer = &customers[ BrowseGetRow( browse ) ];
   App      *dialog;

   UNUSED( app );
   UNUSED( ctrl );
   edit   = *customer;
   dialog = CustomerDialog();
   if( AppRun( dialog ) )
   {
      snprintf( edit.notes, sizeof( edit.notes ), "%s", MemoGetText( notes ) );
      *customer = edit;
   }

   AppFree( dialog );
}

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

static APP( Customers ) TITLE( "Customers" ) SCROLLBARS( T, T )

   MENU( "File", K_ALT_F ) MENU_ITEM( "Exit", K_ALT_F4, CLOSE( 0 ) ) END_MENU

   MENU( "Record", K_ALT_R ) MENU_ITEM( "Edit...", K_ENTER, ACTION( OnEdit ) ) END_MENU

   BROWSE( 0, 0, 0, 0, CustomerCount, CustomerCell, OPTS(.action = OnEdit ) ) COLUMN( "Cust #", 6 ) COLUMN( "Company", 38 )
      COLUMN( "City", 26 ) NAME( browse ) BrowseSetDimBlock( browse, CustomerDim );
END_APP

int main( void )
{
   CustomersFill();
   GtSetTitle( "xDev-WTUI app-05" );
   AppExec( Customers() );

   return 0;
}

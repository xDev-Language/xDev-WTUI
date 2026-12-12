/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: app-01.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * app-01.c.png
 * $DOCEND$
 */

// The framework, xdev-app.h: one window "Customers" with a title bar, a menu bar, a browse and
// scroll bars. Alt+F and Alt+R or F10 open the menus; Enter or a double click edits the
// customer in a dialog, Ins adds one, Del deletes the customer (it is shown dimmed and "Recall"
// brings it back); Alt+F4 ends.

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

#define CUSTOMERS 64

typedef struct
{
   char  state[ 27 ];
   char  contact[ 31 ];
   xBool deleted;
} Customer;

static Customer customers[ CUSTOMERS ] = {
   { "Alabama",      "S.S. Innervy",   F },
   { "Alaska",       "V.K. Young",     F },
   { "Arizona",      "L.E. Young",     F },
   { "Georgia",      "P.T. Xavier",    T },
   { "Mississippi",  "U.G. Jenkins",   F },
   { "Mississippi",  "S.Z. Christian", F },
   { "Texas",        "C.B. Engles",    F },
   { "Delaware",     "Q.V. Holt",      F },
   { "Vermont",      "X.G. Appleby",   F },
   { "Nebraska",     "C.M. Appleby",   F },
   { "Alabama",      "N.P. Kleese",    F },
   { "North Dakota", "I.I. Quesa",     F },
   { "Hawaii",       "D.G. Engles",    F },
   { "North Dakota", "T.O. Masterson", F },
   { "Arkansas",     "Z.I. Kleese",    F },
   { "Oregon",       "A.S. Christian", F },
   { "Wyoming",      "I.I. Dolson",    F },
   { "New Jersey",   "A.Z. Innervy",   F },
   { "Colorado",     "P.R. Xavier",    F },
   { "Montana",      "B.B. Holt",      F },
   { "Kansas",       "E.W. Quesa",     F },
   { "Ohio",         "M.A. Jenkins",   F },
   { "Utah",         "R.D. Masterson", F },
   { "Maine",        "K.L. Dolson",    F },
   { "Idaho",        "G.H. Young",     F },
   { "Nevada",       "O.P. Engles",    F },
   { "Iowa",         "W.T. Kleese",    F },
   { "Florida",      "J.J. Appleby",   F }
};

static int customerCount = 28;

/* The controls that the actions use */
static Control *browse;
static Control *deleteItem;
static Control *recallItem;

/* The texts that the dialog edits */
static char editState[ 27 ];
static char editContact[ 31 ];

/* ---------------------------------------------------------------------------------------------
   The data of the browse
   --------------------------------------------------------------------------------------------- */

static int CustomerCount( Control *ctrl )
{
   UNUSED( ctrl );

   return customerCount;
}

static const char *CustomerCell( Control *ctrl, int row, int col )
{
   UNUSED( ctrl );

   return IIF( col == 0, customers[ row ].state, customers[ row ].contact );
}

static xBool CustomerDim( Control *ctrl, int row )
{
   UNUSED( ctrl );

   return customers[ row ].deleted;
}

// "Delete" works on a customer that is not deleted, "Recall" on a deleted one
static void MenuSync( void )
{
   xBool any     = customerCount > 0;
   xBool deleted = any && customers[ BrowseGetRow( browse ) ].deleted;

   ControlSetEnabled( deleteItem, any && !deleted );
   ControlSetEnabled( recallItem, deleted );
}

/* ---------------------------------------------------------------------------------------------
   The dialog of one customer
   --------------------------------------------------------------------------------------------- */

static APP( CustomerDialog ) FRAME( 8, 17, 17, 62 ) STATUS( "F2 saves, Esc leaves" ) SAY( 1, 2, "State:" )
   FIELD( 1, 12, editState, sizeof editState, NULL ) SAY( 3, 2, "Contact:" ) FIELD( 3, 12, editContact, sizeof editContact, NULL )
      BUTTON( 5, 12, "OK", K_F2, CLOSE( 1 ) ) BUTTON( 5, 22, "Cancel", 0, CLOSE( 0 ) ) END_APP

   // Edit the customer in the dialog; T: the dialog was left with OK
   static xBool CustomerEdit( Customer *customer, const char *title )
{
   App *dialog = CustomerDialog();
   int  result;

   snprintf( editState, sizeof( editState ), "%s", customer->state );
   snprintf( editContact, sizeof( editContact ), "%s", customer->contact );
   WindowSetTitle( AppWindow( dialog ), title );
   result = AppExec( dialog );
   if( result )
   {
      snprintf( customer->state, sizeof( customer->state ), "%s", editState );
      snprintf( customer->contact, sizeof( customer->contact ), "%s", editContact );
   }

   return result != 0;
}

/* ---------------------------------------------------------------------------------------------
   The actions of the menus and of the browse
   --------------------------------------------------------------------------------------------- */

static void OnEdit( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   if( customerCount )
      CustomerEdit( &customers[ BrowseGetRow( browse ) ], "Customer Edit" );
}

static void OnAdd( App *app, Control *ctrl )
{
   Customer customer = { "", "", F };

   UNUSED( app );
   UNUSED( ctrl );
   if( customerCount < CUSTOMERS && CustomerEdit( &customer, "Customer Add" ) )
   {
      customers[ customerCount++ ] = customer;
      BrowseSetRow( browse, customerCount - 1 );
      MenuSync();
   }
}

static void OnDelete( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   customers[ BrowseGetRow( browse ) ].deleted = T;
   MenuSync();
}

static void OnRecall( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   customers[ BrowseGetRow( browse ) ].deleted = F;
   MenuSync();
}

// The cursor of the browse came to another customer
static void OnRow( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   MenuSync();
}

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

static APP( Customers ) TITLE( "Customers" ) SCROLLBARS( T, T )

   MENU( "File", K_ALT_F ) MENU_ITEM( "Exit", K_ALT_F4, CLOSE( 0 ) ) END_MENU

   MENU( "Record", K_ALT_R ) MENU_ITEM( "Edit...", K_ENTER, ACTION( OnEdit ) ) MENU_ITEM( "Add...", K_INS, ACTION( OnAdd ) ) MENU_LINE
   MENU_ITEM( "Delete", K_DEL, ACTION( OnDelete ) ) NAME( deleteItem ) MENU_ITEM( "Recall", 0, ACTION( OnRecall ) )
      NAME( recallItem ) END_MENU

   BROWSE( 0, 0, 0, 0, CustomerCount, CustomerCell, OPTS(.action = OnEdit, .change = OnRow ) ) COLUMN( "State", 26 ) COLUMN( "Contact", 47 )
      NAME( browse )

         BrowseSetDimBlock( browse, CustomerDim );
MenuSync();
END_APP

int main( void )
{
   GtSetTitle( "xDev-WTUI app-01" );
   AppExec( Customers() );

   return 0;
}

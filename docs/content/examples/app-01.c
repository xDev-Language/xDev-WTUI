/*
 * $DOC$
 * $DESCRIPTION$
 * One window named Customers with a title bar, a menu bar, a browse and scroll bars. Enter or a double click edits the customer in a dialog. Ins adds a customer. Del marks a customer as deleted, which shows it dimmed, and Recall in the Record menu brings it back.
 *
 * Alt+F, Alt+R or F10 open the menus. Alt+F4 ends the program.
 *
 * $IMAGE$
 * app-01.c.png
 *
 * $DOCEND$
 */

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

enum
{
   CUSTOMERS = 64
};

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

static Control *browse;
static Control *deleteItem;
static Control *recallItem;

static char editState[ 27 ];
static char editContact[ 31 ];

static int CustomerCount( Control *ctrl )
{
   ( void )ctrl;

   return customerCount;
}

static const char *CustomerCell( Control *ctrl, int row, int col )
{
   ( void )ctrl;

   if( col == 0 )
      return customers[ row ].state;

   return customers[ row ].contact;
}

static xBool CustomerDim( Control *ctrl, int row )
{
   ( void )ctrl;

   return customers[ row ].deleted;
}

static void MenuSync( void )
{
   xBool any     = customerCount > 0;
   xBool deleted = any && customers[ BrowseGetRow( browse ) ].deleted;

   ControlSetEnabled( deleteItem, any && !deleted );
   ControlSetEnabled( recallItem, deleted );
}

static App *CustomerDialog( void )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   ControlOpts ok     = { 0 };
   ControlOpts cancel = { 0 };

   ok.close      = T;
   ok.result     = 1;
   cancel.close  = T;
   cancel.result = 0;

   WindowSetFrame( window, 8, 17, 17, 62 );
   WindowSetStatus( window, "F2 saves, Esc leaves" );

   WindowAdd( window, LabelNew( 1, 2, "State:", NULL ) );
   WindowAdd( window, FieldNew( 1, 12, editState, ( int )sizeof( editState ), NULL, NULL ) );
   WindowAdd( window, LabelNew( 3, 2, "Contact:", NULL ) );
   WindowAdd( window, FieldNew( 3, 12, editContact, ( int )sizeof( editContact ), NULL, NULL ) );
   WindowAdd( window, ButtonNew( 5, 12, "OK", K_F2, &ok ) );
   WindowAdd( window, ButtonNew( 5, 22, "Cancel", 0, &cancel ) );

   return app;
}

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

static void OnEdit( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   if( customerCount )
      CustomerEdit( &customers[ BrowseGetRow( browse ) ], "Customer Edit" );
}

static void OnAdd( App *app, Control *ctrl )
{
   Customer customer = { "", "", F };

   ( void )app;
   ( void )ctrl;

   if( customerCount < CUSTOMERS && CustomerEdit( &customer, "Customer Add" ) )
   {
      customers[ customerCount++ ] = customer;
      BrowseSetRow( browse, customerCount - 1 );
      MenuSync();
   }
}

static void OnDelete( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   customers[ BrowseGetRow( browse ) ].deleted = T;
   MenuSync();
}

static void OnRecall( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   customers[ BrowseGetRow( browse ) ].deleted = F;
   MenuSync();
}

static void OnRow( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   MenuSync();
}

static App *Customers( void )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   Menu       *menu;
   ControlOpts exitOpts   = { 0 };
   ControlOpts editOpts   = { 0 };
   ControlOpts addOpts    = { 0 };
   ControlOpts deleteOpts = { 0 };
   ControlOpts recallOpts = { 0 };
   ControlOpts browseOpts = { 0 };

   exitOpts.close    = T;
   editOpts.action   = OnEdit;
   addOpts.action    = OnAdd;
   deleteOpts.action = OnDelete;
   recallOpts.action = OnRecall;
   browseOpts.action = OnEdit;
   browseOpts.change = OnRow;

   WindowSetTitle( window, "Customers" );
   WindowSetScroll( window, T, T );

   menu = WindowAddMenu( window, MenuNew( "File", K_ALT_F, NULL ) );
   MenuAdd( menu, "Exit", K_ALT_F4, &exitOpts );

   menu = WindowAddMenu( window, MenuNew( "Record", K_ALT_R, NULL ) );
   MenuAdd( menu, "Edit...", K_ENTER, &editOpts );
   MenuAdd( menu, "Add...", K_INS, &addOpts );
   MenuAddLine( menu );
   deleteItem = MenuAdd( menu, "Delete", K_DEL, &deleteOpts );
   recallItem = MenuAdd( menu, "Recall", 0, &recallOpts );

   browse = WindowAdd( window, BrowseNew( 0, 0, 0, 0, CustomerCount, CustomerCell, &browseOpts ) );
   BrowseAddColumn( browse, "State", 26 );
   BrowseAddColumn( browse, "Contact", 47 );
   BrowseSetDimBlock( browse, CustomerDim );

   MenuSync();

   return app;
}

int main( void )
{
   GtSetTitle( "xDev-WTUI app-01" );
   AppExec( Customers() );

   return 0;
}

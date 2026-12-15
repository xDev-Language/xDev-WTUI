/*
 * $DOC$
 * $DESCRIPTION$
 * A browse of customers and over it the dialog Customer Edit with every kind of control. It has text fields with pictures, a check box, radio buttons, a spin, a memo in a box, push buttons, its own menus and a status bar.
 *
 * Enter or a double click opens the dialog. Tab and Enter move between the fields, F2 or OK saves, and Esc or Cancel leaves without saving. Alt+Backspace restores the field being edited with `GetUndo()`.
 *
 * $IMAGE$
 * app-05.c.png
 *
 * $DOCEND$
 */

#include "xdev-app.h"
#include "xdev-classes.h"
#include "xdev-inkey.h"

#include <stdio.h>
#include <string.h>

enum
{
   CUSTOMERS = 20
};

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
   int   title;
   xBool active;
} Customer;

static Customer customers[ CUSTOMERS ];

static Customer edit;

static Control *browse;
static Control *notes;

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
      snprintf( customer->division, sizeof( customer->division ), "%s", i % 2 ? "West" : "East" );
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
   ( void )ctrl;

   return CUSTOMERS;
}

static const char *CustomerCell( Control *ctrl, int row, int col )
{
   ( void )ctrl;

   if( col == 1 )
      return customers[ row ].company;

   if( col == 2 )
      return customers[ row ].city;

   return StrF( "%6s", customers[ row ].number );
}

static xBool CustomerDim( Control *ctrl, int row )
{
   ( void )ctrl;

   return !customers[ row ].active;
}

static void OnUndo( App *app, Control *ctrl )
{
   ( void )ctrl;

   GetUndo( FieldGetGet( WindowGetFocus( AppWindow( app ) ) ) );
}

static void OnChange( App *app, Control *ctrl )
{
   static const char *titles[] = { "", "Mr.", "Ms.", "Dr." };

   ( void )ctrl;

   WindowSetStatus( AppWindow( app ), StrF( "%s %s, %s", titles[ edit.title ], edit.contact, edit.active ? "active" : "not active" ) );
}

static void DialogField( Window *window, int row, int col, char *buffer, int size, const char *picture )
{
   WindowAdd( window, FieldNew( row, col, buffer, size, picture, NULL ) );
}

static void DialogLabel( Window *window, int row, int col, const char *text )
{
   WindowAdd( window, LabelNew( row, col, text, NULL ) );
}

static App *CustomerDialog( void )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   Menu       *menu;
   ControlOpts save     = { 0 };
   ControlOpts cancel   = { 0 };
   ControlOpts undo     = { 0 };
   ControlOpts disabled = { 0 };
   ControlOpts change   = { 0 };
   ControlOpts frame    = { 0 };

   save.close        = T;
   save.result       = 1;
   cancel.close      = T;
   cancel.result     = 0;
   undo.action       = OnUndo;
   disabled.disabled = T;
   change.change     = OnChange;
   frame.frame       = T;

   WindowSetFrame( window, 2, 14, 23, 77 );
   WindowSetTitle( window, "Customer Edit" );
   WindowSetStatus( window, "F2 saves, Esc leaves, Tab and Enter move" );

   menu = WindowAddMenu( window, MenuNew( "Record", K_ALT_R, NULL ) );
   MenuAdd( menu, "Save", K_F2, &save );
   MenuAdd( menu, "Cancel", 0, &cancel );

   menu = WindowAddMenu( window, MenuNew( "Edit", K_ALT_E, NULL ) );
   MenuAdd( menu, "Undo", K_ALT_BS, &undo );
   MenuAddLine( menu );
   MenuAdd( menu, "Cut", AK_SH_DEL, &disabled );
   MenuAdd( menu, "Copy", K_CTRL_INS, &disabled );
   MenuAdd( menu, "Paste", AK_SH_INS, &disabled );
   MenuAdd( menu, "Delete", K_DEL, &disabled );

   DialogLabel( window, 0, 1, "Customer #:" );
   DialogField( window, 0, 13, edit.number, ( int )sizeof( edit.number ), "999999" );
   WindowAdd( window, CheckNew( 0, 48, "Active", K_ALT_A, &edit.active, &change ) );

   DialogLabel( window, 1, 1, "Company:" );
   DialogField( window, 2, 1, edit.company, ( int )sizeof( edit.company ), NULL );
   DialogLabel( window, 1, 37, "Division:" );
   DialogField( window, 2, 37, edit.division, ( int )sizeof( edit.division ), NULL );

   DialogLabel( window, 3, 1, "Contact:" );
   DialogField( window, 4, 1, edit.contact, ( int )sizeof( edit.contact ), NULL );
   WindowAdd( window, RadioNew( 4, 37, "Mr.", 0, &edit.title, 1, &change ) );
   WindowAdd( window, RadioNew( 4, 44, "Ms.", 0, &edit.title, 2, &change ) );
   WindowAdd( window, RadioNew( 4, 51, "Dr.", 0, &edit.title, 3, &change ) );

   DialogLabel( window, 5, 1, "Address:" );
   DialogField( window, 6, 1, edit.address, ( int )sizeof( edit.address ), NULL );
   DialogField( window, 7, 1, edit.city, ( int )sizeof( edit.city ), NULL );
   DialogLabel( window, 7, 25, "," );
   DialogField( window, 7, 27, edit.state, ( int )sizeof( edit.state ), NULL );
   DialogField( window, 7, 38, edit.zip, ( int )sizeof( edit.zip ), NULL );
   DialogLabel( window, 5, 37, "Country:" );
   DialogField( window, 6, 37, edit.country, ( int )sizeof( edit.country ), NULL );

   DialogLabel( window, 8, 1, "Phones:" );
   DialogLabel( window, 9, 1, " Home:" );
   DialogField( window, 9, 8, edit.home, ( int )sizeof( edit.home ), "(999) 999-9999" );
   DialogLabel( window, 10, 1, " Work:" );
   DialogField( window, 10, 8, edit.work, ( int )sizeof( edit.work ), "(999) 999-9999" );
   DialogLabel( window, 11, 1, "  Car:" );
   DialogField( window, 11, 8, edit.car, ( int )sizeof( edit.car ), "(999) 999-9999" );
   DialogLabel( window, 12, 1, "  FAX:" );
   DialogField( window, 12, 8, edit.fax, ( int )sizeof( edit.fax ), "(999) 999-9999" );
   DialogLabel( window, 13, 3, "   Terms:" );
   WindowAdd( window, SpinNew( 13, 13, &edit.terms, 0, 90, NULL ) );
   DialogLabel( window, 14, 3, "Discount:" );
   DialogField( window, 14, 13, edit.discount, ( int )sizeof( edit.discount ), "99" );

   DialogLabel( window, 8, 24, "Notes:" );
   notes = WindowAdd( window, MemoNew( 9, 24, 6, 26, edit.notes, &frame ) );

   WindowAdd( window, ButtonNew( 10, 52, "  OK  ", K_F2, &save ) );
   WindowAdd( window, ButtonNew( 13, 52, "Cancel", 0, &cancel ) );

   return app;
}

static void OnEdit( App *app, Control *ctrl )
{
   Customer *customer = &customers[ BrowseGetRow( browse ) ];
   App      *dialog;

   ( void )app;
   ( void )ctrl;

   edit   = *customer;
   dialog = CustomerDialog();
   if( AppRun( dialog ) )
   {
      snprintf( edit.notes, sizeof( edit.notes ), "%s", MemoGetText( notes ) );
      *customer = edit;
   }

   AppFree( dialog );
}

static App *Customers( void )
{
   App        *app    = AppNew();
   Window     *window = AppWindow( app );
   Menu       *menu;
   ControlOpts exitOpts = { 0 };
   ControlOpts editOpts = { 0 };

   exitOpts.close  = T;
   editOpts.action = OnEdit;

   WindowSetTitle( window, "Customers" );
   WindowSetScroll( window, T, T );

   menu = WindowAddMenu( window, MenuNew( "File", K_ALT_F, NULL ) );
   MenuAdd( menu, "Exit", K_ALT_F4, &exitOpts );

   menu = WindowAddMenu( window, MenuNew( "Record", K_ALT_R, NULL ) );
   MenuAdd( menu, "Edit...", K_ENTER, &editOpts );

   browse = WindowAdd( window, BrowseNew( 0, 0, 0, 0, CustomerCount, CustomerCell, &editOpts ) );
   BrowseAddColumn( browse, "Cust #", 6 );
   BrowseAddColumn( browse, "Company", 38 );
   BrowseAddColumn( browse, "City", 26 );
   BrowseSetDimBlock( browse, CustomerDim );

   return app;
}

int main( void )
{
   CustomersFill();
   GtSetTitle( "xDev-WTUI app-05" );
   AppExec( Customers() );

   return 0;
}

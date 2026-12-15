/*
 * $DOC$
 * $DESCRIPTION$
 * Three windows on one screen. Customers at the top is the main window. Invoices and Payments under it show the rows of the customer at the cursor and change with it.
 *
 * Ctrl+F6, F6 or a click goes to another window. Alt+Q or Esc ends the program.
 *
 * $IMAGE$
 * app-02.c.png
 *
 * $DOCEND$
 */

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

enum
{
   CUSTOMERS = 20,
   DETAILS   = CUSTOMERS * 4
};

typedef struct
{
   int         number;
   const char *company;
   const char *city;
   xBool       inactive;
} Customer;

typedef struct
{
   int    customer;
   int    number;
   char   date[ 9 ];
   double amount;
} Detail;

static const Customer customers[ CUSTOMERS ] = {
   { 10629, "Expensive Publishing Int'l., Inc.", "Overland",      F },
   { 10817, "Expensive Design, Inc.",            "Greenville",    F },
   { 11048, "Expensive Homemakers, Inc.",        "Liberty",       F },
   { 12106, "Custom Cleaning, UnLtd.",           "Sweet Springs", T },
   { 12911, "Custom Repair, UnLtd.",             "West Lake",     F },
   { 13365, "Specialty Programming, UnLtd.",     "Uniontown",     F },
   { 13697, "Specialty Hardware, Inc.",          "Fairview",      F },
   { 13813, "Master Builders, Ltd.",             "Riverside",     F },
   { 14713, "General Supplies, Inc.",            "Georgetown",    F },
   { 15612, "Cheap Publishing, UnLtd.",          "Salem",         F },
   { 17121, "Strong Coffee Company",             "Madison",       F },
   { 17207, "General Design, Ltd.",              "Clinton",       T },
   { 19571, "Custom Homemakers, Inc.",           "Arlington",     F },
   { 19585, "Cheap Repair Int'l.",               "Ashland",       F },
   { 21062, "Expensive Hardware, UnLtd.",        "Springfield",   F },
   { 21344, "Applied Programming, Inc.",         "Franklin",      F },
   { 21377, "Fast Cleaning, Ltd.",               "Dover",         F },
   { 21395, "Applied Supplies, UnLtd.",          "Oxford",        F },
   { 21446, "General Builders, Inc.",            "Kingston",      F },
   { 22310, "Quiet Publishing, Ltd.",            "Milton",        F }
};

static Detail invoices[ DETAILS ];
static Detail payments[ DETAILS ];
static int    invoiceCount = 0;
static int    paymentCount = 0;
static int    invoiceShown[ DETAILS ];
static int    paymentShown[ DETAILS ];
static int    invoiceShownCount = 0;
static int    paymentShownCount = 0;

static Control *customerBrowse;
static Control *invoiceBrowse;
static Control *paymentBrowse;

static void DetailsFill( void )
{
   for( int i = 0; i < CUSTOMERS; ++i )
   {
      for( int k = 0; k <= i % 3; ++k )
      {
         Detail *invoice = &invoices[ invoiceCount++ ];

         invoice->customer = customers[ i ].number;
         invoice->number   = 47087 + i * 37 + k * 211;
         invoice->amount   = 7974.00 - i * 311.5 + k * 1250.25;
      }

      for( int k = 0; k <= i % 2; ++k )
      {
         Detail *payment = &payments[ paymentCount++ ];

         payment->customer = customers[ i ].number;
         snprintf( payment->date, sizeof( payment->date ), "%02d/%02d/91", 1 + ( i + k * 3 ) % 12, 2 + ( i * 5 + k * 11 ) % 27 );
         payment->amount = 8823.00 - i * 287.25 + k * 640.5;
      }
   }
}

static void DetailsChoose( void )
{
   int customer = customers[ BrowseGetRow( customerBrowse ) ].number;

   invoiceShownCount = 0;
   paymentShownCount = 0;
   for( int i = 0; i < invoiceCount; ++i )
   {
      if( invoices[ i ].customer == customer )
         invoiceShown[ invoiceShownCount++ ] = i;
   }

   for( int i = 0; i < paymentCount; ++i )
   {
      if( payments[ i ].customer == customer )
         paymentShown[ paymentShownCount++ ] = i;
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

   return StrF( "%6d", customers[ row ].number );
}

static xBool CustomerDim( Control *ctrl, int row )
{
   ( void )ctrl;

   return customers[ row ].inactive;
}

static int InvoiceCount( Control *ctrl )
{
   ( void )ctrl;

   return invoiceShownCount;
}

static int PaymentCount( Control *ctrl )
{
   ( void )ctrl;

   return paymentShownCount;
}

static const char *DetailCell( Control *ctrl, int row, int col )
{
   xBool         invoice = ctrl == invoiceBrowse;
   const Detail *detail;

   if( invoice )
      detail = &invoices[ invoiceShown[ row ] ];
   else
      detail = &payments[ paymentShown[ row ] ];

   if( col == 0 )
      return StrF( "%6d", detail->customer );

   if( col == 2 )
      return StrF( "%10.2f", detail->amount );

   if( invoice )
      return StrF( "%9d", detail->number );

   return detail->date;
}

static void OnCustomer( App *app, Control *ctrl )
{
   ( void )app;
   ( void )ctrl;

   DetailsChoose();
   BrowseSetRow( invoiceBrowse, 0 );
   BrowseSetRow( paymentBrowse, 0 );
}

static xBool OnKey( App *app, int key )
{
   return key == K_F6 && AppNextWindow( app );
}

static App *Customers( void )
{
   App        *app            = AppNew();
   Window     *customerWindow = AppWindow( app );
   Window     *invoiceWindow;
   Window     *paymentWindow;
   ControlOpts quitOpts     = { 0 };
   ControlOpts customerOpts = { 0 };

   quitOpts.close      = T;
   customerOpts.change = OnCustomer;

   WindowSetFrame( customerWindow, 0, 0, 11, 79 );
   WindowSetBorder( customerWindow, F );
   WindowSetTitle( customerWindow, "Customers" );
   WindowSetScroll( customerWindow, T, T );
   AppOnKey( app, OnKey );

   WindowAddMenu( customerWindow, MenuNew( "Quit!", K_ALT_Q, &quitOpts ) );

   customerBrowse = WindowAdd( customerWindow, BrowseNew( 0, 0, 0, 0, CustomerCount, CustomerCell, &customerOpts ) );
   BrowseAddColumn( customerBrowse, "Cust #", 6 );
   BrowseAddColumn( customerBrowse, "Company", 38 );
   BrowseAddColumn( customerBrowse, "City", 26 );
   BrowseSetDimBlock( customerBrowse, CustomerDim );

   invoiceWindow = WindowNew( app, 12, 0, 24, 43, "Invoices" );
   WindowSetScroll( invoiceWindow, T, T );
   invoiceBrowse = WindowAdd( invoiceWindow, BrowseNew( 0, 0, 0, 0, InvoiceCount, DetailCell, NULL ) );
   BrowseAddColumn( invoiceBrowse, "Cust #", 6 );
   BrowseAddColumn( invoiceBrowse, "Invoice #", 9 );
   BrowseAddColumn( invoiceBrowse, "Amount", 17 );

   paymentWindow = WindowNew( app, 12, 44, 24, 79, "Payments" );
   WindowSetScroll( paymentWindow, T, T );
   paymentBrowse = WindowAdd( paymentWindow, BrowseNew( 0, 0, 0, 0, PaymentCount, DetailCell, NULL ) );
   BrowseAddColumn( paymentBrowse, "Cust #", 6 );
   BrowseAddColumn( paymentBrowse, "Payment", 8 );
   BrowseAddColumn( paymentBrowse, "Amount", 10 );

   DetailsChoose();

   return app;
}

int main( void )
{
   DetailsFill();
   GtSetTitle( "xDev-WTUI app-02" );
   AppExec( Customers() );

   return 0;
}

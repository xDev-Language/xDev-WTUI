/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: app-02.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * app-02.c.png
 * $DOCEND$
 */

// The framework, xdev-app.h: three windows on one screen. "Customers" on the top is the main
// window, with the menu "Quit!"; "Invoices" and "Payments" under it show the invoices and the
// payments of the customer where the cursor of "Customers" stands. Ctrl+F6, F6 or a click goes
// to another window; Alt+Q or Esc ends.

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

#define CUSTOMERS 20
#define DETAILS   ( CUSTOMERS * 4 )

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
   int    number;    /* of the invoice */
   char   date[ 9 ]; /* of the payment */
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

/* All the invoices and payments, and those of the customer of the cursor */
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

/* ---------------------------------------------------------------------------------------------
   The data
   --------------------------------------------------------------------------------------------- */

// Make up one to three invoices and one or two payments for every customer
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

// Keep the invoices and the payments of the customer of the cursor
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

   return StrF( "%6d", customers[ row ].number );
}

static xBool CustomerDim( Control *ctrl, int row )
{
   UNUSED( ctrl );

   return customers[ row ].inactive;
}

static int InvoiceCount( Control *ctrl )
{
   UNUSED( ctrl );

   return invoiceShownCount;
}

static int PaymentCount( Control *ctrl )
{
   UNUSED( ctrl );

   return paymentShownCount;
}

// A cell of "Invoices" or of "Payments": the number of the customer, the number of the invoice
// or the date of the payment, the amount
static const char *DetailCell( Control *ctrl, int row, int col )
{
   xBool         invoice = ctrl == invoiceBrowse;
   const Detail *detail  = IIF( invoice, &invoices[ invoiceShown[ row ] ], &payments[ paymentShown[ row ] ] );

   if( col == 0 )
      return StrF( "%6d", detail->customer );

   if( col == 2 )
      return StrF( "%10.2f", detail->amount );

   if( invoice )
      return StrF( "%9d", detail->number );

   return detail->date;
}

/* ---------------------------------------------------------------------------------------------
   The actions
   --------------------------------------------------------------------------------------------- */

// The cursor of "Customers" came to another customer: the two windows under it show its rows
static void OnCustomer( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   DetailsChoose();
   BrowseSetRow( invoiceBrowse, 0 );
   BrowseSetRow( paymentBrowse, 0 );
}

// A key the framework does not use: F6 goes to the next window, as Ctrl+F6 does
static xBool OnKey( App *app, int key )
{
   return key == K_F6 && AppNextWindow( app );
}

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

static APP( Customers ) FRAME( 0, 0, 11, 79 ) BORDER( F ) TITLE( "Customers" ) SCROLLBARS( T, T ) ON_KEY( OnKey )

   MENU_ACTION( "Quit!", K_ALT_Q, CLOSE( 0 ) )

      BROWSE( 0, 0, 0, 0, CustomerCount, CustomerCell, OPTS(.change = OnCustomer ) ) COLUMN( "Cust #", 6 ) COLUMN( "Company", 38 )
         COLUMN( "City", 26 ) NAME( customerBrowse ) BrowseSetDimBlock( customerBrowse, CustomerDim );

WINDOW( 12, 0, 24, 43, "Invoices" )
SCROLLBARS( T, T )
BROWSE( 0, 0, 0, 0, InvoiceCount, DetailCell, NULL )
COLUMN( "Cust #", 6 )
COLUMN( "Invoice #", 9 )
COLUMN( "Amount", 17 )
NAME( invoiceBrowse )
END_WINDOW

WINDOW( 12, 44, 24, 79, "Payments" )
SCROLLBARS( T, T )
BROWSE( 0, 0, 0, 0, PaymentCount, DetailCell, NULL )
COLUMN( "Cust #", 6 )
COLUMN( "Payment", 8 )
COLUMN( "Amount", 10 )
NAME( paymentBrowse )
END_WINDOW

DetailsChoose();
END_APP

int main( void )
{
   DetailsFill();
   GtSetTitle( "xDev-WTUI app-02" );
   AppExec( Customers() );

   return 0;
}

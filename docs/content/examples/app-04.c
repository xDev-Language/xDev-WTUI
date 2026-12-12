/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: app-04.c
 *
 */

/*
 * $DOC$
 * $IMAGE$
 * app-04.c.png
 * $DOCEND$
 */

// The framework, xdev-app.h: "Textedit", an editor of a text file in one window with the menus
// File and Edit. The file is the first argument of the program, otherwise this source or a
// short text. Alt+F and Alt+E or F10 open the menus; the functions of the library read and
// write the file (MemoRead(), MemoWrit()) and ask about a changed text (Alert()); Alt+F4 ends.

#include "xdev-app.h"
#include "xdev-inkey.h"

#include <stdio.h>

static const char *sample = "/*\n"
                            " * Textedit\n"
                            " */\n"
                            "\n"
                            "#include \"xdev-app.h\"\n"
                            "\n"
                            "int main( void )\n"
                            "{\n"
                            "   AppExec( Editor() );\n"
                            "\n"
                            "   return 0;\n"
                            "}\n";

static Control *editor;
static Window  *window;

/* The file of the text, "" while it has none, and the text of the dialog */
static char fileName[ 201 ] = "";
static char askName[ 201 ];

/* ---------------------------------------------------------------------------------------------
   The dialog of the name of a file
   --------------------------------------------------------------------------------------------- */

static APP( FileDialog ) FRAME( 9, 10, 15, 69 ) SAY( 1, 2, "File:" ) FIELD( 1, 9, askName, sizeof askName, "@S46" )
   BUTTON( 3, 20, "OK", 0, CLOSE( 1 ) ) BUTTON( 3, 30, "Cancel", 0, CLOSE( 0 ) ) END_APP

   // Ask for the name of a file, starting with the one the text has; T: askName is the name given
   static xBool FileAsk( const char *title )
{
   App *dialog = FileDialog();

   snprintf( askName, sizeof( askName ), "%s", fileName );
   WindowSetTitle( AppWindow( dialog ), title );

   return AppExec( dialog ) && *askName;
}

/* ---------------------------------------------------------------------------------------------
   The file
   --------------------------------------------------------------------------------------------- */

// The title of the window shows the file
static void TitleShow( void )
{
   WindowSetTitle( window, StrF( "Textedit%s%s", IIF( *fileName, " - ", "" ), fileName ) );
}

static void FileLoad( const char *name )
{
   snprintf( fileName, sizeof( fileName ), "%s", name );
   MemoSetText( editor, MemoRead( fileName ) );
   TitleShow();
}

// Write the text to its file, or to a file asked for when it has none or always is T; F: not written
static xBool FileSave( xBool always )
{
   if( always || !*fileName )
   {
      if( !FileAsk( "Save as" ) )
         return F;

      snprintf( fileName, sizeof( fileName ), "%s", askName );
   }

   if( !MemoWrit( fileName, MemoGetText( editor ) ) )
   {
      Alert( "The file cannot be written", NULL );
      return F;
   }

   MemoSetChanged( editor, F );
   TitleShow();

   return T;
}

// A changed text may be lost: ask to save it; F: the answer was "Cancel"
static xBool FileLeave( void )
{
   static const char *options[] = { "Save", "Discard", "Cancel", NULL };
   int                choice;

   if( !MemoGetChanged( editor ) )
      return T;

   choice = Alert( "The text has changed", options );

   return choice == 2 || ( choice == 1 && FileSave( F ) );
}

/* ---------------------------------------------------------------------------------------------
   The actions of the menus
   --------------------------------------------------------------------------------------------- */

static void OnNew( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   if( FileLeave() )
   {
      fileName[ 0 ] = '\0';
      MemoSetText( editor, "" );
      TitleShow();
   }
}

static void OnOpen( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   if( FileLeave() && FileAsk( "Open" ) )
   {
      if( File( askName ) )
         FileLoad( askName );
      else
         Alert( "There is no such file", NULL );
   }
}

static void OnSave( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   FileSave( F );
}

static void OnSaveAs( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   FileSave( T );
}

static void OnExit( App *app, Control *ctrl )
{
   UNUSED( ctrl );
   if( FileLeave() )
      AppClose( app, 0 );
}

static void OnPaste( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   MemoInsert( editor, GtGetClipboard() );
}

static void OnCopyAll( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   GtSetClipboard( MemoGetText( editor ) );
}

static void OnClear( App *app, Control *ctrl )
{
   UNUSED( app );
   UNUSED( ctrl );
   MemoSetText( editor, "" );
   MemoSetChanged( editor, T );
}

// Esc and the closing of the window of the system end the program only after the question
// about a changed text
static xBool OnKey( App *app, int key )
{
   if( key != K_ESC && key != K_CLOSE )
      return F;

   if( FileLeave() )
      AppClose( app, 0 );

   return T;
}

/* ---------------------------------------------------------------------------------------------
   The screen
   --------------------------------------------------------------------------------------------- */

static APP( Editor ) TITLE( "Textedit" ) SCROLLBARS( T, T ) ON_KEY( OnKey ) NAME_WINDOW( window )

   MENU( "File", K_ALT_F ) MENU_ITEM( "New", 0, ACTION( OnNew ) ) MENU_ITEM( "Open...", K_F3, ACTION( OnOpen ) )
      MENU_ITEM( "Save", K_F2, ACTION( OnSave ) ) MENU_ITEM( "Save as...", 0, ACTION( OnSaveAs ) ) MENU_LINE
   MENU_ITEM( "Exit", K_ALT_F4, ACTION( OnExit ) ) END_MENU

   MENU( "Edit", K_ALT_E ) MENU_ITEM( "Paste", AK_SH_INS, ACTION( OnPaste ) )
      MENU_ITEM( "Copy all", K_CTRL_INS, ACTION( OnCopyAll ) ) MENU_LINE MENU_ITEM( "Clear", 0, ACTION( OnClear ) ) END_MENU

   MEMO( 0, 0, 0, 0, sample, NULL ) NAME( editor ) END_APP

   int main( int argc, char *argv[] )
{
   App *app = Editor();

   GtSetTitle( "xDev-WTUI app-04" );
   if( argc > 1 && File( argv[ 1 ] ) )
      FileLoad( argv[ 1 ] );
   else if( File( "app-04.c" ) )
      FileLoad( "app-04.c" );

   AppExec( app );

   return 0;
}

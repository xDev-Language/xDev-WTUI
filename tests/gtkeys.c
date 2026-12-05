/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: gtkeys.c
 *
 */

// The keys and events of the driver: each one with its code, its name and the keys that give it.
// Ins changes the cursor, Ctrl+Ins shows the clipboard, Ctrl+End sets it; @ ends.

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

typedef struct
{
   int         key;
   const char *name;
   const char *keys;
} KEY_NAME;

#define KEY( key, keys ) { key, #key, keys }

static const KEY_NAME keyNames[] = {
   KEY( K_UP,             "Up arrow, Ctrl-E" ),
   KEY( K_DOWN,           "Down arrow, Ctrl-X" ),
   KEY( K_LEFT,           "Left arrow, Ctrl-S" ),
   KEY( K_RIGHT,          "Right arrow, Ctrl-D" ),
   KEY( K_HOME,           "Home, Ctrl-A" ),
   KEY( K_END,            "End, Ctrl-F" ),
   KEY( K_PGUP,           "PgUp, Ctrl-R" ),
   KEY( K_PGDN,           "PgDn, Ctrl-C" ),
   KEY( K_CTRL_UP,        "Ctrl-Up arrow" ),
   KEY( K_CTRL_DOWN,      "Ctrl-Down arrow" ),
   KEY( K_CTRL_LEFT,      "Ctrl-Left arrow, Ctrl-Z" ),
   KEY( K_CTRL_RIGHT,     "Ctrl-Right arrow, Ctrl-B" ),
   KEY( K_CTRL_HOME,      "Ctrl-Home, Ctrl-]" ),
   KEY( K_CTRL_END,       "Ctrl-End, Ctrl-W" ),
   KEY( K_CTRL_PGUP,      "Ctrl-PgUp, Ctrl-Hyphen" ),
   KEY( K_CTRL_PGDN,      "Ctrl-PgDn, Ctrl-^" ),
   KEY( K_ALT_UP,         "Alt-Up arrow" ),
   KEY( K_ALT_DOWN,       "Alt-Down arrow" ),
   KEY( K_ALT_LEFT,       "Alt-Left arrow" ),
   KEY( K_ALT_RIGHT,      "Alt-Right arrow" ),
   KEY( K_ALT_HOME,       "Alt-Home" ),
   KEY( K_ALT_END,        "Alt-End" ),
   KEY( K_ALT_PGUP,       "Alt-PgUp" ),
   KEY( K_ALT_PGDN,       "Alt-PgDn" ),
   KEY( K_ENTER,          "Enter, Ctrl-M" ),
   KEY( K_SPACE,          "Space bar" ),
   KEY( K_ESC,            "Esc, Ctrl-[" ),
   KEY( K_CTRL_ENTER,     "Ctrl-Enter, Ctrl-J" ),
   KEY( K_CTRL_PRTSCR,    "Ctrl-Print Screen, Alt-4" ),
   KEY( K_ALT_COMMA,      "Alt-," ),
   KEY( K_ALT_PERIOD,     "Alt-." ),
   KEY( K_ALT_SLASH,      "Alt-Slash, Ctrl-?" ),
   KEY( K_ALT_BACKSLASH,  "Alt-Backslash" ),
   KEY( K_ALT_ENTER,      "Alt-Enter" ),
   KEY( K_ALT_MINUS,      "Alt-Minus" ),
   KEY( K_ALT_EQUALS,     "Alt-Equals" ),
   KEY( K_ALT_ESC,        "Alt-Esc" ),
   KEY( K_ALT_BACKQUOTE,  "Alt-backquote" ),
   KEY( K_ALT_OSB,        "Alt-[" ),
   KEY( K_ALT_CSB,        "Alt-]" ),
   KEY( K_ALT_SC,         "Alt-;" ),
   KEY( K_ALT_QUOTE,      "Alt-'" ),
   KEY( KP_CENTER,        "Keypad CENTER (5)" ),
   KEY( KP_ALT_ENTER,     "Keypad Alt-Enter" ),
   KEY( KP_CTRL_5,        "Keypad Ctrl-5" ),
   KEY( KP_CTRL_SLASH,    "Keypad Ctrl-/" ),
   KEY( KP_CTRL_ASTERISK, "Keypad Ctrl-*" ),
   KEY( KP_CTRL_MINUS,    "Keypad Ctrl--" ),
   KEY( KP_CTRL_PLUS,     "Keypad Ctrl-+" ),
   KEY( KP_ALT_SLASH,     "Keypad Alt-/" ),
   KEY( KP_ALT_ASTERISK,  "Keypad Alt-*" ),
   KEY( KP_ALT_MINUS,     "Keypad Alt--" ),
   KEY( KP_ALT_PLUS,      "Keypad Alt-+" ),
   KEY( K_INS,            "Ins, Ctrl-V" ),
   KEY( K_DEL,            "Del, Ctrl-G" ),
   KEY( K_BS,             "Backspace, Ctrl-H" ),
   KEY( K_SH_BS,          "Shift-Backspace, Ctrl-Shift-Tab" ),
   KEY( K_TAB,            "Tab, Ctrl-I" ),
   KEY( K_SH_TAB,         "Shift-Tab" ),
   KEY( K_CTRL_INS,       "Ctrl-Ins" ),
   KEY( K_CTRL_DEL,       "Ctrl-Del" ),
   KEY( K_CTRL_BS,        "Ctrl-Backspace" ),
   KEY( K_CTRL_TAB,       "Ctrl-Tab" ),
   KEY( K_ALT_INS,        "Alt-Ins" ),
   KEY( K_ALT_DEL,        "Alt-Del" ),
   KEY( K_ALT_BS,         "Alt-Backspace" ),
   KEY( K_ALT_TAB,        "Alt-Tab" ),
   KEY( K_CTRL_K,         "Ctrl-K" ),
   KEY( K_CTRL_L,         "Ctrl-L" ),
   KEY( K_CTRL_N,         "Ctrl-N" ),
   KEY( K_CTRL_O,         "Ctrl-O" ),
   KEY( K_CTRL_P,         "Ctrl-P" ),
   KEY( K_CTRL_Q,         "Ctrl-Q" ),
   KEY( K_CTRL_T,         "Ctrl-T" ),
   KEY( K_CTRL_U,         "Ctrl-U" ),
   KEY( K_CTRL_Y,         "Ctrl-Y" ),
   KEY( K_ALT_A,          "Alt-A" ),
   KEY( K_ALT_B,          "Alt-B" ),
   KEY( K_ALT_C,          "Alt-C" ),
   KEY( K_ALT_D,          "Alt-D" ),
   KEY( K_ALT_E,          "Alt-E" ),
   KEY( K_ALT_F,          "Alt-F" ),
   KEY( K_ALT_G,          "Alt-G" ),
   KEY( K_ALT_H,          "Alt-H" ),
   KEY( K_ALT_I,          "Alt-I" ),
   KEY( K_ALT_J,          "Alt-J" ),
   KEY( K_ALT_K,          "Alt-K" ),
   KEY( K_ALT_L,          "Alt-L" ),
   KEY( K_ALT_M,          "Alt-M" ),
   KEY( K_ALT_N,          "Alt-N" ),
   KEY( K_ALT_O,          "Alt-O" ),
   KEY( K_ALT_P,          "Alt-P" ),
   KEY( K_ALT_Q,          "Alt-Q" ),
   KEY( K_ALT_R,          "Alt-R" ),
   KEY( K_ALT_S,          "Alt-S" ),
   KEY( K_ALT_T,          "Alt-T" ),
   KEY( K_ALT_U,          "Alt-U" ),
   KEY( K_ALT_V,          "Alt-V" ),
   KEY( K_ALT_W,          "Alt-W" ),
   KEY( K_ALT_X,          "Alt-X" ),
   KEY( K_ALT_Y,          "Alt-Y" ),
   KEY( K_ALT_Z,          "Alt-Z" ),
   KEY( K_ALT_1,          "Alt-1" ),
   KEY( K_ALT_2,          "Alt-2" ),
   KEY( K_ALT_3,          "Alt-3" ),
   KEY( K_ALT_5,          "Alt-5" ),
   KEY( K_ALT_6,          "Alt-6" ),
   KEY( K_ALT_7,          "Alt-7" ),
   KEY( K_ALT_8,          "Alt-8" ),
   KEY( K_ALT_9,          "Alt-9" ),
   KEY( K_ALT_0,          "Alt-0" ),
   KEY( K_F1,             "F1, Ctrl-Backslash" ),
   KEY( K_F2,             "F2" ),
   KEY( K_F3,             "F3" ),
   KEY( K_F4,             "F4" ),
   KEY( K_F5,             "F5" ),
   KEY( K_F6,             "F6" ),
   KEY( K_F7,             "F7" ),
   KEY( K_F8,             "F8" ),
   KEY( K_F9,             "F9" ),
   KEY( K_F10,            "F10" ),
   KEY( K_F11,            "F11" ),
   KEY( K_F12,            "F12" ),
   KEY( K_CTRL_F1,        "Ctrl-F1" ),
   KEY( K_CTRL_F2,        "Ctrl-F2" ),
   KEY( K_CTRL_F3,        "Ctrl-F3" ),
   KEY( K_CTRL_F4,        "Ctrl-F4" ),
   KEY( K_CTRL_F5,        "Ctrl-F5" ),
   KEY( K_CTRL_F6,        "Ctrl-F6" ),
   KEY( K_CTRL_F7,        "Ctrl-F7" ),
   KEY( K_CTRL_F8,        "Ctrl-F8" ),
   KEY( K_CTRL_F9,        "Ctrl-F9" ),
   KEY( K_CTRL_F10,       "Ctrl-F10" ),
   KEY( K_CTRL_F11,       "Ctrl-F11" ),
   KEY( K_CTRL_F12,       "Ctrl-F12" ),
   KEY( K_ALT_F1,         "Alt-F1" ),
   KEY( K_ALT_F2,         "Alt-F2" ),
   KEY( K_ALT_F3,         "Alt-F3" ),
   KEY( K_ALT_F4,         "Alt-F4" ),
   KEY( K_ALT_F5,         "Alt-F5" ),
   KEY( K_ALT_F6,         "Alt-F6" ),
   KEY( K_ALT_F7,         "Alt-F7" ),
   KEY( K_ALT_F8,         "Alt-F8" ),
   KEY( K_ALT_F9,         "Alt-F9" ),
   KEY( K_ALT_F10,        "Alt-F10" ),
   KEY( K_ALT_F11,        "Alt-F11" ),
   KEY( K_ALT_F12,        "Alt-F12" ),
   KEY( K_SH_F1,          "Shift-F1" ),
   KEY( K_SH_F2,          "Shift-F2" ),
   KEY( K_SH_F3,          "Shift-F3" ),
   KEY( K_SH_F4,          "Shift-F4" ),
   KEY( K_SH_F5,          "Shift-F5" ),
   KEY( K_SH_F6,          "Shift-F6" ),
   KEY( K_SH_F7,          "Shift-F7" ),
   KEY( K_SH_F8,          "Shift-F8" ),
   KEY( K_SH_F9,          "Shift-F9" ),
   KEY( K_SH_F10,         "Shift-F10" ),
   KEY( K_SH_F11,         "Shift-F11" ),
   KEY( K_SH_F12,         "Shift-F12" ),
   KEY( K_MOUSEMOVE,      "mouse move" ),
   KEY( K_LBUTTONDOWN,    "mouse left button down" ),
   KEY( K_LBUTTONUP,      "mouse left button up" ),
   KEY( K_RBUTTONDOWN,    "mouse right button down" ),
   KEY( K_RBUTTONUP,      "mouse right button up" ),
   KEY( K_LDBLCLK,        "mouse left button double click" ),
   KEY( K_RDBLCLK,        "mouse right button double click" ),
   KEY( K_MBUTTONDOWN,    "mouse middle button down" ),
   KEY( K_MBUTTONUP,      "mouse middle button up" ),
   KEY( K_MDBLCLK,        "mouse middle button double click" ),
   KEY( K_MWFORWARD,      "mouse wheel forward" ),
   KEY( K_MWBACKWARD,     "mouse wheel backward" ),
   KEY( K_RESIZE,         "screen dimension changed" ),
   KEY( K_CLOSE,          "close button hit" ),
   KEY( K_GOTFOCUS,       "focus restored" ),
   KEY( K_LOSTFOCUS,      "focus lost" ),
   KEY( K_MENU,           "MENU key pressed" ),
   { 0, NULL, NULL }
};

// The first name of a code; codes shared by several keys (K_CTRL_A is K_HOME) show the first one
static const KEY_NAME *KeyName( int key )
{
   const KEY_NAME *entry;

   for( entry = keyNames; entry->name; ++entry )
   {
      if( entry->key == key )
         return entry;
   }

   return NULL;
}

// The character of a key as UTF-8; 160 to 255 are the characters of Latin-1
static const char *KeyText( int key )
{
   static char text[ 3 ];

   if( key >= 160 && key <= 255 )
   {
      text[ 0 ] = ( char )( 0xC0 | ( key >> 6 ) );
      text[ 1 ] = ( char )( 0x80 | ( key & 0x3F ) );
      text[ 2 ] = '\0';
      return text;
   }

   return GtKeyChar( key );
}

// The code point of a character from its UTF-8
static unsigned long CodePoint( const char *text )
{
   const unsigned char *byte = ( const unsigned char * )text;
   unsigned long        value;
   int                  count;

   if( byte[ 0 ] < 0x80 )
      return byte[ 0 ];

   count = byte[ 0 ] >= 0xF0 ? 3 : byte[ 0 ] >= 0xE0 ? 2 : 1;
   value = byte[ 0 ] & ( 0x3F >> count );
   while( count-- && *++byte )
      value = ( value << 6 ) | ( *byte & 0x3F );

   return value;
}

int main( void )
{
   const char     *yesNo[] = { "Yes", "No", NULL };
   const KEY_NAME *entry;
   char            text[ 128 ];
   int             key, cursor;

   GtSetTitle( "xDev-WTUI gtkeys" );
   GtSetCursorBlinkRate( 1000 );
   GtSetSelectCopy( T );
   GtSetCloseMode( 1 );
   MDblClk( 250 );
   SetCancel( F );

   QOutF( "%s, %s %s", GtGetVersion( T ), DToC( Date() ), OsTime() );
   QOut( "@ - end, Ins - cursor, Ctrl+Ins - show the clipboard, Ctrl+End - set it" );
   QOut( "" );

   for( ;; )
   {
      key = Inkey( 0, INKEY_ALL + INKEY_MMIDDLE + INKEY_MWHEEL + INKEY_GTEVENT );

      if( ( entry = KeyName( key ) ) != NULL )
         QOutF( " key:%7d  %-18s%s", key, entry->name, entry->keys );
      else if( *KeyText( key ) && key >= 0 && key <= 255 )
         QOutF( "char:%7d  %s", key, KeyText( key ) );
      else if( *KeyText( key ) )
         QOutF( "char: U+%04lX  %s", CodePoint( KeyText( key ) ), KeyText( key ) );
      else
         QOutF( " key:%7d", key );

      if( key == '@' && NextKey() == 0 )
         break;
      else if( key == K_INS )
      {
         cursor = ( SetCursor( NIL ) + 1 ) % 5;
         SetCursor( cursor );
         QQOutF( "  cursor: %d", cursor );
      }
      else if( key == K_RESIZE )
         QQOutF( "  (%d,%d)", MaxRow() + 1, MaxCol() + 1 );
      else if( key >= K_MOUSEMOVE && key < K_RESIZE )
         QQOutF( "  mpos(%d,%d)", MRow(), MCol() );
      else if( key == K_CTRL_INS )
      {
         if( Alert( "Would you like to show clipboard text?", yesNo ) == 1 )
            QOutF( "Clipboard text: [%s]", GtGetClipboard() );
      }
      else if( key == K_CTRL_END )
      {
         if( Alert( "Would you like to set clipboard text?", yesNo ) == 1 )
         {
            snprintf( text, sizeof( text ), "%s %s\nxDev-WTUI %s clipboard test\n", DToC( Date() ), OsTime(), GtGetVersion( F ) );
            QOutF( "New clipboard text: [%s]", text );
            GtSetClipboard( text );
         }
      }
   }

   QOut( "" );

   return 0;
}

#ifndef GT_SDL3_H
#define GT_SDL3_H

#if defined( _WIN32 )
   #define SetCursor WinSetCursor
   #include <windows.h>
   #undef SetCursor
#else
   #define _POSIX_C_SOURCE 200809L
#endif

#include "xdev-core.h"

#include <SDL3/SDL.h>

#include <stdint.h>
#include <stddef.h>

#define GT_SDL3_NAME SDL3

#define GT_SDL3_UNCONST( value ) ( ( void * )( uintptr_t )( const void * )( value ) )

#endif

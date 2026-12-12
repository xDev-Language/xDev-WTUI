#ifndef GT_ANSI_H
#define GT_ANSI_H

#if defined( _WIN32 )

   #ifndef _WIN32_WINNT
      #define _WIN32_WINNT 0x0A00
   #endif

   #define SetCursor WinSetCursor
   #include <windows.h>
   #include <io.h>
   #undef SetCursor

#else

   #define _GNU_SOURCE

   #include <errno.h>
   #include <fcntl.h>
   #include <poll.h>
   #include <signal.h>
   #include <sys/ioctl.h>
   #include <termios.h>
   #include <unistd.h>

#endif

#include "xdev-core.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define GT_ANSI_NAME ANSI

#define GT_ANSI_EVENTS 32

#endif

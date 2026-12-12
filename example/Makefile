# make [GT=gtwvt|gtglfw|gtsdl3|gtxwc|gtansi] [CC=gcc|clang]
#
# Every .c of this directory becomes a program linked with ../lib/libxdev-wtui.a
# GT must be the driver the library was built with

CC     := $(shell command -v gcc || command -v clang || command -v cc)
CFLAGS := -O2 -std=c11 -Wall -Wextra

# The libraries of each driver. On Windows -mwindows makes a program without a console;
# gtansi works in the console and keeps it
ifneq ($(findstring _NT,$(shell uname -s)),)
   GT     ?= gtwvt
   EXE     = .exe
   GUI     = -mwindows
   WINLIBS = -luser32 -lgdi32 -lole32 -luuid -lwinmm -lshell32 -ladvapi32 -lwindowscodecs -lm
   ifeq ($(GT),gtglfw)
      LIBS = -lglfw3 -lopengl32 -lcomctl32 $(WINLIBS)
   else ifeq ($(GT),gtsdl3)
      LIBS = -lSDL3 $(WINLIBS)
   else ifeq ($(GT),gtansi)
      GUI  =
      LIBS = $(WINLIBS)
   else
      LIBS = $(WINLIBS)
   endif
else
   ifeq ($(shell uname -s),Darwin)
      GT ?= gtansi
   else
      GT ?= gtxwc
   endif
   ifeq ($(GT),gtsdl3)
      LIBS = -lSDL3 -lm
   else ifeq ($(GT),gtansi)
      LIBS = -lm
   else ifeq ($(GT),gtxwc)
      LIBS = -lX11 -lm
   else ifeq ($(shell uname -s),Darwin)
      LIBS = -lglfw -framework OpenGL -lm
   else
      LIBS = -lglfw -lGL -lm
   endif
endif

PROGRAMS = $(patsubst %.c,%$(EXE),$(wildcard *.c))

all: $(PROGRAMS)

%$(EXE): %.c ../lib/libxdev-wtui.a
	$(CC) $(CFLAGS) $(GUI) -I../include $< -o $@ -L../lib -lxdev-wtui $(LIBS)

.PHONY: all

# make [GT=gtwvt|gtglfw|gtsdl3|gtxwc|gtansi] [CC=gcc|clang]   builds lib/libxdev-wtui.a
# make install [PREFIX=dir]                                   copies the library and the headers
# make clean

CC          := $(shell command -v gcc || command -v clang || command -v cc)
AR           = ar
ARFLAGS      = rcs
LIBNAME      = libxdev-wtui.a

DESTDIR     := lib
CFLAGS      := -O2 -std=c11 -Wall -Wextra -MMD -MP
PREFIX      ?= $(or $(MINGW_PREFIX),/usr/local)

INCLUDE_DIR  = include
SRC_DIR      = src
OBJ_DIR      = obj

# The driver of the system, when GT is not given
ifneq ($(findstring _NT,$(shell uname -s)),)
   GT ?= gtwvt
else ifeq ($(shell uname -s),Darwin)
   GT ?= gtansi
else
   GT ?= gtxwc
endif

# gtglfw and gtsdl3 draw the characters themselves, from the font of src/fonts
SOURCES = $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/$(GT)/*.c)
ifneq ($(filter gtglfw gtsdl3,$(GT)),)
   SOURCES += $(wildcard $(SRC_DIR)/fonts/*.c)
endif

OBJECTS = $(addprefix $(OBJ_DIR)/,$(notdir $(SOURCES:.c=.o)))
vpath %.c $(SRC_DIR) $(SRC_DIR)/$(GT) $(SRC_DIR)/fonts

all: directories $(DESTDIR)/$(LIBNAME)

directories:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(DESTDIR)

$(OBJ_DIR)/%.o: %.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(SRC_DIR) -I$(SRC_DIR)/fonts -c $< -o $@

# obj/gt keeps the driver of the last build; another GT builds the library again
$(OBJ_DIR)/gt: FORCE
	@mkdir -p $(OBJ_DIR)
	@if [ "$$(cat $@ 2>/dev/null)" != "$(GT)" ]; then echo $(GT) > $@; fi

$(DESTDIR)/$(LIBNAME): $(OBJECTS) $(OBJ_DIR)/gt
	rm -f $@
	$(AR) $(ARFLAGS) $@ $(OBJECTS)

clean:
	@rm -rf $(OBJ_DIR) $(DESTDIR)

install: all
	install -d $(PREFIX)/lib $(PREFIX)/include
	install -m 644 $(DESTDIR)/$(LIBNAME) $(PREFIX)/lib
	install -m 644 $(INCLUDE_DIR)/*.h $(PREFIX)/include

# The headers of each file, written by -MMD: a changed header builds its files again
-include $(OBJECTS:.o=.d)

.PHONY: all clean install directories FORCE

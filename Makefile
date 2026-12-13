##########################################################################
# Makefile for iGame with GCC (m68k-amigaos-gcc).
#-------------------------------------------------------------------------
# To compile an iGame flat executable using this makefile, run:
#  make CPU=030
#  CPU options are 000,030,040,060,080 (080: Apollo 68080, -m68080)
# The result is iGame.$(CPU).
#
# Header paths (as Makefile.docker): NDK_INC (NDK 3.x) and MUI_INC (MUI
# headers with the NList, TextEditor and SDI headers); empty means the
# compiler's own include path.
# FLEXCAT: FlexCat 2.18 or newer (POFILE), for src/iGame_strings.h and
# the catalogs.
#-------------------------------------------------------------------------
##########################################################################

##########################################################################
# Default: Build iGame with standard optimizations and 000 support
##########################################################################
all: iGame

##########################################################################
# Set up version and date properties
##########################################################################

DATEISO = $(shell date +%Y-%m-%d)
VERS_FLAGS = -DRELEASE_DATE=$(DATEISO)

##########################################################################
# Compiler settings
##########################################################################
CC			= m68k-amigaos-gcc
LINK		= m68k-amigaos-gcc
FLEXCAT		?= flexcat

CPU ?= 000

INCLUDES	= $(addprefix -I,$(NDK_INC) $(MUI_INC))

CFLAGS = -c -std=c99 -noixemul -fomit-frame-pointer $(VERS_FLAGS)

ifneq (,$(filter 000 030 040 060,$(CPU)))
CFLAGS += -Os -DCPU_VERS=68$(CPU)
ifneq (000,$(CPU))
CFLAGS += -mcpu=68$(CPU)
endif
endif
# Apollo 68080 (Vampire): the 68080 code generator and its FPU
ifeq (080,$(CPU))
CFLAGS += -O2 -m68080 -m68881 -ffast-math -DCPU_VERS=68080
endif

ifeq ($(DEBUG), 1)
CFLAGS += -g
endif

ifeq ($(BENCH), 1)
CFLAGS += -DBENCH
endif

##########################################################################
# Linker settings
##########################################################################
LIBFLAGS = -noixemul -lamiga -lmui

ifeq (080,$(CPU))
LIBFLAGS += -m68080 -m68881
endif

##########################################################################
# Object files which are part of iGame
##########################################################################

igame_OBJS	= src/funcs_$(CPU).o src/iGameGUI_$(CPU).o \
	src/iGameMain_$(CPU).o src/strfuncs_$(CPU).o src/fsfuncs_$(CPU).o \
	src/slavesList_$(CPU).o src/genresList_$(CPU).o \
	src/chipsetList_$(CPU).o src/WinInfo_$(CPU).o src/WinProps_$(CPU).o \
	src/WinAbout_$(CPU).o

##########################################################################
# Rule for building
##########################################################################

iGame: iGame.$(CPU)

iGame.$(CPU): $(igame_OBJS)
	$(LINK) $(igame_OBJS) $(LIBFLAGS) -o $@

##########################################################################
# catalog files
##########################################################################

include make_includes/catalogs.inc

catalogs/%/iGame.catalog: catalogs/po/%.po catalogs/iGame.cd
	mkdir -p $(dir $@)
	$(FLEXCAT) POFILE $< CATALOG $@ FILL QUIET || exit 0

##########################################################################
# build rules
##########################################################################

%_$(CPU).o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $<

src/funcs_$(CPU).o: src/funcs.c src/iGame_strings.h src/strfuncs.h \
	src/fsfuncs.h src/iGameExtern.h src/slavesList.h src/genresList.h \
	src/chipsetList.h

src/iGameGUI_$(CPU).o: src/iGameGUI.c src/iGameGUI.h src/iGame_strings.h \
	src/fsfuncs.h src/iGameExtern.h src/version.h src/WinInfo.h \
	src/WinProps.h src/WinAbout.h

src/iGameMain_$(CPU).o: src/iGameMain.c src/iGameExtern.h

src/strfuncs_$(CPU).o: src/strfuncs.c src/iGameExtern.h src/strfuncs.h \
	src/iGame_strings.h

src/fsfuncs_$(CPU).o: src/fsfuncs.c src/fsfuncs.h src/funcs.h \
	src/iGameExtern.h src/slavesList.h src/genresList.h \
	src/chipsetList.h src/iGame_strings.h

src/slavesList_$(CPU).o: src/slavesList.c src/slavesList.h

src/genresList_$(CPU).o: src/genresList.c src/genresList.h src/strfuncs.h

src/chipsetList_$(CPU).o: src/chipsetList.c src/chipsetList.h src/strfuncs.h

src/WinInfo_$(CPU).o: src/WinInfo.c src/WinInfo.h src/iGameExtern.h \
	src/iGameGUI.h src/iGame_strings.h src/funcs.h

src/WinProps_$(CPU).o: src/WinProps.c src/WinProps.h src/iGameExtern.h \
	src/iGameGUI.h src/iGame_strings.h src/funcs.h src/fsfuncs.h

src/WinAbout_$(CPU).o: src/WinAbout.c src/WinAbout.h src/iGameExtern.h \
	src/iGameGUI.h src/iGame_strings.h src/strfuncs.h

##########################################################################
# generic rules
##########################################################################

clean:
	rm -f iGame.* $(igame_OBJS) $(catalog_files)

.PHONY: all iGame catalogs clean

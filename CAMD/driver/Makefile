#
# This file is part of the AmiGUS CAMD MIDI driver.
#
# AmiGUS CAMD MIDI driver is free software: you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as published by
# the Free Software Foundation, version 3 of the License only.
#
# AmiGUS CAMD MIDI driver is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# See the GNU Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with AmiGUS CAMD MIDI driver.
#
# If not, see <http://www.gnu.org/licenses/>.
#

ifeq ($(findstring /home,$(HOME)), /home)
  LINUX         = 1

  NDK           = $(VBCC)/NDK3.2/
  WILDCARD      = *

  MKDIR         = mkdir -p
  MKDIR_SUFFIX  =
  RM            = rm -rf
  RM_SUFFIX     =
  CP            = cp
  RUNNER        = vamos -c ../../.vamosrc
  IGNORE_VAMOS  = -
  LHA           = jlha

  LIB_HOST      = cross

  # Use .netrc to store passwords! 
  # ~/.netrc format:
  # machine <ip> login username password pass
  # Could do --user username:pass instead - but not cool in repo ;)
  INSTALL1      = curl --netrc --upload-file $(LIB_FILE_DEST)       ftp://192.168.0.100/cf3/Devs/MIDI/$(LIB_NAME)
  INSTALL1      = curl --netrc --upload-file $(LIB_FILE_DEST)       ftp://192.168.0.12/sda4/Devs/MIDI/$(LIB_NAME)
  INSTALL1      = curl --netrc --upload-file $(LIB_FILE_DEST)       ftp://192.168.0.4/cf0/Devs/MIDI/$(LIB_NAME)
  INSTALL1      = curl --netrc --upload-file $(LIB_FILE_DEST)       ftp://192.168.0.120/sda0/Devs/MIDI/$(LIB_NAME)
  INSTALL0      = cp $(LIB_FILE_DEST) ~/Documents/FS-UAE/Shared/CAMD/$(LIB_NAME)
else
  AMIGAOS       = 1
  
  NDK           = NDK_3.2:
  WILDCARD      = \#?

  MKDIR         = makedir
  MKDIR_SUFFIX  = ALL >NIL:
  RM            = delete
  RM_SUFFIX     = ALL >NIL:
  CP            = copy
  RUNNER        =
  IGNORE_VAMOS  =
  LHA           = lha

  LIB_HOST      = native

  INSTALL0      = copy FROM $(LIB_FILE_DEST)	TO	Libs:MIDI/$(LIB_NAME)		CLONE
  INSTALL1      = avail flush >NIL:
endif

DDIR   = target/
BDIR   = build/
SDIR   = src/
HDIR   = header/

LIB_CPU        ?= 000
LIB_LOG        ?= NO_LOG
# NO_LOG
# SER_LOG
# FILE_LOG
# MEM_LOG
LIB_NAME        = amigus
LIB_FILE        = $(LIB_NAME)
LIB_VERSION     = 1
LIB_REVISION    = 0
LIB_PREFIX      = _LIB_

LIB_LIBS        =
LIB_FILE_DEST   = $(DDIR)$(LIB_FILE)-$(LIB_CPU)-$(LIB_LOG)

FD_FILE         = $(HDIR)$(LIB_NAME)_lib.fd
PRAGMA_FILE     = $(HDIR)$(LIB_NAME)_pragmas.h

###########################

CAMD_INCLUDE    = include
NDK_ASM_INCLUDE = $(NDK)Include_I
NDK_C_INCLUDE   = $(NDK)Include_H

C_SRCS          = $(wildcard $(SDIR)$(WILDCARD).c)
BDIR_C_SRCS     = $(foreach C_SRC,$(C_SRCS),$(subst $(SDIR),$(BDIR),$(C_SRC)))
BDIR_C_OBJS     = $(BDIR_C_SRCS:%.c=%-$(LIB_CPU)-$(LIB_LOG).o)

A_SRCS          = $(wildcard $(SDIR)$(WILDCARD).asm)
BDIR_A_SRCS     = $(foreach A_SRC,$(A_SRCS),$(subst $(SDIR),$(BDIR),$(A_SRC)))
BDIR_A_OBJS     = $(BDIR_A_SRCS:%.asm=%-$(LIB_CPU)-$(LIB_LOG).o)

LIB_OBJS        = $(BDIR)camd_driver-$(LIB_CPU)-$(LIB_LOG).o \
                  $(filter-out %/camd_driver-$(LIB_CPU)-$(LIB_LOG).o,$(BDIR_C_OBJS)) \
                  $(filter-out %/camd_driver-$(LIB_CPU)-$(LIB_LOG).o,$(BDIR_A_OBJS))

###########################

# activate VBCC builds by adding `USEVBCC=1` to the make call!
ifeq (34,$(USEVBCC))
  ifdef AMIGAOS
    LDIR        = vlibos3:
  endif
  ifdef LINUX
    LDIR        = $(VBCC)/targets/m68k-amigaos/lib/
  endif

  AFLAGS        = -I$(NDK_ASM_INCLUDE) -quiet -phxass                  \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_VERSION=$(LIB_VERSION)  \
                  -DLIB_REVISION=$(LIB_REVISION)                       \
                  -Fhunk -o
  CFLAGS        = -c -Os -+ -c99 -cpu=68$(LIB_CPU)                     \
                  -I$(CAMD_INCLUDE) -I$(HDIR)                          \
                  -D__NOLIBBASE__ -D$(LIB_LOG)                         \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_DATE=__AMIGADATE__      \
                  -DLIB_VERSION=$(LIB_VERSION)                         \
                  -DLIB_REVISION=$(LIB_REVISION) -DLIB_CPU=$(LIB_CPU)  \
                  -DLIB_COMPILER=VBCC -DLIB_HOST=$(LIB_HOST)           \
                  -o
  LFLAGS        = -bamigahunk -x -s -mrel -Cvbcc -Bstatic -nostdlib -o
  LFLAGS1       =
  LFLAGST1      = $(LDIR)startup.o
  LFLAGST2      = $(LDIR)auto.lib $(LDIR)vc.lib
  # add -v below to see what vbcc does under the hood :)
  CC            = vc +kick13
  AS            = vasmm68k_mot
  LD            = vlink 
else ifdef USEVBCC
  ifdef AMIGAOS
    LDIR        = vlibos3:
  endif
  ifdef LINUX
    LDIR        = $(VBCC)/targets/m68k-amigaos/lib/
  endif

  AFLAGS        = -I$(NDK_ASM_INCLUDE) -quiet -phxass                  \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_VERSION=$(LIB_VERSION)  \
                  -DLIB_REVISION=$(LIB_REVISION)                       \
                  -Fhunk -o
  CFLAGS        = -O2 -c -cpu=68$(LIB_CPU)                             \
                  -I$(CAMD_INCLUDE) -I$(HDIR) -I$(NDK_C_INCLUDE)       \
                  -D__NOLIBBASE__ -D$(LIB_LOG)                         \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_DATE=__AMIGADATE__      \
                  -DLIB_VERSION=$(LIB_VERSION)                         \
                  -DLIB_REVISION=$(LIB_REVISION) -DLIB_CPU=$(LIB_CPU)  \
                  -DLIB_COMPILER=VBCC -DLIB_HOST=$(LIB_HOST)           \
                  -o
  LFLAGS        = -bamigahunk -x -s -mrel -Cvbcc -Bstatic -nostdlib -o
  LFLAGS1       =
  LFLAGST1      = $(LDIR)startup.o
  LFLAGST2      = $(LDIR)auto.lib $(LDIR)vc.lib
  # add -v below to see what vbcc does under the hood :)
  CC            = vc +aos68k
  AS            = vasmm68k_mot
  LD            = vc +aos68k
else ifdef USEGCC

  CURRENTDATE   = $(shell date +"(\"%d.%m.%y\")")
  AFLAGS        = -I$(NDK_ASM_INCLUDE) -quiet -phxass                  \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_VERSION=$(LIB_VERSION)  \
                  -DLIB_REVISION=$(LIB_REVISION)                       \
                  -Fhunk -o
  CFLAGS        = -O2 -c -mcpu=68$(LIB_CPU)                            \
                  -I$(CAMD_INCLUDE) -I$(HDIR) -I$(NDK_C_INCLUDE)       \
                  -D__NOLIBBASE__ -D$(LIB_LOG) -D_M68$(LIB_CPU)=1      \
                  -DLIB_FILE=$(LIB_FILE) -DLIB_DATE='$(CURRENTDATE)'   \
                  -DLIB_VERSION=$(LIB_VERSION)                         \
                  -DLIB_REVISION=$(LIB_REVISION) -DLIB_CPU=$(LIB_CPU)  \
                  -DLIB_COMPILER=GCC650 -DLIB_HOST=$(LIB_HOST)         \
                  -o
  LFLAGS        = -b amiga -m amiga -Bstatic -o
  CC            = m68k-amigaos-gcc
  AS            = vasmm68k_mot
  LD            = m68k-amigaos-ld
else
  AFLAGS        = RESETOPTIONS DEFINE=__NOLIBBASE__ DEF LIB_HOST=$(LIB_HOST)   \
                  DEF LIB_FILE=$(LIB_FILE) DEF LIB_VERSION=$(LIB_VERSION)      \
                  DEF LIB_REVISION=$(LIB_REVISION)                             \
                  IDIR=$(CAMD_INCLUDE) IDIR=NDK_3.2:Include_I IDIR=$(HDIR)     \
                  OBJNAME

  CFLAGS        = RESETOPTIONS                                                 \
                  PARAMETERS=REGISTER DATA=FAR CODE=FAR                        \
                  NOSTACKCHECK NOCHECKABORT NOICONS                            \
                  STRINGMERGE UNSIGNEDCHAR CPU=68$(LIB_CPU)                    \
                  OPTIMIZE OPTIMIZERGLOBAL OPTIMIZERINLINE OPTIMIZERINLOCAL    \
                  OPTIMIZERLOOP OPTIMIZERPEEPHOLE OPTIMIZERSCHEDULE            \
                  IDIR=$(CAMD_INCLUDE) IDIR=$(NDK_C_INCLUDE) IDIR=$(HDIR)      \
                  DEF __NOLIBBASE__ DEF $(LIB_LOG)                             \
                  DEF LIB_FILE=$(LIB_FILE) DEF LIB_DATE=__AMIGADATE__          \
                  DEF LIB_VERSION=$(LIB_VERSION)                               \
                  DEF LIB_REVISION=$(LIB_REVISION) DEF LIB_CPU=$(LIB_CPU)      \
                  DEF LIB_COMPILER=SAS/C DEF LIB_HOST=$(LIB_HOST)              \
                  OBJNAME

  LFLAGS        = NOICONS SMALLDATA SMALLCODE STRIPDEBUG \
                  TO 
  LFLAGS1       = FROM
  LFLAGST1      = LIB:c.o
  LFLAGST2      = LIBRARY LIB:sc.lib LIB:amiga.lib
  CC            = $(RUNNER) sc
  AS            = $(RUNNER) sc
  LD            = $(RUNNER) slink
  FD            = $(RUNNER) sc:c/fd2pragma
endif

##################################

.PHONY: all install test support INCLUDES FOLDERS clean dist-clean dist

all: FOLDERS $(LIB_FILE_DEST)

ECHO:
	@echo "C-sources: "$(C_SRCS)
	@echo "ASM-sources: "$(A_SRCS)
	@echo "USEVBCC: "$(USEVBCC)

install: all
	$(INSTALL0)
	$(INSTALL1)

clean-intermediate:
	-$(RM) $(BDIR) $(RM_SUFFIX)

clean: clean-intermediate
	-$(RM) $(DDIR) adf $(RM_SUFFIX)
	-$(RM) support/$(WILDCARD).o

dist-clean: clean
	make -f Makefile-Includes clean

dist: all
	$(LHA) a target/CAMDbin.lha target/$(WILDCARD)

INCLUDES:
	make -f Makefile-Includes all 

FOLDERS:
	-@$(MKDIR) $(DDIR) $(MKDIR_SUFFIX)
	-@$(MKDIR) $(BDIR) $(MKDIR_SUFFIX)

$(LIB_FILE_DEST): $(LIB_OBJS)
	$(LD) $(LFLAGS) $@ $(LFLAGS1) $^

###############################################################################

$(BDIR)%-$(LIB_CPU)-$(LIB_LOG).o: $(SDIR)%.c $(HDIR)*
	$(CC) $(CFLAGS) $@ $<

$(BDIR)%-$(LIB_CPU)-$(LIB_LOG).o: $(SDIR)%.asm $(HDIR)*
	$(AS) $(AFLAGS) $@ $<

###############################################################################

test: test_amigus_channels test_camd_interpreter

test_amigus_channels: FOLDERS $(LIB_OBJS)
	@echo " "
	$(CC) $(CFLAGS) test/$@.o test/$@.c
	$(LD) $(LFLAGS) test/$@ $(LFLAGS1) $(LFLAGST1) test/$@.o \
            $(LFLAGST2)
	@echo " "
	$(RUNNER) test/$@
	-@$(RM) test/$@ test/$@.o $(RM_SUFFIX)

test_camd_interpreter: FOLDERS $(LIB_OBJS)
	@echo " "
	$(CC) $(CFLAGS) test/$@.o test/$@.c
	$(LD) $(LFLAGS) test/$@ $(LFLAGS1) $(LFLAGST1) test/$@.o \
            $(LFLAGST2)
	@echo " "
	$(RUNNER) test/$@
	-@$(RM) test/$@ test/$@.o $(RM_SUFFIX)

###############################################################################

support: FOLDERS get_mem_log
#camd_lib_check

get_mem_log:
	$(CC) $(CFLAGS) support/$@.o support/$@.c
	$(LD) $(LFLAGS) target/$@ $(LFLAGS1) $(LFLAGST1) support/$@.o $(LFLAGST2)
	-cp target/$@ ~/Documents/FS-UAE/Shared/CAMD/GetCamdMemLog
	-curl --netrc --upload-file target/$@       ftp://192.168.0.4/cf0/Expansion/AmiGUS/debug/GetCamdMemLog
	-curl --netrc --upload-file target/$@       ftp://192.168.0.12/sda4/Expansion/AmiGUS/debug/GetCamdMemLog
	-curl --netrc --upload-file target/$@       ftp://192.168.0.120/sda0/Expansion/AmiGUS/debug/GetCamdMemLog

camd_lib_check:
	$(CC) $(CFLAGS) support/$@.o support/$@.c
	$(LD) $(LFLAGS) target/$@ $(LFLAGS1) $(LFLAGST1) support/$@.o $(LFLAGST2)
	-cp target/$@ ~/Documents/FS-UAE/Shared/CAMD/
	-curl --netrc --upload-file target/$@       ftp://192.168.0.4/cf0/Expansion/AmiGUS/debug/
	-curl --netrc --upload-file target/$@       ftp://192.168.0.12/sda4/Expansion/AmiGUS/debug/
	-curl --netrc --upload-file target/$@       ftp://192.168.0.120/sda0/Expansion/AmiGUS/debug/

###############################################################################

/*
 * This file is part of the AmiGUS CAMD MIDI driver.
 *
 * AmiGUS CAMD MIDI driver is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation, version 3 of the License only.
 *
 * AmiGUS CAMD MIDI driver is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with AmiGUS CAMD MIDI driver.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef AMIGUS_CAMD_H
#define AMIGUS_CAMD_H

#include <amigus/amigus.h>
#include <dos/dos.h>

#include "amigus_channels.h"
#include "compiler_extras.h"

/******************************************************************************
 * Define the driver's properties here,
 * will be used in camd_amigus.c.
 *****************************************************************************/

#define STR_VALUE(x)      #x
#define STR(x)            STR_VALUE(x)

#define LIBRARY_NAME      STR( LIB_FILE )
#define LIBRARY_VERSION   LIB_VERSION
#define LIBRARY_REVISION  LIB_REVISION
#define LIBRARY_IDSTRING  STR( LIB_FILE )" "                         \
                          STR( LIB_VERSION )".00"STR( LIB_REVISION ) \
                          " "LIB_DATE" "STR( LIB_CPU )" "            \
                          STR( LIB_COMPILER )" "STR( LIB_HOST )

/*
 * Minimum firmwares required to use this version of the CAMD MIDI driver,
 * e.g. the WaveTable part's timer was problematic before.
 */
#define AMIGUS_CAMD_MIN_FIRMWARE         ( ( 2026 << 20 ) /* year   */ \
                                         + (    3 << 16 ) /* month  */ \
                                         + (   24 << 11 ) /* day    */ \
                                         + (    9 <<  6 ) /* hour   */ \
                                         + (   20 <<  0 ) /* minute */ )

#define AMIGUS_MINI_CAMD_MIN_FIRMWARE    ( ( 2026 << 20 ) /* year   */ \
                                         + (   12 << 16 ) /* month  */ \
                                         + (   13 << 11 ) /* day    */ \
                                         + (   18 <<  6 ) /* hour   */ \
                                         + (   45 <<  0 ) /* minute */ )

/*
 * If logging to memory is activated, this is used to mark the start
 * of the log memory. And as 1 pointer to this marker, 1 pointer to the
 * library file name and 1 more pointer to the marker are used, the full
 * start marker is not even in the library, no need to unload the library
 * so even with library in memory it should unique in memory.
 */
#define AMIGUS_MEM_LOG_BORDERS      "********************************"

/*
 * Size of the buffer used for loading samples from disk to RAM or AmiGUS.
 */
#define AMISF_SAMPLE_BUFFER_SIZE         4096

/*
 * Size of the buffer used for the file path to the .AmiSF sound font file.
 */
#define AMISF_PATH_BUFFER_SIZE           256


/******************************************************************************
 * CAMD MIDI driver replacement forward declarations
 *****************************************************************************/

 /**
 * CAMD internal function,
 * to be called when hardware can send another byte of data.
 * See driver.doc, line 137.
 *
 * The instance of this function should be called whenever the hardware is
 * ready to accept another outgoing byte.
 * Requires to be called with the userdata sent when the driver port was
 * opened.
 *
 * @param userdata userdata as passed to OpenPort().
 *
 * @return Values in both  (!!!!) d0 and d1;
 *         d0 - Bits 0-7 contain data to be transmitted,
 *         d1 - FALSE if there is more data pending,
 *              TRUE if buffer is empty.
 *                If so, the driver shall not request further data and
 *                go sleep until CAMD is calling ActivateXMit().
 */
typedef ULONG ( * __ASM__ TransmitFunctionType )(
  __REG__( a2, APTR userdata ));

/**
 * CAMD internal function,
 * to be called when hardware received a new byte of data.
 * See driver.doc, line 129.
 *
 * The instance of this function should be called whenever the hardware has
 * received a new a new byte of incoming data.
 *
 * @param input Bits 0-7 are the received byte of data,
 *              bits 8-14 shall be ignored,
 *              bit 15 to be set if there was an overflow error
 *              and data was lost.
 * @param userdata userdata as passed to OpenPort().
 */
typedef VOID ( * __ASM__ ReceiveFunctionType )(
  __REG__( d0, UWORD input ),
  __REG__( a2, APTR userdata ));

/******************************************************************************
 * Library base structure
 *****************************************************************************/

/**
 * Private AmiGUS CAMD MIDI library base structure.
 *
 * There is no public one, pointers to libraries opened, interrupts,
 * list of client handles, logs. Nothing to play around with.
 */
struct AmiGUS_CAMD {

  /* AmiGUS specific member variables */
  APTR                          agb_CardBase;      // WaveTable base address
  struct AmiGUS               * agb_AmiGUS;        // AmiGUS card handle

  struct Process              * agb_MainProcess;
  struct Process              * agb_WorkerProcess;
  struct MsgPort              * agb_WorkerPort;
  LONG                          agb_WorkerReady;
  BYTE                          agb_MainSignal;
  BYTE                          agb_WorkerWorkSignal;
  BYTE                          agb_WorkerStopSignal;

  BYTE                          agb_ShowProgressDialog; // TODO: make disable-able
  struct ProgressDialog       * agb_ProgressDialog;

  UBYTE                         agb_SampleBuffer[ AMISF_SAMPLE_BUFFER_SIZE ];
  BYTE                          agb_AmiSfPath[ AMISF_PATH_BUFFER_SIZE ];
  ULONG                         agb_AmiSfMode;
  struct AmiSF                * agb_AmiSf;

  ULONG                         agb_NextAmiGusChannelUsageId;

  struct MidiChannelState       agb_MidiChannelState[ 16 ];
  struct AmiGusChannelState     agb_AmiGusChannelState[ 32 ];

  /* CAMD pointers */
  TransmitFunctionType          agb_TransmitFunction;
  ReceiveFunctionType           agb_ReceiveFunction;
  APTR                          agb_CAMD_userdata;

  ULONG                         agb_LogMinute;        // Minute the log occoured
  BPTR                          agb_LogFile;       // Debug log file handle
  APTR                          agb_LogMem;        // Debug log memory blob
};

/*
 * All libraries' base pointers used by the CAMD MIDI driver library.
 */
extern struct Library           * AmiGUS_Base;
extern struct AmiGUS_CAMD       * AmiGUS_CAMD_Base;
extern struct DosLibrary        * DOSBase;
extern struct IntuitionBase     * IntuitionBase;
extern struct ExecBase          * SysBase;
/*
 * And some reaction classes for ProgressDialogs:
 */
extern struct ClassLibrary      * FuelGaugeBase;
extern struct ClassLibrary      * LabelBase;
extern struct ClassLibrary      * LayoutBase;
extern struct ClassLibrary      * WindowBase;

#endif /* AMIGUS_CAMD_H */

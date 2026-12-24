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

#include <exec/types.h>
#include <devices/timer.h>
#include <exec/alerts.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/timer.h>

#include "amigus_camd.h"
#include "debug.h"
#include "errors.h"
#include "support.h"

#ifndef IDCMP_GADGETUP
#define IDCMP_GADGETUP 0x00000040
#endif /* IDCMP_GADGETUP */

// In all NDKs >= 2.0/v36 this is the NDK version:
#ifndef INCLUDE_VERSION
// If it is missing somebody tries building with NDK 1.3/v34.
// So apply the patches to make this compile in NDK1.3:
#define AN_Unknown                0x35000000
#define AO_Unknown                0x00008035

#define AlertCompat( x )          Alert( x, NULL )

#else

#define AlertCompat( x )          Alert( x )

#endif

/**
 * Type for error message declarations.
 */
struct ErrorMessage {
  ULONG iError;    // Unique error code/ID/number from TErrorCodes.
  UBYTE * iMessage; // Message to show.
  UBYTE * iButton;  // Text for the button to close the dialog.
};

/**
 * Mapping between error code, error message and button label.
 */
struct ErrorMessage errors[] = {
  { ENoError, "", "" },

  /* Insert errors below. */
  { EWrongDriverCPUVersion, "Wrong driver CPU version for your machine.", "Hmpf" },
  { ELibraryBaseInconsistency, "Library memory somehow damaged, expecting a crash soon.", "Have a nice day!" },

  { EOpenDosBase, "Can not open dos.library.", "What the ...?" },
  { EOpenIntuitionBase, "Can not open intuition.library.", "What the ...?" },
  { EOpenAmiGusBase, "Can not open amigus.library.", "Oh No!" },

  { EOpenFuelBase, "Showing no progress bar - fuelgauge.gadget from ClassAct/ReAction missing.", "Will search myself." },
  { EOpenLabelBase, "Showing no progress bar - label.image from ClassAct/ReAction missing.", "Will find it!" },
  { EOpenLayoutBase, "Showing no progress bar - layout.gadget from ClassAct/ReAction missing.", "Searching..." },
  { EOpenWindowBase, "Showing no progress bar - window.class from ClassAct/ReAction missing.", "Turning off" },

  { EOpenLogFile, "Can not create log file RAM:AmiGUS-CAMD.log.", "Oops!" },
  { EAllocateLogMem, "Can not allocate memory blob for extra-dirty logging.", "Meh." },
  { EAllocateAmiGUSCAMDBase, "No base struct - out of memory!", "Shit!" },

  { EAmiSfPathNotSet, "AmiSF path not configured!", "Will fix" },

  { EAmiGUSNotFound, "AmiGUS card not found.", "Read?" },
  { EAmiGUSFirmwareOutdated, "AmiGUS card firmware outdated.", "Will update, promised!" },

  { AmiGUS_WavetableInUse, "AmiGUS wavetable part is in use by another driver.", "Oops." },
  { AmiGUS_InterruptInstallFailed, "AmiGUS interrupt could not be installed.", "Pity!" },
  /* Insert errors above. */

  { EUnknownError, "Unknown error.", "Shit!" }
};

/******************************************************************************
 * Error messaging - private functions.
 *****************************************************************************/

/**
 * Shows a(n error) message in a dialog window.
 * Here: OS1.3 / v34 compatible.
 *
 * @param title Title bar text to show atop the window.
 * @param message Message text to show in the window.
 * @param button Button text for the only button in the window.
 * @param error ID or number of the error message for easy communication.
 *              Ignored in v34 - not worth another RawDoFormat,
 *              at least for the time being.
 */
VOID ShowError_v34( STRPTR title, STRPTR message, STRPTR button, LONG error ) {

  struct IntuiText body;
  struct IntuiText negative;
  struct Window * window;

  LOG_V(( "V: Using V34 requester\n" ));
  body.BackPen = 0;
  body.FrontPen = 2;
  body.DrawMode = 0;
  body.ITextFont = NULL;
  body.LeftEdge = 8;
  body.TopEdge = 5;
  body.IText = message;
  body.NextText = NULL;

  negative.BackPen = 0;
  negative.FrontPen = 2;
  negative.DrawMode = 0;
  negative.ITextFont = NULL;
  negative.LeftEdge = 6;
  negative.TopEdge = 3;
  negative.IText = button;
  negative.NextText = NULL;

  window = BuildSysRequest(
    ( struct Window * ) NULL,         // parent Window
    ( struct IntuiText * ) &body,     // body IntuiText
    ( struct IntuiText * ) NULL,      // positive IntuiText
    ( struct IntuiText * ) &negative, // negative IntuiText
    ( ULONG ) IDCMP_GADGETUP,         // flags
    ( UWORD ) 640,                    // width
    ( UWORD ) 50                      // height
  );
  SetWindowTitles( window, title, NULL /*"screen title"*/ );
  Wait( 1L << window->UserPort->mp_SigBit );
  FreeSysRequest( window );
}

/**
 * Shows a(n error) message in a dialog window.
 * Here: OS1.3 / v34 compatible.
 *
 * @param title Title bar text to show atop the window.
 * @param message Message text to show in the window.
 * @param button Button text for the only button in the window.
 * @param error ID or number of the error message for easy communication.
 */
VOID ShowError_v36( STRPTR title, STRPTR message, STRPTR button, LONG error ) {

#ifdef INCLUDE_VERSION
  struct EasyStruct req;

  LOG_V(( "V: Using V36 requester\n" ));
  req.es_StructSize = sizeof( struct EasyStruct );
  req.es_Flags = 0;
  req.es_Title = title;
  req.es_TextFormat = "Error %ld : %s";
  req.es_GadgetFormat = button;

  EasyRequest( NULL, &req, NULL, error, message );
#endif
}

/******************************************************************************
 * Error messaging - public functions.
 *****************************************************************************/
 
VOID DisplayError( ULONG error ) {

  ULONG i = ENoError;

  if ( !error ) {
    return;
  }

  while (( error != errors[ i ].iError ) &&
         ( EUnknownError != errors[ i ].iError )
        ) {
    i++;
  }

  if ( IntuitionBase ) {

    STRPTR title = STR( LIB_FILE );
    STRPTR message = errors[ i ].iMessage;
    STRPTR button = errors[ i ].iButton;
#ifdef INCLUDE_VERSION
    if ( 36 > IntuitionBase->LibNode.lib_Version ) {
#endif

      ShowError_v34( title, message, button, error );

#ifdef INCLUDE_VERSION
    } else {

      ShowError_v36( title, message, button, error );
    }
#endif
  } else {

    AlertCompat( AN_Unknown | AG_OpenLib | AO_Unknown );
  }
  LOG_E(( "E: AmiGUS %ld - %s\n", error, errors[ i ].iMessage ));
}

struct MsgPort * CreatePort( BYTE * name, LONG priority ) {

  struct MsgPort * result;
  BYTE signal = AllocSignal( -1L );

  if ( -1 == signal ) {

    return NULL;
  }

  result = ( struct MsgPort * ) AllocMem( sizeof( struct MsgPort ),
                                          MEMF_PUBLIC | MEMF_CLEAR );
  if ( !result ) {

    FreeSignal( signal );
    return NULL;
  }
  result->mp_Node.ln_Name = name;
  result->mp_Node.ln_Pri  = priority;
  result->mp_Node.ln_Type = NT_MSGPORT;
  result->mp_Flags        = PA_SIGNAL;
  result->mp_SigBit       = signal;
  result->mp_SigTask      = ( struct Task * ) FindTask( 0 ); // Current task!
  if ( name ) {

    AddPort(result);

  } else {

    NEW_LIST( &( result->mp_MsgList ));
  }
  return result;
}

VOID DeletePort( struct MsgPort * port ) {

  if ( !port ) {

    return;
  }
  if ( port->mp_Node.ln_Name ) {

    RemPort(port);
  }
  if (( port->mp_Flags & PF_ACTION ) == PA_SIGNAL ) {

    FreeSignal( port->mp_SigBit );
    port->mp_Flags = PA_IGNORE;
  }
  FreeMem( port, sizeof( struct MsgPort ));
}

/******************************************************************************
 * AmigaOS library loading helpers - public functions.
 *****************************************************************************/

ULONG OpenLib( struct Library ** library,
               STRPTR name,
               ULONG version,
               ULONG error ) {

  *library = OpenLibrary( name, version );
  if ( *library ) {

    return ENoError;
  }

  DisplayError( error );
  return error;
}

VOID CloseLib( struct Library ** library ) {

  if (( library ) && ( *library )) {

    CloseLibrary( *library );
    *library = NULL;
  }
}
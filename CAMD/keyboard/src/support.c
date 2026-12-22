/*
 * This file is part of the CAMD keyboard.
 *
 * CAMD keyboard is free software: you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation, version 3 of the License only.
 *
 * CAMD keyboard is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with CAMD keyboard.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */

#include <exec/types.h>
#include <devices/timer.h>
#include <exec/alerts.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/timer.h>

#include "camd_keyboard.h"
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
  UBYTE* iMessage; // Message to show.
  UBYTE* iButton;  // Text for the button to close the dialog.
};

/**
 * Mapping between error code, error message and button label.
 */
struct ErrorMessage errors[] = {
  { ENoError, "", "" },

  /* Insert errors below. */
  /* Global errors 1-99 */
  { EWrongDriverCPUVersion, "Wrong driver CPU version for your machine.", "Hmpf" },
  { EOpenCamdBase, "Can not open camd.library.", "What the ...?" },
  { EOpenDosBase, "Can not open dos.library.", "What the ...?" },
  { EOpenGfxBase, "Can not open graphics.library.", "What the ...?" },
  { EOpenIntuitionBase, "Can not open intuition.library.", "What the ...?" },
  { EOpenUtilityBase, "Can not open utility.library.", "What the ...?" },
  { EOpenDiskfontBase, "Can not open diskfont.library", "What the ...?" },

  { EOpenLogFile, "Can not create log file RAM:CAMD-KEYS.log.", "Oops!" },
  { EAllocateLogMem, "Can not allocate memory blob for extra-dirty logging.", "Meh." },

  { EAllocateAmiGUSCAMDToolBase, "No base struct - out of memory!", "Shit!" },

  /* Missing implementation 100-199*/

  /* Hardware errors 200-299 */
  { EAmiGUSNotFound, "AmiGUS card not found.", "Read?" },
  { EAmiGUSDetectError, "AmiGUS card detection mess.", "Damn!" },
  { EAmiGUSFirmwareOutdated, "AmiGUS card firmware outdated.", "Will update, promised!" },

  /* UI / ReAction related errors 300-399 */
  { EOpenButtonBase, "Can not load gadgets/button.gadget.", "Fixing ReAction setup!" },
  { EOpenChooserBase, "Can not load gadgets/chooser.gadget.", "Fixing ReAction setup!" },
  { EOpenIntegerBase, "Can not load gadgets/integer.gadget.", "Fixing ReAction setup!" },
  { EOpenLabelBase, "Can not load images/label.image.", "Fixing ReAction setup!" },
  { EOpenLayoutBase, "Can not load gadgets/layout.gadget.", "Fixing ReAction setup!" },
  { EOpenListBrowserBase, "Can not load gadgets/listbrowser.gadget.", "Fixing ReAction setup!" },
  { EOpenScrollerBase, "Can not load gadgets/scroller.gadget.", "Fixing ReAction setup!" },
  { EOpenSliderBase, "Can not load gadgets/slider.gadget.", "Fixing ReAction setup!" },
  { EOpenWindowBase, "Can not load window.class.", "Fixing ReAction setup!" },

  { EInitClavierGadgetClass, "Can not initialize ClavierGadget!", "Whuzz?" },

  /* CAMD related errors 400-499 */
  { EInvalidCamdVersion, "Unfortunately, only the old CAMD 37.x is supported.", "Sorry" },
  { EMidiInSignalFailed, "Cannot allocate MIDI-IN signal.", "Hm!" },
  { ENoCamdOutputs, "Cannot find usable CAMD outputs.", "Oh no!" },
  { ENoMidiNodes, "Cannot find desired CAMD node.", "Search manually!" },
  { ECreateMidi, "Cannot open CAMD MIDI.", "What now?" },
  { EAddMidiLink, "Cannot open CAMD MIDI-OUT.", "Irgs" },

  /* Insert errors above. */

  { EUnknownError, "Unknown error.", "Shit!" }
};

/******************************************************************************
 * List / MinList helper functions.
 *****************************************************************************/

struct Node * NodeAtIndex( struct List * list, const LONG index ) {

  struct Node * node;
  LONG i = -1;
  FOR_LIST( list, node, struct Node * ) {
    ++i;
    if ( index == i ) {

      return node;
    }
  }
  return NULL;
}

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

    STRPTR title = STR( APP_FILE );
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

/******************************************************************************
 * String helpers - public functions.
 *****************************************************************************/

LONG C_strlen( STRPTR string ) {

  LONG length = 0;
  while ( string[ length ]) {

    ++length;
  } 
  return length;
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

ULONG OpenLibContainer( struct OpenLibContainer * container ) {

  return OpenLib( container->olc_Base,
                  container->olc_Name,
                  container->olc_Version,
                  container->olc_Error );
}

VOID CloseLib( struct Library ** library ) {

  if (( library ) && ( *library )) {

    CloseLibrary( *library );
    *library = NULL;
  }
}

VOID CloseLibContainer( struct OpenLibContainer * container ) {

  if ( container ) {

    CloseLib( container->olc_Base );
  }
}

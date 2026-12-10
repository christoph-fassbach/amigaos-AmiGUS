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

#include <exec/interrupts.h>
#include <hardware/intbits.h>

#include <proto/exec.h>

#include "amigus_camd.h"
#include "amigus_hardware.h"
#include "compiler_extras.h"
#include "debug.h"
#include "interrupt.h"

LONG __ASM__ HandleInterrupt( __REG__( a0, APTR data )) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_AmiGUS->agus_WavetableBase;
  LONG result = 0;
  BYTE voice;
  WORD block;

  for ( block = 0; block <= 3; ++block ) {

    const ULONG controlAddress = block << 1;
    const ULONG enableAddress = AMIGUS_WT_INT_BLK_0_ENABLE + ( block << 1 );

    const UWORD control = ReadReg16( card, controlAddress );
    const UWORD enable = ReadReg16( card, enableAddress );
    UWORD status = enable & control;

    if ( !( status )) {

      continue;
    }

    LOG_INT(( "INT: Block %ld, control 0x%04lx, enable 0x%04lx\n",
              block, control, enable ));

    if ( 0 == block ) {
      if ( AMIGUS_WT_INT_F_BLK_0_TIMER & status ) {

        // Handle the INT as needed
        ++base->agb_LogMinute;

        LOG_INT(( "INT: Timer fired for min %ld remaining 0x%08lx\n",
                  base->agb_LogMinute,
                  ReadReg32( base->agb_CardBase, AMIGUS_WT_TIMER_READ )));

        // Take care of return value
        result = 1;
      }
      if ( AMIGUS_WT_INT_F_BLK_0_ADDR_END & status ) {

        // Handle the INT as needed
        LOG_INT(( "INT: Ignoring sample RAM addr overflow for now\n" ));

        // Take care of return value
        result = 1;
      }
      WriteReg16( card,
                  controlAddress,
                  AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_BLK_0_TIMER 
                                     | AMIGUS_WT_INT_F_BLK_0_ADDR_END );
    }

    // Just ignore all other crap potentially left. :)
    status &= AMIGUS_WT_INT_F_ALL_VOICES_MASK;
    voice = block << 3;

    if ( status ) {

      // Delete control flags bringing us here, and only those.
      WriteReg16( card, controlAddress, AMIGUS_INT_F_CLEAR | status );

      do {
        if ( status & 0x0001 ) {

          // Handle the INT as needed
          LOG_INT(( "INT: Voice %02ld ended.\n", voice ));

          // TODO: Free voice here!
        }

        // Prepare next state of loop
        status >>= 1;
        ++voice;
      } while ( status );

      // Take care of return value
      result = 1;
    }
    LOG_INT(( "INT: Max voice considered %ld.\n", voice ));
  }

  return result;
}

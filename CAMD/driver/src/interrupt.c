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

  const UWORD control = ReadReg16( card, AMIGUS_WT_INT_BLK_0_CONTROL );
  const UWORD enable = ReadReg16( card, AMIGUS_WT_INT_BLK_0_ENABLE ); // Not readable!
  const UWORD status = enable & control;

  if ( AMIGUS_WT_INT_F_BLK_0_TIMER & status ) {

    ++base->agb_LogMinute;

    LOG_INT(( "INT: Timer fired for min %ld remaining 0x%08lx, "
              "control 0x%04lx, enable 0x%04lx\n",
              base->agb_LogMinute,
              ReadReg32( base->agb_CardBase, AMIGUS_WT_TIMER_READ ),
              control, enable ));
    WriteReg16( card, AMIGUS_WT_INT_BLK_0_CONTROL, status );

    result = 1;
  }

#if 0
  for ( controlOffset = AMIGUS_WT_INT_BLK_0_CONTROL;
        AMIGUS_WT_INT_BLK_3_CONTROL >= controlOffset;
        controlOffset += sizeof( UWORD )) {

    const ULONG block = controlOffset >> 1;
    const UWORD control = ReadReg16( card, controlOffset );
    /*
    TODO: Z2 needs a firmware fix - interrupt enable register cannot be read!
    const ULONG enableOffset = controlOffset
                               + AMIGUS_WT_INT_BLK_0_ENABLE
                               - AMIGUS_WT_INT_BLK_0_CONTROL;
    const UWORD enable = ReadReg16( card, enableOffset );
    */
    UWORD status = /* enable & */ control;
    UBYTE voice = ( UBYTE )( block << 3 );

    // Delete the interrupt flags ASAP from the AmiGUS
    WriteReg16( card, controlOffset, control );

    if ( AMIGUS_WT_INT_F_BLK_0_TIMER & status ) {

      // Prepare next state of loop
      status &= ~AMIGUS_WT_INT_F_BLK_0_TIMER;

      // Handle the INT as needed
      ++base->agb_LogMinute;
      LOG_I(( "I: Timer fired, min %ld remaining 0x%08lx\n",
              base->agb_LogMinute,
              ReadReg32( base->agb_CardBase, AMIGUS_WT_TIMER_READ )));

      // Take care of return value
      result = 1;
    }

    if ( AMIGUS_WT_INT_F_BLK_0_ADDR_END & status ) {

      // Prepare next state of loop
      status &= ~AMIGUS_WT_INT_F_BLK_0_ADDR_END;

      // Handle the INT as needed
      LOG_INT(( "INT: Ignoring sample RAM addr overflow for now\n" ));

      // Take care of return value
      result = 1;
    }

    if ( status ) {

      LOG_INT(( "INT: status %04lx block %ld voice %ld\n", status, block, voice ));
    }

    while ( status ) {

      if ( status & 0x0001 ) {

        // Handle the INT as needed
        LOG_INT(( "INT: Voice %02ld ended.\n", voice ));

        // Disable Voice DMA - yep,
        // this may collide with Play/Stop in amigus_wavetable.c
        WriteReg16( card, AMIGUS_WT_VOICE_NUMBER, voice );
        WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, 0 );
        // TODO: Free voice here!

        // Take care of return value
        result = 1;
      }

      // Prepare next state of loop
      status >>= 1;
      ++voice;
    }
  }
#endif

  return result;
}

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

  return result;
}

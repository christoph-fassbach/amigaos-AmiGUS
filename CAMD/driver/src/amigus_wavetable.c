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

#include "amigus_camd.h"
#include "amigus_hardware.h"
#include "amigus_wavetable.h"
#include "debug.h"
#include "errors.h"
#include "support.h"

/******************************************************************************
 * Wavetable convenience functions - public function definitions.
 *****************************************************************************/

VOID InitAmiGus( VOID ) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_CardBase;
  WORD i;

  // Clear WaveTable RAM FIFO Logic
  WriteReg16( card, AMIGUS_WT_RESET, AMIGUS_WT_F_RESET_STROBE );

  // Flush all WaveTable voices
  for ( i = 0; i < 32; ++i ) {

    WriteReg16( card, AMIGUS_WT_VOICE_NUMBER, i );
    WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, AMIGUS_WT_F_CONTROL_ALL_OFF );
    WriteReg32( card, AMIGUS_WT_VOICE_START_32BIT, 0x00000000 );
    WriteReg32( card, AMIGUS_WT_VOICE_LOOP_32BIT, 0x00000000 );
    WriteReg32( card, AMIGUS_WT_VOICE_END_32BIT, 0x00000000 );
    WriteReg16( card, AMIGUS_WT_VOICE_VOLUME_LEFT, 0x0000 );
    WriteReg16( card, AMIGUS_WT_VOICE_VOLUME_RIGHT, 0x0000 );
  }

  // Set master volume
  WriteReg16( card, AMIGUS_WT_MASTER_VOLUME_LEFT, 0xffff );
  WriteReg16( card, AMIGUS_WT_MASTER_VOLUME_RIGHT, 0xffff );

  // Disable wavetable Interrupts
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_0_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_BLK_0_TIMER
                                 | AMIGUS_WT_INT_F_BLK_0_ADDR_END
                                 | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_1_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_2_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_3_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );

  // Stop the timer
  WriteReg16( card,
              AMIGUS_WT_TIMER_CONTROL,
              AMIGUS_TIMER_STOP );
  // Clear left over timer interrupt status flags
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_0_CONTROL,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_BLK_0_TIMER );
  // Continoues mode - set reload, then start timer
  WriteReg32( card,
              AMIGUS_WT_TIMER_RELOAD,
              SECONDS_PER_MINUTE * AMIGUS_TIMER_CLOCK );
  WriteReg16( card,
              AMIGUS_WT_TIMER_CONTROL,
              AMIGUS_TIMER_START | AMIGUS_TIMER_CONTINOUS );
  // Enable interrupt for timer again
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_0_ENABLE,
              AMIGUS_INT_F_SET | AMIGUS_WT_INT_F_BLK_0_TIMER );

  LOG_V(( "V: Wavetable @ 0x%08lx init'ed\n", card ));
}

VOID DisposeAmiGus( VOID ) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_CardBase;
  WORD i;

  // Flush all WaveTable voices
  for ( i = 0; i < 32; ++i ) {

    WriteReg16( card, AMIGUS_WT_VOICE_NUMBER, i );
    WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, AMIGUS_WT_F_CONTROL_ALL_OFF );
  }

  // Stop timer
  WriteReg16( card,
              AMIGUS_WT_TIMER_CONTROL,
              AMIGUS_TIMER_STOP );
  // Disable all interrupts
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_0_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_BLK_0_TIMER
                                 | AMIGUS_WT_INT_F_BLK_0_ADDR_END
                                 | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_1_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_2_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_3_ENABLE,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  // Clear all left over interrupt status flags
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_0_CONTROL,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_BLK_0_TIMER
                                 | AMIGUS_WT_INT_F_BLK_0_ADDR_END
                                 | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_1_CONTROL,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_2_CONTROL,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
  WriteReg16( card,
              AMIGUS_WT_INT_BLK_3_CONTROL,
              AMIGUS_INT_F_CLEAR | AMIGUS_WT_INT_F_ALL_VOICES_MASK );
}

VOID LoadAmiGusWavetableSample( ULONG * source, ULONG target, ULONG size ) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_AmiGUS->agus_WavetableBase;
  ULONG i;

  if ( 0x00000003 & size ) {

    LOG_E(( "E: Loading sample will go sideways... "
            "size is %ld BYTEs, needs to be ULONGs!\n",
            size ));
  }
  size >>= 2;
  if ( 0xFF000001 & target ) {

    LOG_E(( "E: Loading sample will go sideways... "
            "target is 0x%08lx, needs to be UWORDs!\n",
            target ));
    target &= 0x00FFFFFE;
  }

  WriteReg32( card, AMIGUS_WT_ADDRESS_32BIT, target );
  for ( i = 0; i < size; ++i ) {

    ULONG data = source[ i ];
    WriteReg32( card, AMIGUS_WT_DATA_32BIT, data );
    if (( 10 > i ) || ( size - 10 < i )) {
      LOG_V(( "V: %ld = 0x%08lx\n", i, data ));
    }
  }
  LOG_D(( "D: Copied %ld LONGs to 0x%08lx\n", i, target ));
}

VOID StartAmiGusWavetablePlayback( UBYTE voice,
                                   ULONG startOffset,
                                   ULONG loopOffset,
                                   ULONG endOffset,
                                   ULONG playbackRate,
                                   UWORD leftVolume,
                                   UWORD rightVolume,
                                   UWORD playbackFlags,
                                   UWORD attack,
                                   UWORD decay,
                                   UWORD sustain,
                                   UWORD release ) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_CardBase;
  const UWORD startFlags = AMIGUS_WT_F_CONTROL_START
              | AMIGUS_WT_F_CONTROL_KEY_ON
              | AMIGUS_WT_F_CONTROL_INTERPOLATE
              | playbackFlags;

  LOG_I(( "I: @min %ld-0x%08lx "
          "Start_Voice vc %ld "
          "so 0x%08lx eo 0x%08lx lo 0x%08lx "
          "rt 0x%08lx, vL 0x%04lx vR 0x%04lx "
          "At 0x%04lx De 0x%04lx Su 0x%04lx Re 0x%04lx fl 0x%04lx\n",
          base->agb_LogMinute, ReadReg32( card, AMIGUS_WT_TIMER_READ ),
          voice, 
          startOffset, endOffset, loopOffset,
          playbackRate, leftVolume, rightVolume,
          attack, decay, sustain, release, startFlags ));

  WriteReg16( card, AMIGUS_WT_VOICE_NUMBER, voice );
  WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, AMIGUS_WT_F_CONTROL_ALL_OFF );

  WriteReg32( card, AMIGUS_WT_VOICE_START_32BIT, startOffset );
  WriteReg32( card, AMIGUS_WT_VOICE_LOOP_32BIT, loopOffset );
  WriteReg32( card, AMIGUS_WT_VOICE_END_32BIT, endOffset );
  WriteReg32( card, AMIGUS_WT_VOICE_RATE_32BIT, playbackRate );

  WriteReg16( card, AMIGUS_WT_VOICE_VOLUME_LEFT, leftVolume );
  WriteReg16( card, AMIGUS_WT_VOICE_VOLUME_RIGHT, rightVolume );

  WriteReg16( card, AMIGUS_WT_VOICE_ATTACK, attack );
  WriteReg16( card, AMIGUS_WT_VOICE_DECAY, decay );
  WriteReg16( card, AMIGUS_WT_VOICE_SUSTAIN, sustain );
  WriteReg16( card, AMIGUS_WT_VOICE_RELEASE, release );

  WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, startFlags );
}

VOID StopAmiGusWavetablePlayback( UWORD voice ) {

  struct AmiGUS_CAMD * base = AmiGUS_CAMD_Base;
  APTR card = base->agb_AmiGUS->agus_WavetableBase;
  UWORD flags;

  WriteReg16( card, AMIGUS_WT_VOICE_NUMBER, voice );
  flags = ReadReg16( card, AMIGUS_WT_VOICE_CONTROL );
  flags &= ~AMIGUS_WT_F_CONTROL_KEY_ON;
  WriteReg16( card, AMIGUS_WT_VOICE_CONTROL, flags );

  LOG_I(( "I: @min %ld-0x%08lx "
          "Stop_Voice vc %ld "
          "fl 0x%04lx\n",
          base->agb_LogMinute, ReadReg32( card, AMIGUS_WT_TIMER_READ ),
          voice,
          flags ));
}

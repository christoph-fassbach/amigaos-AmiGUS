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

#ifdef __GNUC__
#if defined(__mc68020__) || defined(__mc68030__)   \
  || defined(__mc68040__) || defined(__mc68060__)
  // these would be the GCC defines, the others are fed by the Makefile ;-)
#else

ULONG __mulsi3( UWORD a, UWORD b ) {

  ULONG result = a;
  __asm__ ("mulu.w %1, %0" : "+d" (result) : "dmi" (b) : "cc");
  return result;
}

#endif
#endif

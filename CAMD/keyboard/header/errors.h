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

#ifndef ERRORS_H
#define ERRORS_H

/**
 * Enumeration of all possible error codes.
 */
enum ErrorCodes
  {
  ENoError = 0,
  /* Insert errors below. */
  /* Global errors 1-99 */
  EWrongDriverCPUVersion,
  EOpenCamdBase,
  EOpenDosBase,
  EOpenGfxBase,
  EOpenIntuitionBase,
  EOpenUtilityBase,
  EOpenDiskfontBase,

  EOpenLogFile,
  EAllocateLogMem,
  EAllocateAmiGUSCAMDToolBase,

  /* Missing implementation 100-199 */
  ESomethingNotImplemented = 100,  

  /* Hardware errors 200-299 */
  EAmiGUSNotFound = 200,
  EAmiGUSDetectError,
  EAmiGUSFirmwareOutdated,

  /* UI / ReAction related errors 300-399 */
  EOpenButtonBase = 300,
  EOpenChooserBase,
  EOpenIntegerBase,
  EOpenLabelBase,
  EOpenLayoutBase,
  EOpenListBrowserBase,
  EOpenScrollerBase,
  EOpenSliderBase,
  EOpenWindowBase,

  EInitClavierGadgetClass,

  /* CAMD related errors 400-499 */
  EInvalidCamdVersion = 400,
  EMidiInSignalFailed,
  ENoCamdOutputs,
  ENoMidiNodes,
  ECreateMidi,
  EAddMidiLink,

  /* Insert errors above. */
  EUnknownError,
  EAmountOfErrors
  };

#endif /* ERRORS_H */

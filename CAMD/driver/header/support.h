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

#ifndef SUPPORT_H
#define SUPPORT_H

#include <exec/types.h>

/******************************************************************************
 * MIN/MAX helper macros.
 *****************************************************************************/

/**
 * Gets the largest of two input values.
 *
 * @param a Any value comparable by '<' binary operand.
 * @param b Any value comparable by '<' binary operand.
 *
 * @return The larger of the input values.
 */
#define MAX( a, b ) (( a < b ) ? b : a )

/**
 * Gets the smallest of two input values.
 *
 * @param a Any value comparable by '>' binary operand.
 * @param b Any value comparable by '>' binary operand.
 *
 * @return The smaller of the input values.
 */
#define MIN( a, b ) (( a > b ) ? b : a )

/******************************************************************************
 * List / MinList helper macros.
 *****************************************************************************/

/**
 * Initializes a List or a MinList as empty.
 * 
 * Careful, 
 * this involves some cruel casts and trashes everything
 * that is put into it without warnings by the compiler!
 *
 * @param list List or MinList to initialize.
 */
#define NEW_LIST( list ) \
  (( struct List * ) list)->lh_Head = \
    ( struct Node * ) &((( struct List * ) list)->lh_Tail); \
  (( struct List * ) list)->lh_Tail = NULL; \
  (( struct List * ) list)->lh_TailPred = ( struct Node * ) list

/**
 * Iterates with a for-loop over all elements of a List or a MinList.
 * Usage:
 * struct MinList * l = ...;
 * struct MyMinNode * n = ...;
 * FOR_LIST( l, n, struct MyMinNode *) {
 *   // do something for every node n in list l. :)
 * }
 * 
 * Careful, 
 * this involves some cruel casts and trashes everything
 * that is put into it without warnings by the compiler!
 *
 * @param list List or MinList to iterate over.
 * @param node Node or MinNode of matching type as in list for iterating.
 * @param node_type Matching type of the Node or MinNode, used for casting.
 */
#define FOR_LIST( list, node, node_type ) \
  for ( node = ( node_type ) (( struct List * ) list)->lh_Head ;\
        ( node_type ) (( struct Node * ) node)->ln_Succ \
          != ( node_type ) (( struct List * ) list)->lh_Tail ;\
        node = ( node_type ) (( struct Node * ) node)->ln_Succ )

/******************************************************************************
 * Error messaging functions.
 *****************************************************************************/

/**
 * Displays an error message in a requester,
 * and writes it to the logs.
 *
 * Displays an error message, showing the error code and
 * a error message defined in errors[]. If a code can not
 * be resolved, the EUnknownError text is displayed.
 *
 * @param aError Error Id to display error message for.
 */
VOID DisplayError( ULONG aError );

/******************************************************************************
 * Message port support functions that would usually reside in amiga.lib.
 *****************************************************************************/

/**
 * Allocates and initializes a new message port.
 *
 * @param name Public name of the port, or NULL if unnamed.
 *             Careful, the string is not copied!
 * @param priority Priority, normally 0.
 *
 * @return A new MsgPort structure ready for use,
 *         or NULL if the port could not be created.
 */
struct MsgPort * CreatePort( BYTE * name, LONG priority );

/**
 * Frees a message port created by CreatePort(...).
 *
 * @param port Message port to delete.
 */
VOID DeletePort( struct MsgPort * port );

/******************************************************************************
 * AmigaOS library loading helpers - public definitions / functions.
 *****************************************************************************/

/**
 * Opens an AmigaOS library and makes the base pointer available if successful,
 * shows an error message otherwise.
 *
 * @param library[out] Target address of the library base pointer.
 * @param name[in] Name/Identifier of the library to load.
 * @param version[in] Minimum version of the library to load.
 * @param error[in] Error code to show and return in case of errors.
 *
 * @return ENoError = 0 if library was opened successfully, 
 *         error parameter value otherwise.
 */
ULONG OpenLib( struct Library ** library,
               STRPTR name,
               ULONG version,
               ULONG error );

/**
 * Safely closes an AmigaOS library and nullifies the base pointer.
 *
 * @param library[in/out] Source and target address of the library base pointer.
 */
VOID CloseLib( struct Library ** library );

#endif /* SUPPORT_H */
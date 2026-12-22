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

#ifndef SUPPORT_H
#define SUPPORT_H

#include <exec/types.h>

/******************************************************************************
 * List / MinList helper macros and public functions.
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

/**
 * Checks if a List or MinList is empty.
 *
 * @param list List or MinList to iterate over.
 *
 * @return TRUE if empty, FALSE otherwise.
 */        
#define IS_EMPTY_LIST( list ) \
  ( (( struct List * ) list)->lh_Head->ln_Succ == \
    (( struct List * ) list)->lh_Tail )

/**
 * Find list node at a given index.
 *
 * @param list List or MinList to iterate over.
 *
 * @return Node at the given index if any,
 *         NULL otherwise.
 */
struct Node * NodeAtIndex( struct List * list, const LONG index );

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
 * String helpers - public functions.
 *****************************************************************************/

/**
 * Like string.h's strlen.
 * Returns the length of the C-string, NOT including trailing 0.
 *
 * @param string Input string.
 *
 * @return Length of the string.
 */
LONG C_strlen( STRPTR string );

/******************************************************************************
 * AmigaOS library loading helpers - public definitions / functions.
 *****************************************************************************/

/**
 * Parameter object for OpenLib. 
 */
struct OpenLibContainer {
  APTR olc_Base;      //< Address if the library base pointer, struct Library **
  STRPTR olc_Name;    //< Name of the library to load
  ULONG olc_Version;  //< Minimum version of the library required, 0 for any
  ULONG olc_Error;    //< Error displayed and returned in case of error
};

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
 * Calls OpenLib (see above) on the parameter object.
 *
 * @param container[in/out] Container encapsulating OpenLib's input/output
 *                          parameters.
 *
 * @return OpenLib's return code.
 */
ULONG OpenLibContainer( struct OpenLibContainer * container );

/**
 * Safely closes an AmigaOS library and nullifies the base pointer.
 *
 * @param library[in/out] Source and target address of the library base pointer.
 */
VOID CloseLib( struct Library ** library );

/**
 * Calls CloseLib (see above) on the parameter object.
 *
 * @param container[in/out] Container encapsulating CloseLib's input/output
 *                          parameters.
 */
VOID CloseLibContainer( struct OpenLibContainer * container );

#endif /* SUPPORT_H */
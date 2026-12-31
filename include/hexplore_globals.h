#ifndef HEXPLORE_GLOBALS_H
#define HEXPLORE_GLOBALS_H

#include "hexplore_types.h"

/*
 * Shared global variable declarations for hexplore-decomp.
 *
 * Add entries ONLY after confirming the address and type from your legally
 * owned hexplore.exe binary and registering the unique binding in
 * build/symbols.json (rule Q6). Never add guessed addresses or fake globals.
 *
 * Declaration template:
 *
 *   // src: EXE 0x00xxxxxx
 *   extern s32 g_example_state;
 *
 * Valid provenance tags (rule Q9): EXE | CRT_LIB | COMMUNITY | GUESS
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Declarations will be populated after binary analysis. */

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* HEXPLORE_GLOBALS_H */

#ifndef HEXPLORE_FUNCS_H
#define HEXPLORE_FUNCS_H

#include "hexplore_types.h"

/*
 * Shared function prototypes for hexplore-decomp.
 *
 * Add prototypes ONLY after confirming the address and calling convention from
 * your legally owned hexplore.exe binary and registering the unique binding in
 * build/symbols.json (rule Q6). Never add guessed addresses or fake functions.
 *
 * Prototype template:
 *
 *   // @hexplore 0x00xxxxxx
 *   // src: EXE 0x00xxxxxx
 *   s32 FUN_00xxxxxx(s32 arg0);
 *
 * Valid provenance tags (rule Q9): EXE | CRT_LIB | COMMUNITY | GUESS
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Prototypes will be populated after binary analysis. */

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* HEXPLORE_FUNCS_H */

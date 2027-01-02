#include <windows.h>
#include <errno.h>
#include <io.h>
#include <fcntl.h>
#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun0042e780IoInfo {
    long osfhnd;
    char osfile;
    char pipech;
} Fun0042e780IoInfo;

extern int DAT_0058c680;
extern Fun0042e780IoInfo* DAT_0058c580[64];
extern void* FUN_0042bae0(unsigned int size);

// @hexplore 0x0042e780
// src: CRT_LIB osfinfo.obj::__alloc_osfhnd
int crt_alloc_osfhnd(void)
{
    int fh = -1;
    int i;
    Fun0042e780IoInfo* pio;

    for (i = 0; i < 64; i++) {
        if (DAT_0058c580[i] != NULL) {
            for (pio = DAT_0058c580[i]; pio < DAT_0058c580[i] + 32; pio++) {
                if ((pio->osfile & 1) == 0) {
                    pio->osfhnd = (long)INVALID_HANDLE_VALUE;
                    fh = (i * 32) + (pio - DAT_0058c580[i]);
                    break;
                }
            }
            if (fh != -1) {
                break;
            }
        } else {
            if ((pio = FUN_0042bae0(32 * sizeof(Fun0042e780IoInfo))) != NULL) {
                DAT_0058c580[i] = pio;
                DAT_0058c680 += 32;
                for (; pio < DAT_0058c580[i] + 32; pio++) {
                    pio->osfile = 0;
                    pio->osfhnd = (long)INVALID_HANDLE_VALUE;
                    pio->pipech = 10;
                }
                fh = i * 32;
            }
            break;
        }
    }
    return fh;
}

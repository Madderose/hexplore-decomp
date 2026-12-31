#include "hexplore_types.h"

extern s32 DAT_004e61ac;
extern s32 DAT_004e61b0;
extern void (*DAT_004e68c0)(void);
extern void FUN_0042f680(s32 message_id);

// @hexplore 0x0042f640
// src: EXE 0x0042f640
void FUN_0042f640(void)
{
    if (DAT_004e61ac == 1 || (DAT_004e61ac == 0 && DAT_004e61b0 == 1)) {
        FUN_0042f680(0xfc);
        if (DAT_004e68c0 != 0) {
            DAT_004e68c0();
        }
        FUN_0042f680(0xff);
    }
}

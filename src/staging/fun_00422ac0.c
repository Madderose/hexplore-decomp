#include "hexplore_types.h"

struct Fun00422ac0Entry {
    s32 id;
    u8 reserved_04[0x1c];
};

extern s32 DAT_004d5e10;
extern struct Fun00422ac0Entry DAT_004eaee0[8];
extern void FUN_00422190(void);

// @hexplore 0x00422ac0
// src: EXE 0x00422ac0
s32 FUN_00422ac0(s32 id)
{
    s32 i;

    if (DAT_004d5e10 != 0 && id != -1) {
        FUN_00422190();
        for (i = 0; i < 8; i++) {
            if (DAT_004eaee0[i].id == id) {
                return id;
            }
        }
    }
    return -1;
}

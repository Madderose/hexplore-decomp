/* Unused here, but MSVC 4.1 only picks the original loop registers with it included. */
#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00425360Slot {
    u8 reserved_00[0x04];
    s32 field_04;
    u8 reserved_08[0x100];
} Fun00425360Slot;

typedef struct Fun00425360Unit {
    u8 reserved_00[0x3d0];
} Fun00425360Unit;

extern s32 DAT_004dbcf8;

/* The live slot count sits directly behind the slots in the same object. */
typedef struct Fun00425360Table {
    Fun00425360Slot slots[33];
    s32 count;
} Fun00425360Table;

extern Fun00425360Table DAT_004dbd00;
extern Fun00425360Unit DAT_0044f340[];
extern s32 DAT_004e5db0;
extern s32 DAT_004e5dac;
extern s32 DAT_004e5db4;
extern s32 DAT_004e5da8;
extern s32 DAT_004d70b0;

extern void FUN_0040a9d0(void);
extern void FUN_00410eb0(void);
extern void FUN_0042ad00(void);
extern void FUN_004227d0(void);
extern void FUN_0040ec30(void);
extern void FUN_0040cbd0(Fun00425360Slot *slots);
extern void FUN_00417e40(Fun00425360Unit *unit);
extern void FUN_00429a70(Fun00425360Slot *slot);
extern void FUN_00421d40(s32 handle);
extern void FUN_0042aa40(s32 handle);
extern void FUN_00415900(s32 value);

// @hexplore 0x00425360
// src: EXE 0x00425360
void FUN_00425360(void)
{
    s32 i;
    Fun00425360Unit *unit;

    FUN_0040a9d0();
    FUN_00410eb0();
    FUN_0042ad00();
    DAT_004dbcf8 = -1;
    FUN_004227d0();
    FUN_0040ec30();
    FUN_0040cbd0(DAT_004dbd00.slots);
    if (DAT_004dbd00.slots[0].field_04 != 0) {
        for (unit = DAT_0044f340; unit < &DAT_0044f340[15]; unit++) {
            FUN_00417e40(unit);
        }
        for (i = 0; i < DAT_004dbd00.count; i++) {
            if (DAT_004dbd00.slots[i].field_04 != 0) {
                FUN_00429a70(&DAT_004dbd00.slots[i]);
                DAT_004dbd00.slots[i].field_04 = 0;
            }
        }
        if (DAT_004e5db0 != -1) {
            FUN_00421d40(DAT_004e5db0);
        }
        DAT_004e5db0 = -1;
        if (DAT_004e5dac != -1) {
            FUN_00421d40(DAT_004e5dac);
        }
        DAT_004e5dac = -1;
        if (DAT_004e5db4 != -1) {
            FUN_00421d40(DAT_004e5db4);
        }
        DAT_004e5db4 = -1;
        if (DAT_004e5da8 != -1) {
            FUN_0042aa40(DAT_004e5da8);
        }
        DAT_004e5da8 = -1;
        FUN_00415900(DAT_004d70b0);
        DAT_004d70b0 = 0;
    }
}

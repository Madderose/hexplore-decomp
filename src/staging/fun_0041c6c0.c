/* <string.h> and <process.h> are unused; they are kept for the MSVC 4.1
   symbol-table context, which (with the local declaration order below) decides
   which of the last two arguments is held in a callee-saved register. */
#include <string.h>
#include <process.h>
#include "hexplore_types.h"

struct Fun0041c6c0Obj {
    u32 flags;
    u8 reserved_004[0x08];
    u32 field_0c;
    s32 field_10;
    u8 reserved_014[0x1a8];
    s32 field_1bc;
    s32 field_1c0;
    s32 field_1c4;
    s32 field_1c8;
    u8 reserved_1cc[0x10];
    s32 field_1dc;
    u8 reserved_1e0[0xd0];
    s32 field_2b0;
    s32 field_2b4;
    u8 reserved_2b8[0x118];
};

struct Fun0041c6c0Record {
    u32 flags;
    u32 mask_04;
    u8 reserved_008[0x18];
    s32 field_20;
    s32 field_24;
    u8 reserved_028[0x14];
};

extern struct Fun0041c6c0Record DAT_004d70f4[];
extern struct Fun0041c6c0Obj DAT_0044e400[4];
extern s32 DAT_004e5fe4;
extern s32 DAT_004e5f58;

extern s32 FUN_0041ca20(struct Fun0041c6c0Obj* obj, s32 type_index, s32 amount, s32 charges_each);
extern s32 FUN_0041c940(struct Fun0041c6c0Obj* obj, s32 type_index, s32 amount, s32 charges_each);
extern void FUN_0040a650(s32 ctx, s32 code);
extern void FUN_0041c360(struct Fun0041c6c0Obj* obj);
extern void FUN_0040a680(s32 field_1dc, s32 ctx, s32 kind, s32 zero0, s32 field_2b0, s32 field_2b4, s32 zero1);
extern void FUN_004264b0(void);
extern void FUN_0041dc00(struct Fun0041c6c0Obj* obj);

// @hexplore 0x0041c6c0
// src: EXE 0x0041c6c0
s32 FUN_0041c6c0(struct Fun0041c6c0Obj* obj, s32 type_index, s32 amount, s32 charges_each)
{
    s32 all_at_cap;
    struct Fun0041c6c0Obj* cur;
    s32 result;
    u32 flags;
    s32 was_below_cap;

    flags = DAT_004d70f4[type_index].flags;
    if (((flags & 2) || (flags & 8)) && (obj->field_0c & DAT_004d70f4[type_index].mask_04)) {
        result = FUN_0041ca20(obj, type_index, amount, charges_each);
        if (result == 0) {
            result = FUN_0041c940(obj, type_index, amount, charges_each);
        }
        if (result != 0 && (obj->flags & 8) && obj->field_10 == DAT_004e5fe4) {
            FUN_0040a650(DAT_004e5f58, 3);
        }
        return result;
    }

    if ((flags & 1) || (flags & 2) || (flags & 0x48)) {
        result = FUN_0041c940(obj, type_index, amount, charges_each);
        if (result != 0 && (obj->flags & 8) && obj->field_10 == DAT_004e5fe4) {
            FUN_0040a650(DAT_004e5f58, 3);
        }
        return result;
    }

    if (flags & 4) {
        was_below_cap = 0;
        if (DAT_004d70f4[type_index].field_24 > 0) {
            if (obj->field_1c0 == obj->field_1c4) {
                return 0;
            }
            was_below_cap = 1;
        }
        obj->field_1c8 += DAT_004d70f4[type_index].field_20;
        obj->field_1bc += DAT_004d70f4[type_index].field_24;
        FUN_0041c360(obj);
        if ((obj->flags & 8) && obj->field_10 == DAT_004e5fe4) {
            if (DAT_004d70f4[type_index].field_20 > 0) {
                FUN_0040a680(obj->field_1dc, DAT_004e5f58, 0x11, 0, obj->field_2b0, obj->field_2b4, 0);
            } else {
                FUN_0040a680(obj->field_1dc, DAT_004e5f58, 0x20, 0, obj->field_2b0, obj->field_2b4, 0);
            }
        }
        if (was_below_cap == 1 && obj->field_1c0 == obj->field_1c4) {
            all_at_cap = 1;
        } else {
            all_at_cap = 0;
        }
        if (all_at_cap == 1) {
            all_at_cap = 1;
            for (cur = DAT_0044e400; cur < &DAT_0044e400[4]; cur++) {
                if (!cur->flags || cur->field_1c4 != cur->field_1c0) {
                    all_at_cap = 0;
                    break;
                }
            }
            if (all_at_cap == 1) {
                FUN_004264b0();
            }
        }
        return 1;
    }

    if (flags & 0x10) {
        if (DAT_004d70f4[type_index].mask_04 == obj->field_0c) {
            FUN_0041dc00(obj);
            return 1;
        }
        result = FUN_0041c940(obj, type_index, amount, charges_each);
        if (result != 0 && (obj->flags & 8) && obj->field_10 == DAT_004e5fe4) {
            FUN_0040a650(DAT_004e5f58, 3);
        }
        return result;
    }

    return 0;
}

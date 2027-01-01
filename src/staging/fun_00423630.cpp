#include "hexplore_types.h"

struct Fun00423630Sub {
    u8 reserved_00[0x08];
    s32 field_08;
    u8 reserved_0c[0x04];
};

struct Fun00423630Entry {
    struct Fun00423630Sub *items;
    u32 count;
    u8 reserved_08[0x04];
    s32 field_0c;
};

struct Fun00423630BufferVtbl {
    void *slot_00;
    void *slot_04;
    void *slot_08;
    void *slot_0c;
    s32 (__stdcall *GetCurrentPosition)(void *self, s32 *play_pos, s32 *write_pos);
};

struct Fun00423630Buffer {
    struct Fun00423630BufferVtbl *lpVtbl;
};

extern "C" {
extern struct Fun00423630Buffer *DAT_004ea444;
extern struct Fun00423630Entry DAT_004eafc8[];
extern s32 DAT_004eba9c;
extern s32 DAT_004eb260;
extern s32 DAT_004ea418;
extern s32 DAT_004ea414;
extern s32 DAT_004ea440;
extern s32 DAT_004eaec0;
extern s32 DAT_004ea448;
extern s32 DAT_004ea41c;
extern s32 DAT_004eb15c;
extern s32 DAT_004eb158;
extern s32 DAT_004d5e20;
extern s32 DAT_004d5e1c;

extern s32 FUN_00416b10(void);
extern s32 FUN_00422e90(s32 param);
extern void FUN_00423360(void);
extern s32 FUN_00422ce0(s32 bank, u32 index, s32 p2, s32 p3);

// @hexplore 0x00423630
// src: EXE 0x00423630
s32 FUN_00423630(s32 bank, u32 index, s32 param)
{
    s32 play_pos;
    s32 write_pos;
    s32 diff;

    if (DAT_004ea444 == 0 || bank == -1 || index == (u32)-1) {
        return -1;
    }
    if (DAT_004eafc8[bank].count <= index) {
        return -1;
    }
    if (DAT_004eba9c != 0) {
        struct Fun00423630Sub *items = DAT_004eafc8[bank].items;
        DAT_004eb260 = FUN_00416b10();
        DAT_004ea418 = 1;
        DAT_004ea414 = items[index].field_08;
        DAT_004ea440 = DAT_004eafc8[bank].field_0c;
        DAT_004eaec0 = FUN_00422e90(DAT_004ea414);
        DAT_004ea444->lpVtbl->GetCurrentPosition(DAT_004ea444, &play_pos, &write_pos);
        if (DAT_004ea448 < play_pos) {
            diff = (DAT_004ea41c - DAT_004ea448) + play_pos;
        } else {
            diff = play_pos - DAT_004ea448;
        }
        if (diff < 0x5622) {
            FUN_00423360();
        }
        DAT_004ea448 = (play_pos + 0x5622) % DAT_004ea41c;
        DAT_004eb158 = 0;
        DAT_004d5e20 = 0;
        DAT_004eb15c = param;
        return 0;
    } else {
        return FUN_00422ce0(bank, index, DAT_004d5e1c, param);
    }
}
}

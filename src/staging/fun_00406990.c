#include "hexplore_types.h"

extern s32 DAT_004d5e10;
extern void* DAT_00440078;
extern u32 DAT_0044007c;

// @sym __imp__SmackSoundUseDirectSound@4 0x005953f8
__declspec(dllimport) void __stdcall SmackSoundUseDirectSound(s32 direct_sound);
// @sym __imp__SmackOpen@12 0x005953fc
__declspec(dllimport) void* __stdcall SmackOpen(const char* name, u32 flags, s32 extra_buffer);

// @hexplore 0x00406990
// src: EXE 0x00406990
u32 smack_open_video(const char* name)
{
    SmackSoundUseDirectSound(DAT_004d5e10);
    DAT_00440078 = SmackOpen(name, 0xfe000, -1);
    if (DAT_00440078 == 0) {
        DAT_0044007c = 0;
        return 0;
    }
    DAT_0044007c = 1;
    return 1;
}

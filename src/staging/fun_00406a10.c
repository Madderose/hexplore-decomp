#include "hexplore_types.h"
#include <string.h>

typedef struct Fun00406a10Smack {
    u8 unknown_00[0x08];
    u32 height;
    u32 frames;
    u8 unknown_10[0x58];
    u32 new_palette;
    u8 palette[0x300];
    u8 unknown_36c[0x08];
    u32 frame_num;
} Fun00406a10Smack;

extern Fun00406a10Smack* DAT_00440078;
extern u32 DAT_0044007c;
extern u32 DAT_00440080;
extern u8 DAT_004e7188[];
extern u8 DAT_004e6e88[];

// @sym __imp__SmackWait@4 0x005953e8
__declspec(dllimport) s32 __stdcall SmackWait(Fun00406a10Smack* smack);
// @sym __imp__SmackToBuffer@28 0x005953ec
__declspec(dllimport) void __stdcall SmackToBuffer(
    Fun00406a10Smack* smack,
    u32 left,
    u32 top,
    u32 pitch,
    u32 destheight,
    void* buf,
    u32 flags);
// @sym __imp__SmackDoFrame@4 0x005953f0
__declspec(dllimport) void __stdcall SmackDoFrame(Fun00406a10Smack* smack);
// @sym __imp__SmackNextFrame@4 0x00595400
__declspec(dllimport) void __stdcall SmackNextFrame(Fun00406a10Smack* smack);

extern u8* FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004069e0(void);

// @hexplore 0x00406a10
// src: EXE 0x00406a10
s32 smack_play_frame(void)
{
    u8* buffer;

    if (DAT_0044007c != 0) {
        if (SmackWait(DAT_00440078) == 0) {
            if (DAT_00440078->new_palette != 0) {
                memcpy(DAT_004e7188, DAT_00440078->palette, 0x300);
                memset(DAT_004e6e88, 0, 0x300);
                DAT_00440080 = 1;
            }
            buffer = FUN_00416850();
            if (DAT_00440078->frame_num == 0) {
                memset(buffer, 0, 0xe100);
                memset(buffer + 0x3cf00, 0, 0xe100);
            }
            SmackToBuffer(DAT_00440078, 0, 0x5a, 0x280, DAT_00440078->height, buffer, 0);
            SmackDoFrame(DAT_00440078);
            FUN_004168b0();
            if (DAT_00440078->frames - DAT_00440078->frame_num != 1) {
                SmackNextFrame(DAT_00440078);
            } else {
                FUN_004069e0();
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

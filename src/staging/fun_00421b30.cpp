#include <windows.h>
#include "hexplore_types.h"

extern "C" {

struct Fun00421b30Slot {
    char name[0xc8];
    s32 handle;
    void* data;
    s32 count;
    u32 flags;
};

// @sym __imp__lstrcpyA@8 0x00595308
// @sym __imp__lstrcatA@8 0x005952e0
extern struct Fun00421b30Slot DAT_004ea450[2];
extern char DAT_004eb160[];

extern void FUN_0042bb80(const char* path, char* drive, char* dir, char* fname, char* ext);
extern s32 FUN_00406e40(const char* path, s32 mode);
extern s32 FUN_00406fc0(s32 handle, void* buf, s32 size);
extern void* FUN_004157d0(s32 size, u32 flags);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00421b30
// src: EXE 0x00421b30
s32 FUN_00421b30(const char* path)
{
    s32 i;
    s32 handle;
    char dir[256];
    char drive[3];
    s32 result;

    result = -1;
    for (i = 0; i < 2; i++) {
        if (DAT_004ea450[i].handle == -1) {
            break;
        }
    }
    if (i == 2) {
        return -1;
    }
    FUN_0042bb80(path, drive, dir, 0, 0);
    lstrcpyA(DAT_004eb160, drive);
    lstrcatA(DAT_004eb160, dir);
    handle = FUN_00406e40(path, 1);
    if (handle != -1) {
        DAT_004ea450[i].handle = handle;
        lstrcpyA(DAT_004ea450[i].name, path);
        FUN_00406fc0(handle, &DAT_004ea450[i].flags, 4);
        FUN_00406fc0(handle, &DAT_004ea450[i].count, 4);
        DAT_004ea450[i].data = FUN_004157d0(DAT_004ea450[i].count * 4, 0x8002);
        if (DAT_004ea450[i].data != 0) {
            FUN_00406fc0(handle, DAT_004ea450[i].data, DAT_004ea450[i].count * 4);
            if ((DAT_004ea450[i].flags & 0xff) == 0) {
                FUN_00407000(handle);
            }
            result = i;
        } else {
            FUN_00407000(handle);
        }
    }
    return result;
}

}

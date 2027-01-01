#include "hexplore_types.h"

extern s32 FUN_0042b3e0(const char *path, s32 oflag, ...);
extern s32 FUN_0042e030(s32 file);
extern void FUN_00416a20(s32 code, const char *text);

// @hexplore 0x00406e40
// src: EXE 0x00406e40
s32 FUN_00406e40(const char *path, s32 mode)
{
    s32 handle;
    s32 oflag;

    if (mode & 2) {
        oflag = (mode & 1) ? 0x800a : 0x8001;
        handle = FUN_0042b3e0(path, oflag);
        if (handle == -1) {
            handle = FUN_0042b3e0(path, 0x8100, 0x180);
            if (handle == -1) {
                FUN_00416a20(1, path);
            }
            FUN_0042e030(handle);
            handle = FUN_0042b3e0(path, oflag);
            if (handle == -1) {
                FUN_00416a20(3, path);
            }
        }
    } else if (mode & 1) {
        handle = FUN_0042b3e0(path, 0x8000);
        if (handle == -1) {
            FUN_00416a20(5, path);
        }
    }
    if (mode & 4) {
        handle = FUN_0042b3e0(path, 0x8301, 0x180);
        if (handle == -1) {
            FUN_00416a20(1, path);
        }
        FUN_0042e030(handle);
        handle = FUN_0042b3e0(path, 0x8002);
        if (handle == -1) {
            FUN_00416a20(3, path);
        }
    }
    return handle;
}

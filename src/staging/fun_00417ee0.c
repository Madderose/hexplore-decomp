#include <stdio.h>
#include "hexplore_types.h"

typedef struct Fun00417ee0Hero {
    u8 reserved_00[0x08];
    s32 hero_index;
    u8 reserved_0c[0x1c4];
    s32 sample_handle;
    u8 reserved_1d4[0x0c];
    s32 vb_handle;
    void *sample_buf;
    u8 reserved_1e8[0x38];
    s32 sb_handle;
    u8 reserved_224[0x1ac];
} Fun00417ee0Hero;

extern Fun00417ee0Hero DAT_0044e400[];
extern s32 DAT_004400e0;

extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406fc0(s32 handle, void *buf, s32 size);
extern void FUN_00407000(s32 handle);
extern void FUN_00407050(char *path, const char *ext);
extern s32 FUN_00411760(const char *path);
extern s32 FUN_00420dd0(const char *path);
extern s32 FUN_00406f60(s32 handle);
extern void *FUN_004157d0(s32 size, s32 flags);
extern s32 FUN_00421cd0(void *buf, s32 size, s32 param);
extern void FUN_0041cb50(Fun00417ee0Hero *hero);

// @hexplore 0x00417ee0
// src: EXE 0x00417ee0
void hero_load_assets(void *unused, s32 hero_id, s32 slot_index)
{
    char path[256];
    s32 file_handle;
    s32 file_size;

    (void)unused;
    FUN_0042b370(path, "%s\\H%02d.BIN", "HERO", hero_id);
    FUN_00417090(path);
    file_handle = FUN_00406e40(path, 1);
    FUN_00406fc0(file_handle, &DAT_0044e400[slot_index], sizeof(Fun00417ee0Hero));
    FUN_00407000(file_handle);
    FUN_00407050(path, ".VB1");
    DAT_0044e400[slot_index].vb_handle = FUN_00411760(path);
    FUN_00407050(path, ".SB0");
    DAT_0044e400[slot_index].sb_handle = FUN_00420dd0(path);
    FUN_0042b370(path, "%s\\H%02dSMP.BIN", "HERO", hero_id);
    FUN_00417090(path);
    file_handle = FUN_00406e40(path, 1);
    file_size = FUN_00406f60(file_handle);
    DAT_0044e400[slot_index].sample_buf = FUN_004157d0(file_size, 0x8002);
    FUN_00406fc0(file_handle, DAT_0044e400[slot_index].sample_buf, file_size);
    FUN_00407000(file_handle);
    DAT_0044e400[slot_index].sample_handle = FUN_00421cd0(
        DAT_0044e400[slot_index].sample_buf, file_size, DAT_004400e0);
    DAT_0044e400[slot_index].hero_index = slot_index;
    FUN_0041cb50(&DAT_0044e400[slot_index]);
}

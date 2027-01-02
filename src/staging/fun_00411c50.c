#include "hexplore_types.h"

typedef struct Fun00411c50Font {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    void *data;
    u8 reserved_1c[0x08];
} Fun00411c50Font;

extern Fun00411c50Font DAT_005759e0;
extern Fun00411c50Font DAT_00575a10;
extern Fun00411c50Font DAT_00575a40;
extern Fun00411c50Font DAT_00573a00;
extern Fun00411c50Font DAT_00574210;

extern void FUN_0042b370(char *dst, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern void FUN_00416410(const char *path, void **out_buffer);
extern void FUN_00416490(Fun00411c50Font *font);
extern void FUN_004164b0(Fun00411c50Font *font, s32 spacing);

// @hexplore 0x00411c50
// src: EXE 0x00411c50
void font_load_ui_fonts(void)
{
    char path[256];
    void *data;

    FUN_0042b370(path, "%s\\%s", "COMMON", "smfntw.sb0");
    FUN_00417090(path);
    FUN_00416410(path, &data);
    DAT_005759e0.data = data;
    DAT_005759e0.field_00 = 0;
    DAT_005759e0.field_08 = 0;
    DAT_005759e0.field_04 = 479;
    DAT_005759e0.field_0c = 639;
    DAT_005759e0.field_10 = 640;
    DAT_005759e0.field_14 = 480;
    FUN_00416490(&DAT_005759e0);
    FUN_004164b0(&DAT_005759e0, -3);

    FUN_0042b370(path, "%s\\%s", "COMMON", "smfntr.sb0");
    FUN_00417090(path);
    FUN_00416410(path, &data);
    DAT_00575a10.data = data;
    DAT_00575a10.field_00 = 0;
    DAT_00575a10.field_08 = 0;
    DAT_00575a10.field_04 = 479;
    DAT_00575a10.field_0c = 639;
    DAT_00575a10.field_10 = 640;
    DAT_00575a10.field_14 = 480;
    FUN_00416490(&DAT_00575a10);
    FUN_004164b0(&DAT_00575a10, -3);

    FUN_0042b370(path, "%s\\%s", "COMMON", "smfntb.sb0");
    FUN_00417090(path);
    FUN_00416410(path, &data);
    DAT_00575a40.data = data;
    DAT_00575a40.field_00 = 0;
    DAT_00575a40.field_08 = 0;
    DAT_00575a40.field_04 = 479;
    DAT_00575a40.field_0c = 639;
    DAT_00575a40.field_10 = 640;
    DAT_00575a40.field_14 = 480;
    FUN_00416490(&DAT_00575a40);
    FUN_004164b0(&DAT_00575a40, -3);

    FUN_0042b370(path, "%s\\%s", "COMMON", "fnt10.sb0");
    FUN_00417090(path);
    FUN_00416410(path, &data);
    DAT_00573a00.data = data;
    DAT_00573a00.field_00 = 0;
    DAT_00573a00.field_08 = 2;
    DAT_00573a00.field_04 = 479;
    DAT_00573a00.field_0c = 637;
    DAT_00573a00.field_10 = 640;
    DAT_00573a00.field_14 = 480;
    FUN_00416490(&DAT_00573a00);
    FUN_004164b0(&DAT_00573a00, -2);

    FUN_0042b370(path, "%s\\%s", "COMMON", "fnt16.sb0");
    FUN_00417090(path);
    FUN_00416410(path, &data);
    DAT_00574210.data = data;
    DAT_00574210.field_00 = 90;
    DAT_00574210.field_08 = 0;
    DAT_00574210.field_04 = 389;
    DAT_00574210.field_0c = 639;
    DAT_00574210.field_10 = 640;
    DAT_00574210.field_14 = 480;
    FUN_00416490(&DAT_00574210);
    FUN_004164b0(&DAT_00574210, -12);
}

#include "hexplore_types.h"

typedef struct Fun00420dd0Header {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    void *data;
} Fun00420dd0Header;

extern s32 DAT_0044e130;
extern s32 DAT_0044e134;
extern s32 DAT_0044e138;
extern s32 DAT_0044e13c;
extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;

extern void *FUN_004157d0(s32 size, s32 tag);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406f60(s32 handle);
extern void FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00420dd0
// src: EXE 0x00420dd0
Fun00420dd0Header *FUN_00420dd0(const char *path)
{
    Fun00420dd0Header *header;
    s32 handle;
    s32 size;

    header = (Fun00420dd0Header *)FUN_004157d0(0x1c, 0x8012);
    header->field_00 = DAT_0044e130;
    header->field_04 = DAT_0044e134;
    header->field_08 = DAT_0044e13c;
    header->field_0c = DAT_0044e138;
    header->field_10 = DAT_0044e128;
    header->field_14 = DAT_0044e12c;
    handle = FUN_00406e40(path, 1);
    size = FUN_00406f60(handle);
    header->data = FUN_004157d0(size, 0x8012);
    FUN_00406fc0(handle, header->data, size);
    FUN_00407000(handle);
    return header;
}

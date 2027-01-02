#include "hexplore_types.h"

struct Fun00406b60Object {
    void *field_00;
    void *field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    void *field_20;
    s32 field_24;
    s32 field_28;
};

extern s32 FUN_0042b370(char *buf, const char *fmt, const char *dir, const char *name);
extern void FUN_00417090(char *path);
extern void *FUN_00411760(char *path);
extern s32 FUN_00421050(void);
extern void *FUN_00420dd0(char *path);
extern void FUN_00421380(void *handle, s32 param);

// @hexplore 0x00406b60
// src: EXE 0x00406b60
void mouse_load_cursor_assets(struct Fun00406b60Object *object)
{
    char path[256];

    object->field_00 = 0;
    FUN_0042b370(path, "%s\\%s", "MOUSE", "cursor0.vb1");
    FUN_00417090(path);
    object->field_04 = FUN_00411760(path);
    object->field_14 = 0;
    object->field_1c = 0;
    object->field_08 = 0;
    object->field_10 = 0;
    object->field_18 = 0;
    if (FUN_00421050()) {
        FUN_0042b370(path, "%s\\%s", "MOUSE", "cursor0.sb0");
        FUN_00417090(path);
        object->field_20 = FUN_00420dd0(path);
        FUN_00421380(object->field_20, 0);
        object->field_24 = 0;
        object->field_28 = 0;
    }
}

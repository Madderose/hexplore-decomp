#include "hexplore_types.h"

extern char DAT_0044e1dc[];

extern HANDLE FUN_00405bf0(HANDLE root, LPCSTR company, LPCSTR product, LPCSTR section, LPCSTR subkey);
extern BOOL FUN_00405d40(HANDLE key, LPCSTR value_name, LPCSTR text);
extern BOOL FUN_00405d70(HANDLE key, LPCSTR value_name, DWORD value);
extern BOOL FUN_00405da0(HANDLE key);

// @hexplore 0x00416e30
// src: EXE 0x00416e30
BOOL registry_write_hexplore_value(HANDLE root, LPCSTR subkey, LPCSTR value_name, s32 type, const void* data)
{
    HANDLE key;
    BOOL result;

    key = FUN_00405bf0(root, "Heliovisions", "Hexplore", DAT_0044e1dc, subkey);
    switch (type) {
    case 1:
        result = FUN_00405d40(key, value_name, (LPCSTR)data);
        break;
    case 2:
        result = FUN_00405d70(key, value_name, *(const DWORD*)data);
        break;
    default:
        result = 0;
        break;
    }
    FUN_00405da0(key);
    return result;
}

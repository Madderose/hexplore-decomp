#include <windows.h>

#include "hexplore_types.h"

// @sym __imp__lstrcpyA@8 0x00595308
// @sym __imp__lstrcatA@8 0x005952e0
// @sym __imp__RegCreateKeyExA@36 0x005953cc
// @hexplore 0x00405bf0
// src: EXE 0x00405bf0
HKEY registry_create_key(s32 use_current_user, const char *company, const char *product,
                  const char *section, const char *subkey)
{
    char path[0x100];
    HKEY key;
    DWORD disposition;

    if (company && *company) {
        if (product && *product) {
            if (section && *section) {
                lstrcpyA(path, "SOFTWARE\\");
                lstrcatA(path, company);
                lstrcatA(path, "\\");
                lstrcatA(path, product);
                lstrcatA(path, "\\");
                lstrcatA(path, section);
                if (subkey && *subkey) {
                    lstrcatA(path, "\\");
                    lstrcatA(path, subkey);
                }
                if (use_current_user == 1) {
                    RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, NULL, 0, KEY_ALL_ACCESS, NULL,
                                    &key, &disposition);
                } else {
                    RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, NULL, 0, KEY_ALL_ACCESS, NULL,
                                    &key, &disposition);
                }
                return key;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

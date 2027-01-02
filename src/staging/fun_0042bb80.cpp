/* Multibyte-aware CRT _splitpath, as built into the static release CRT. */
#define _MBCS
#include <stdlib.h>
#include <mbctype.h>
#include <tchar.h>
#include "hexplore_types.h"

// @sym __mbctype 0x004e6588
// @sym __mbsnbcpy 0x0042ebf0

// @hexplore 0x0042bb80
// src: CRT_LIB splitpat.obj::__splitpath
extern "C" void crt_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    char *p;
    char *last_slash = NULL, *dot = NULL;
    size_t len;

    if (*(path + 1) == _T(':')) {
        if (drive) {
            _tcsncpy(drive, path, 2);
            *(drive + 2) = _T('\0');
        }
        path += 2;
    } else if (drive) {
        *drive = _T('\0');
    }

    for (last_slash = NULL, p = (char *)path; *p; p++) {
        if (_ismbblead(*p)) {
            p++;
        } else {
            if (*p == _T('/') || *p == _T('\\')) {
                last_slash = p + 1;
            } else if (*p == _T('.')) {
                dot = p;
            }
        }
    }

    if (last_slash) {
        if (dir) {
            len = __min(((char *)last_slash - (char *)path) / sizeof(char), 255);
            _tcsncpy(dir, path, len);
            *(dir + len) = _T('\0');
        }
        path = last_slash;
    } else if (dir) {
        *dir = _T('\0');
    }

    if (dot && (dot >= path)) {
        if (fname) {
            len = __min(((char *)dot - (char *)path) / sizeof(char), 255);
            _tcsncpy(fname, path, len);
            *(fname + len) = _T('\0');
        }
        if (ext) {
            len = __min(((char *)p - (char *)dot) / sizeof(char), 255);
            _tcsncpy(ext, dot, len);
            *(ext + len) = _T('\0');
        }
    } else {
        if (fname) {
            len = __min(((char *)p - (char *)path) / sizeof(char), 255);
            _tcsncpy(fname, path, len);
            *(fname + len) = _T('\0');
        }
        if (ext) {
            *ext = _T('\0');
        }
    }
}

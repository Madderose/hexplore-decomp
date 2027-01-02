#include <windows.h>

#include "hexplore_types.h"

typedef struct Fun004168d0DrawVtbl Fun004168d0DrawVtbl;
typedef struct Fun004168d0SurfaceVtbl Fun004168d0SurfaceVtbl;
typedef struct Fun004168d0PaletteVtbl Fun004168d0PaletteVtbl;

typedef struct Fun004168d0Draw {
    Fun004168d0DrawVtbl* lpVtbl;
} Fun004168d0Draw;

typedef struct Fun004168d0Surface {
    Fun004168d0SurfaceVtbl* lpVtbl;
} Fun004168d0Surface;

typedef struct Fun004168d0Palette {
    Fun004168d0PaletteVtbl* lpVtbl;
} Fun004168d0Palette;

struct Fun004168d0DrawVtbl {
    void* reserved[5];
    s32 (__stdcall *create_palette)(Fun004168d0Draw* self, u32 flags, PALETTEENTRY* entries,
                                    Fun004168d0Palette** palette, void* outer);
};

struct Fun004168d0SurfaceVtbl {
    void* reserved[0x1f];
    s32 (__stdcall *set_palette)(Fun004168d0Surface* self, Fun004168d0Palette* palette);
};

struct Fun004168d0PaletteVtbl {
    void* reserved[6];
    s32 (__stdcall *set_entries)(Fun004168d0Palette* self, u32 flags, u32 start, u32 count,
                                 PALETTEENTRY* entries);
};

extern s32 DAT_0044e104;
extern HWND DAT_005730e0;
extern PALETTEENTRY DAT_00573530[0x100];
extern PALETTEENTRY DAT_005730f0[0x100];
extern Fun004168d0Palette* DAT_0044e100;
extern Fun004168d0Draw* DAT_0044e0f4;
extern Fun004168d0Surface* DAT_0044e0f8;

// @sym __imp__GetDC@4 0x0059537c
// @sym __imp__GetSystemPaletteEntries@16 0x005953c4
// @sym __imp__ReleaseDC@8 0x00595374

// @hexplore 0x004168d0
// src: EXE 0x004168d0
void ddraw_set_palette(const u8* rgb)
{
    if (DAT_0044e104 == 0) {
        HDC dc = GetDC(DAT_005730e0);
        GetSystemPaletteEntries(dc, 0, 0x100, DAT_00573530);
        ReleaseDC(DAT_005730e0, dc);
        DAT_0044e104 = 1;
    }
    if (rgb != 0) {
        PALETTEENTRY* entry;

        for (entry = DAT_005730f0; entry < DAT_005730f0 + 0x100; entry++, rgb += 3) {
            entry->peRed = rgb[0];
            entry->peGreen = rgb[1];
            entry->peBlue = rgb[2];
            entry->peFlags = PC_RESERVED | PC_NOCOLLAPSE;
        }
    }
    if (DAT_0044e100 == 0) {
        DAT_0044e0f4->lpVtbl->create_palette(DAT_0044e0f4, 0x4c, DAT_005730f0, &DAT_0044e100, 0);
        DAT_0044e0f8->lpVtbl->set_palette(DAT_0044e0f8, DAT_0044e100);
    } else {
        DAT_0044e100->lpVtbl->set_entries(DAT_0044e100, 0, 0, 0x100, DAT_005730f0);
    }
}

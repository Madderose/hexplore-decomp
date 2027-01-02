#include <string.h>
#include "hexplore_types.h"

/* On-disk header of a PCX image (128 bytes). */
typedef struct Fun00401230PcxHeader {
    u8 manufacturer;
    u8 version;
    u8 encoding;
    u8 bits_per_pixel;
    u16 x_min;
    u16 y_min;
    u16 x_max;
    u16 y_max;
    u16 h_dpi;
    u16 v_dpi;
    u8 color_map[48];
    u8 reserved;
    u8 planes;
    u16 bytes_per_line;
    u16 palette_info;
    u16 h_screen_size;
    u16 v_screen_size;
    u8 filler[54];
} Fun00401230PcxHeader;

extern void *FUN_004157d0(s32 size, s32 tag);
extern void FUN_00415900(void *block);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern void FUN_00406f80(s32 handle, const void *data, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00401230
// src: EXE 0x00401230
/* Run-length encodes an 8-bit image and writes it out as a PCX file. */
s32 pcx_save_image(const char *path, u8 *pixels, u8 *palette, s32 width, s32 height)
{
    Fun00401230PcxHeader header;
    s32 remaining;
    s32 row;
    u8 *buffer;
    u8 *out;
    u8 *source;
    u8 *run;
    u8 value;
    s32 size;
    s32 handle;

    header.manufacturer = 10;
    header.version = 5;
    header.encoding = 1;
    header.bits_per_pixel = 8;
    header.x_min = 0;
    header.x_max = (u16)(width - 1);
    header.y_min = 0;
    header.y_max = (u16)(height - 1);
    header.h_dpi = 72;
    header.v_dpi = 72;
    header.reserved = 0;
    header.planes = 1;
    header.bytes_per_line = (u16)width;
    header.palette_info = 1;
    header.h_screen_size = 0;
    header.v_screen_size = 0;
    memset(header.color_map, 0, sizeof(header.color_map));
    memset(header.filler, 0, sizeof(header.filler));

    buffer = (u8 *)FUN_004157d0(height * width * 2, 0x8001);
    out = buffer;
    source = pixels;

    for (row = 0; row < height; row++) {
        remaining = width;
        while (remaining > 0) {
            value = *source;
            if (value < 0xc0) {
                if (remaining > 1) {
                    if (source[1] == value) {
                        run = out++;
                        *run = 0;
                        value = *source;
                        while (remaining > 0 && *source == value) {
                            (*run)++;
                            remaining--;
                            source++;
                            if (*run >= 63) {
                                break;
                            }
                        }
                        *run |= 0xc0;
                        *out++ = value;
                    } else {
                        *out = value;
                        source++;
                        out++;
                        remaining--;
                    }
                } else {
                    *out = value;
                    source++;
                    out++;
                    remaining--;
                }
            } else {
                if (remaining > 1) {
                    if (source[1] == value) {
                        run = out++;
                        *run = 0;
                        value = *source;
                        while (remaining > 0 && *source == value) {
                            (*run)++;
                            remaining--;
                            source++;
                            if (*run >= 63) {
                                break;
                            }
                        }
                        *run |= 0xc0;
                        *out++ = value;
                    } else {
                        *out++ = 0xc1;
                        *out++ = *source;
                    source++;
                        remaining--;
                    }
                } else {
                    *out++ = 0xc1;
                    *out++ = *source;
                    source++;
                    remaining--;
                }
            }
        }
    }

    *out = 0x0c;
    size = out - buffer + 1;

    handle = FUN_00406e40(path, 4);
    FUN_00406f80(handle, &header, sizeof(header));
    FUN_00406f80(handle, buffer, size);
    FUN_00406f80(handle, palette, 0x300);
    FUN_00407000(handle);
    FUN_00415900(buffer);
    return 1;
}

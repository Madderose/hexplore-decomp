/* <string.h> is not referenced, but it changes how MSVC 4.1 orders compares. */
#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00423360Buffer Fun00423360Buffer;

typedef struct Fun00423360BufferVtbl {
    void *slot_00[4];
    s32 (__stdcall *GetCurrentPosition)(Fun00423360Buffer *self, s32 *play_pos, s32 *write_pos);
    void *slot_14[6];
    s32 (__stdcall *Lock)(Fun00423360Buffer *self, u32 offset, u32 bytes, void **first_data,
                          u32 *first_size, void **second_data, u32 *second_size, u32 flags);
    void *slot_30;
    s32 (__stdcall *SetCurrentPosition)(Fun00423360Buffer *self, u32 position);
    void *slot_38;
    s32 (__stdcall *SetVolume)(Fun00423360Buffer *self, s32 volume);
    void *slot_40[2];
    s32 (__stdcall *Stop)(Fun00423360Buffer *self);
    s32 (__stdcall *Unlock)(Fun00423360Buffer *self, void *first_data, u32 first_size,
                            void *second_data, u32 second_size);
} Fun00423360BufferVtbl;

struct Fun00423360Buffer {
    Fun00423360BufferVtbl *lpVtbl;
};

extern Fun00423360Buffer *DAT_004ea444;
extern s32 DAT_004eba9c;
extern s32 DAT_004eb260;
extern s32 DAT_004ea418;
extern s32 DAT_004ea414;
extern s32 DAT_004eaec0;
extern s32 DAT_004ea448;
extern s32 DAT_004ea41c;
extern s32 DAT_004eb15c;
extern s32 DAT_004eb158;
extern s32 DAT_004d5e20;
extern s32 DAT_004d5e1c;
extern s32 DAT_004d5fb8[];

extern s32 FUN_00416b10(void);
extern void FUN_00423070(s32 data, void *destination, s32 offset, u32 size);

/* Table index for a fade that runs from -steps up to 0 over `duration` ms. */
static __inline s32 fade_index(s32 steps, u32 duration)
{
    return (u32)(FUN_00416b10() - DAT_004eb260) * steps / duration - steps;
}

/* Streaming sound buffer refill and fade-out update. */
// @hexplore 0x00423360
// src: EXE 0x00423360
s32 FUN_00423360(void)
{
    s32 play_pos;
    s32 write_pos;
    s32 space;
    s32 remaining;
    void *first_data;
    void *second_data;
    u32 first_size;
    u32 second_size;

    if (DAT_004eba9c != 0) {
        DAT_004ea444->lpVtbl->GetCurrentPosition(DAT_004ea444, &play_pos, &write_pos);
        if (play_pos >= DAT_004ea448) {
            space = play_pos - DAT_004ea448;
        } else {
            space = play_pos - DAT_004ea448 + DAT_004ea41c;
        }

        if (space >= 0x800) {
            if (DAT_004d5e20 != 0) {
                if (DAT_004d5e20 <= space) {
                    DAT_004d5e20 = 0;
                } else {
                    DAT_004d5e20 -= space;
                }
                if (DAT_004d5e20 == 0) {
                    DAT_004ea444->lpVtbl->Stop(DAT_004ea444);
                    DAT_004ea444->lpVtbl->SetCurrentPosition(DAT_004ea444, 0);
                    DAT_004ea448 = 0;
                    DAT_004eba9c = 0;
                }
            } else {
                remaining = DAT_004eaec0 - DAT_004eb158;
                if (remaining < space) {
                    space = remaining;
                }
            }

            if (space == 0) {
                if (DAT_004eb15c != 0) {
                    DAT_004eb158 = 0;
                } else {
                    DAT_004d5e20 = DAT_004ea41c - space;
                }
            } else if (DAT_004ea444->lpVtbl->Lock(DAT_004ea444, DAT_004ea448, space, &first_data,
                                                  &first_size, &second_data, &second_size,
                                                  0) == 0) {
                if (first_size != 0) {
                    FUN_00423070(DAT_004ea414, first_data, DAT_004eb158, first_size);
                    DAT_004ea448 = (first_size + DAT_004ea448) % DAT_004ea41c;
                    DAT_004eb158 += first_size;
                }
                if (second_size != 0) {
                    FUN_00423070(DAT_004ea414, second_data, DAT_004eb158, second_size);
                    DAT_004ea448 = (second_size + DAT_004ea448) % DAT_004ea41c;
                    DAT_004eb158 += second_size;
                }
                DAT_004ea444->lpVtbl->Unlock(DAT_004ea444, first_data, first_size, second_data,
                                             second_size);
            }
        }

        if (DAT_004ea418 == 1) {
            if ((u32)(FUN_00416b10() - DAT_004eb260) > 1000) {
                DAT_004ea444->lpVtbl->SetVolume(DAT_004ea444, -DAT_004d5fb8[-DAT_004d5e1c]);
                DAT_004ea418 = 0;
                return 0;
            }
            DAT_004ea444->lpVtbl->SetVolume(DAT_004ea444,
                                            -DAT_004d5fb8[fade_index(DAT_004d5e1c, 1000)]);
        }
        return 0;
    }
    return -1;
}

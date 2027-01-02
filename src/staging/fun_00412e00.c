/* <io.h> is not used by name; MSVC 4.1 only matches the register order with it. */
#include <io.h>
#include "hexplore_types.h"

#define MESSAGE_COUNT 10
#define MESSAGE_LIFETIME_MS 20000

typedef struct Fun00412e00Message {
    s32 timestamp;
    char text[0x100];
} Fun00412e00Message;

typedef struct Fun00412e00Font {
    u8 reserved_00[0x1c];
    s32 line_height;
    s32 line_spacing;
} Fun00412e00Font;

typedef struct Fun00412e00Lines {
    s32 line_count;
    char lines[25][80];
    s32 max_right;
} Fun00412e00Lines;

extern Fun00412e00Message DAT_0044bab8[MESSAGE_COUNT];
extern s32 DAT_0044c4e0;
extern Fun00412e00Font DAT_00573a00;

extern s32 FUN_00416b10(void);
extern s32 FUN_00416160(Fun00412e00Font *font, char *text, Fun00412e00Lines *out);
extern void FUN_004165f0(Fun00412e00Font *font, s32 mode, s32 line_count,
                         Fun00412e00Lines *lines, s32 source, s32 x, s32 first, s32 y);

static __inline s32 expire_messages(s32 now)
{
    Fun00412e00Message *msg = DAT_0044bab8;
    s32 any_active = 0;
    s32 i;

    for (i = 0; i < MESSAGE_COUNT; i++) {
        if (msg->timestamp + MESSAGE_LIFETIME_MS < now) {
            msg->timestamp = 0;
        }
        if (msg->timestamp != 0) {
            any_active = 1;
        }
        msg++;
    }
    return any_active;
}

// @hexplore 0x00412e00
// src: EXE 0x00412e00
void FUN_00412e00(s32 x, s32 y, s32 min_y)
{
    Fun00412e00Lines lines;
    s32 i;
    s32 idx;
    s32 line_y;

    if (!expire_messages(FUN_00416b10())) {
        return;
    }

    idx = DAT_0044c4e0 - 1;
    line_y = y;
    for (i = 0; i < MESSAGE_COUNT; i++) {
        if (idx < 0) {
            idx = MESSAGE_COUNT - 1;
        }
        if (DAT_0044bab8[idx].timestamp != 0) {
            lines.line_count = 0;
            FUN_00416160(&DAT_00573a00, DAT_0044bab8[idx].text, &lines);
            line_y -= lines.line_count * DAT_00573a00.line_spacing;
            line_y += (1 - lines.line_count) * DAT_00573a00.line_height;
            if (line_y < min_y) {
                DAT_0044bab8[idx].timestamp = 0;
            } else {
                FUN_004165f0(&DAT_00573a00, 0, lines.line_count, &lines, 0, x, 1, line_y);
            }
        }
        idx--;
    }
}

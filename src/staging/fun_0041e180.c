#include "hexplore_types.h"

struct Fun0041e180Map {
    u8 reserved_00[0x88];
    s32 width;
    s32 height;
};

struct Fun0041e180Object {
    u8 reserved_00[0x04];
    s32 kind;
    u8 reserved_08[0x04];
    s32 count;
};

struct Fun0041e180Player {
    u32 flags;
    u8 reserved_004[0x154];
    s32 choices[26];
    s32 choice_index;
    u8 reserved_1c4[0x04];
    s32 current;
    u8 reserved_1cc[0x10];
    struct Fun0041e180Map *map;
    u8 reserved_1e0[0xec];
    s32 expiry_a;
    s32 expiry_b;
    s32 expiry_c;
    u8 reserved_2d8[0x80];
    struct Fun0041e180Object *object;
    u8 reserved_35c[0x74];
};

struct Fun0041e180Kind {
    u32 flags;
    u8 reserved_04[0x18];
    s32 limit;
    u8 reserved_20[0x1c];
};

extern struct Fun0041e180Player DAT_0044e400[4];
extern struct Fun0041e180Kind DAT_004d70f4[];
extern s32 FUN_00416d70(void);
extern void FUN_0041c360(struct Fun0041e180Player *player);
extern void FUN_00425660(struct Fun0041e180Map *map, s32 x, s32 y, s32 value);

// @hexplore 0x0041e180
// src: EXE 0x0041e180
void FUN_0041e180(u32 command, s32 count)
{
    struct Fun0041e180Player *player;
    s32 now;
    s32 i;

    player = DAT_0044e400;
    now = FUN_00416d70();
    switch (command) {
    case 0:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 4) && !(player->flags & 0x1000)) {
                s32 choice = player->choices[player->choice_index];

                if (player->current != choice) {
                    player->current = choice;
                }
                FUN_0041c360(player);
            }
        }
        break;
    case 1:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 4) && !(player->flags & 0x1000)) {
                player->flags |= 0x20000;
                player->expiry_a = now + 60000;
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 4) && !(player->flags & 0x1000)) {
                player->flags |= 0x40000;
                player->expiry_b = now + 60000;
            }
        }
        break;
    case 3:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 4) && !(player->flags & 0x1000)) {
                player->flags |= 0x80000;
                player->expiry_c = now + 60000;
            }
        }
        break;
    case 4:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 8) && !(player->flags & 0x1000)) {
                struct Fun0041e180Object *object = player->object;

                if (object && (DAT_004d70f4[object->kind].flags & 2)
                    && DAT_004d70f4[object->kind].limit != -1) {
                    if (count <= 1) {
                        count = 1;
                    }
                    if (count > 999) {
                        count = 999;
                    }
                    object->count = count;
                }
            }
        }
        break;
    case 5:
        for (i = 0; i < 4; i++, player++) {
            if ((player->flags & 8) && !(player->flags & 0x1000)) {
                FUN_00425660(player->map, player->map->width / 2, player->map->height / 2, 0x3f);
                FUN_00425660(player->map, 0, 0, 0x3f);
                FUN_00425660(player->map, 0, player->map->height - 1, 0x3f);
                FUN_00425660(player->map, player->map->width - 1, 0, 0x3f);
                FUN_00425660(player->map, player->map->width - 1, player->map->height - 1, 0x3f);
                FUN_00425660(player->map, player->map->width / 2, 0, 0x3f);
                FUN_00425660(player->map, player->map->width / 2, player->map->height - 1, 0x3f);
                FUN_00425660(player->map, 0, player->map->height / 2, 0x3f);
                /* The original repeats the bottom-middle point here and never passes
                   the right-middle one. */
                FUN_00425660(player->map, player->map->width / 2, player->map->height - 1, 0x3f);
            }
        }
        break;
    }
}

#include "hexplore_types.h"
#include <string.h>

struct Fun0040ea00Cell {
    u8 data[0x88];
};

struct Fun0040ea00World {
    u8 reserved_00[0x50];
    struct Fun0040ea00Cell *cells;
};

struct Fun0040ea00Entry {
    s32 active;
    s32 kind;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    struct Fun0040ea00World *world;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    u8 reserved_24[0x10];
};

extern struct Fun0040ea00Entry DAT_00446050[120];
extern struct Fun0040ea00Entry DAT_004478b0[120];

extern void FUN_00403f60(struct Fun0040ea00Entry *entry);
extern s32 FUN_004042c0(struct Fun0040ea00Entry *entry);
extern void FUN_00404310(struct Fun0040ea00Entry *entry);
extern void FUN_0040aa00(struct Fun0040ea00Entry *entry);
extern void FUN_0040db80(struct Fun0040ea00Entry *entry);
extern void FUN_0040ec60(struct Fun0040ea00Entry *entry);
extern void FUN_0040edc0(struct Fun0040ea00Entry *entry);
extern void FUN_0040eeb0(struct Fun0040ea00Entry *entry);
extern void FUN_00411390(struct Fun0040ea00Entry *entry);
extern void FUN_00412f10(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_00413850(struct Fun0040ea00Entry *entry);
extern void FUN_004169f0(s32 code);
extern void FUN_00417a10(struct Fun0040ea00Cell *cell, s32 flag, s32 value);
extern void FUN_00417b50(struct Fun0040ea00Entry *entry);
extern void FUN_0041d9f0(struct Fun0040ea00Entry *entry);
extern void FUN_00423810(struct Fun0040ea00World *world, s32 index);
extern void FUN_00423ba0(struct Fun0040ea00Entry *entry);
extern void FUN_00426020(struct Fun0040ea00Entry *entry);

// @hexplore 0x0040ea00
// src: EXE 0x0040ea00
void FUN_0040ea00(void)
{
    struct Fun0040ea00Entry *orig;
    struct Fun0040ea00Entry *copy;

    memcpy(DAT_004478b0, DAT_00446050, sizeof(DAT_00446050));
    copy = DAT_004478b0;
    orig = DAT_00446050;
    do {
        if (copy->active != 0) {
            switch (copy->kind) {
            case 1:
                if (copy->field_0c == 1) {
                    FUN_00412f10(copy->field_10, copy->field_08, copy->field_1c);
                }
                orig->active = 0;
                break;
            case 2:
                orig->active = 0;
                FUN_00423ba0(orig);
                break;
            case 3:
                orig->active = 0;
                FUN_00417a10(&copy->world->cells[copy->field_1c], 0, copy->field_20);
                break;
            case 4:
                orig->active = 0;
                FUN_00417a10(&copy->world->cells[copy->field_1c], 1, copy->field_20);
                break;
            case 5:
                orig->active = 0;
                FUN_00423810(copy->world, copy->field_1c);
                break;
            case 6:
                orig->active = 0;
                FUN_00411390(orig);
                break;
            case 7:
                orig->active = 0;
                FUN_0040db80(orig);
                break;
            case 8:
                orig->active = 0;
                FUN_00426020(orig);
                break;
            case 9:
                orig->active = 0;
                FUN_0040ec60(orig);
                break;
            case 10:
                orig->active = 0;
                FUN_0040edc0(orig);
                break;
            case 11:
                orig->active = 0;
                FUN_00413850(orig);
                break;
            case 12:
                orig->active = 0;
                FUN_00417b50(orig);
                break;
            case 13:
                orig->active = 0;
                FUN_00403f60(orig);
                break;
            case 16:
                if (FUN_004042c0(orig) != 0) {
                    orig->active = 0;
                }
                break;
            case 17:
                FUN_0040eeb0(orig);
                orig->active = 0;
                break;
            case 18:
                FUN_00404310(orig);
                orig->active = 0;
                break;
            case 19:
                FUN_0040aa00(orig);
                orig->active = 0;
                break;
            case 20:
                FUN_0041d9f0(orig);
                orig->active = 0;
                break;
            default:
                FUN_004169f0(15);
                break;
            }
        }
        copy++;
        orig++;
    } while (orig < DAT_004478b0);
}

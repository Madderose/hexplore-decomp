#include "hexplore_types.h"

/* Built as C++: the C front end swaps the two loop registers. */

typedef struct Fun0042aa40Source {
    void* source;
    u32 field_04;
} Fun0042aa40Source;

typedef struct Fun0042aa40Voice {
    s32 source_index;
    u8 unknown_04[0x4c];
    s32 active;
} Fun0042aa40Voice;

extern "C" {

extern Fun0042aa40Source DAT_004eb268[10];
// @sym _DAT_004eb2b8 0x004eb2b8
extern Fun0042aa40Voice DAT_004eb2b8[10];
extern void FUN_0042ac90(s32 index);

// @hexplore 0x0042aa40
// src: EXE 0x0042aa40
s32 FUN_0042aa40(s32 source_index)
{
    s32 index;

    if (source_index != -1) {
        for (index = 0; index < 10; index++) {
            if (DAT_004eb2b8[index].active != 0
                && DAT_004eb2b8[index].source_index == source_index) {
                FUN_0042ac90(index);
            }
        }
        DAT_004eb268[source_index].source = 0;
    }
    return 0;
}

}

#include "hexplore_types.h"

extern s32 DAT_004eb780;
extern s32 DAT_004eb784;
extern s32 DAT_004eb788;

extern void FUN_004322a0(char* text);
extern int FUN_0042b010(const char* string, const char* format, ...);

// @hexplore 0x00406770
// src: EXE 0x00406770
s32 parse_level_command_arg(char* text)
{
    s32 first_value;
    s32 second_value;

    FUN_004322a0(text);
    switch (text[0]) {
    case 'E':
        if (FUN_0042b010(text, "E%dL%d", &first_value, &second_value) == 2) {
            DAT_004eb780 = first_value;
            DAT_004eb784 = second_value;
            DAT_004eb788 = 0;
        }
        break;
    }
    return 1;
}

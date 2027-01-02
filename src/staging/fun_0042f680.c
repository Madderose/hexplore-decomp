#include <windows.h>
#include <string.h>
#include "hexplore_types.h"

// @sym __imp__GetModuleFileNameA@12 0x005952a0
// @sym __imp__GetStdHandle@4 0x005952b0
// @sym __imp__WriteFile@20 0x0059526c

typedef struct Fun0042f680Message {
    s32 number;
    char *text;
} Fun0042f680Message;

/* Per-handle CRT record, 32 records to a block. */
typedef struct Fun0042f680IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun0042f680IoInfo;

extern Fun0042f680Message DAT_004e6838[17];
extern s32 DAT_004e61ac;
extern s32 DAT_004e61b0;
extern Fun0042f680IoInfo *DAT_0058c580[];

extern char *FUN_0042bce0(char *destination, const char *source, u32 count);
extern s32 FUN_00430c00(const char *text, const char *caption, u32 type);

/* Same shape as the C runtime routine that reports a runtime error. */
// @hexplore 0x0042f680
// src: CRT_LIB crt0msg.obj::__NMSG_WRITE
void crt_nmsg_write(s32 error_number)
{
    s32 index;
    DWORD written;

    for (index = 0; index < 17; index++) {
        if (DAT_004e6838[index].number == error_number) {
            break;
        }
    }

    if (DAT_004e6838[index].number == error_number) {
        if (DAT_004e61ac == 1 || (DAT_004e61ac == 0 && DAT_004e61b0 == 1)) {
            HANDLE output = (HANDLE)DAT_0058c580[0][2].os_handle;

            if (output == INVALID_HANDLE_VALUE) {
                output = GetStdHandle(STD_ERROR_HANDLE);
            }
            WriteFile(output, DAT_004e6838[index].text, strlen(DAT_004e6838[index].text),
                      &written, NULL);
        } else if (error_number != 252) {
            char program_name[260];
            char *shown_name;
            char message[160];

            if (!GetModuleFileNameA(NULL, program_name, sizeof(program_name))) {
                strcpy(program_name, "<program name unknown>");
            }

            shown_name = program_name;
            if (strlen(program_name) + 1 > 60) {
                shown_name += strlen(program_name) + 1 - 60;
                FUN_0042bce0(shown_name, "...", 3);
            }

            strcpy(message, "Runtime Error!\n\nProgram: ");
            strcat(message, shown_name);
            strcat(message, "\n\n");
            strcat(message, DAT_004e6838[index].text);

            FUN_00430c00(message, "Microsoft Visual C++ Runtime Library", 0x12010);
        }
    }
}

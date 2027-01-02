#include <windows.h>
#include <string.h>
#include "hexplore_types.h"

// @sym __imp__GetCPInfo@8 0x005952a4

#define FUN_0042EC80_PAGE_COUNT 5
#define FUN_0042EC80_TYPE_COUNT 4
#define FUN_0042EC80_CHAR_COUNT 257

/* Built-in description of one multibyte code page. */
typedef struct Fun0042ec80CodePage {
    int code_page;
    unsigned short case_info[6];
    unsigned char ranges[FUN_0042EC80_TYPE_COUNT][8];
} Fun0042ec80CodePage;

extern unsigned char DAT_004e6588[FUN_0042EC80_CHAR_COUNT];
extern int DAT_004e668c;
extern unsigned int DAT_004e6690;
extern unsigned short DAT_004e6698[6];
extern int DAT_004e66a4;
extern unsigned char DAT_004e66a8[FUN_0042EC80_TYPE_COUNT];
extern Fun0042ec80CodePage DAT_004e66b0[FUN_0042EC80_PAGE_COUNT];

extern int FUN_0042ee60(int code_page);
extern unsigned int FUN_0042eeb0(int code_page);
extern void FUN_0042ef10(void);

/* Same shape as the C runtime routine that selects the multibyte code page. */
// @hexplore 0x0042ec80
// src: CRT_LIB mbctype.obj::__setmbcp
int crt_setmbcp(int code_page)
{
    unsigned int page;
    unsigned int type;
    unsigned int ch;
    unsigned char *range;
    CPINFO info;

    code_page = FUN_0042ee60(code_page);

    if (code_page == DAT_004e668c) {
        return 0;
    }

    if (code_page == 0) {
        FUN_0042ef10();
        return 0;
    }

    for (page = 0; page < FUN_0042EC80_PAGE_COUNT; page++) {
        if (DAT_004e66b0[page].code_page == code_page) {
            memset(DAT_004e6588, 0, sizeof(DAT_004e6588));

            for (type = 0; type < FUN_0042EC80_TYPE_COUNT; type++) {
                for (range = DAT_004e66b0[page].ranges[type];
                     range[0] && range[1];
                     range += 2) {
                    for (ch = range[0]; ch <= range[1]; ch++) {
                        DAT_004e6588[ch + 1] |= DAT_004e66a8[type];
                    }
                }
            }

            DAT_004e668c = code_page;
            DAT_004e6690 = FUN_0042eeb0(code_page);
            for (type = 0; type < 6; type++) {
                DAT_004e6698[type] = DAT_004e66b0[page].case_info[type];
            }
            return 0;
        }
    }

    if (GetCPInfo(code_page, &info) == TRUE) {
        memset(DAT_004e6588, 0, sizeof(DAT_004e6588));

        if (info.MaxCharSize > 1) {
            for (range = info.LeadByte; range[0] && range[1]; range += 2) {
                for (ch = range[0]; ch <= range[1]; ch++) {
                    DAT_004e6588[ch + 1] |= 4;
                }
            }

            for (ch = 1; ch < 0xff; ch++) {
                DAT_004e6588[ch + 1] |= 8;
            }

            DAT_004e668c = code_page;
            DAT_004e6690 = FUN_0042eeb0(code_page);
        } else {
            DAT_004e668c = 0;
            DAT_004e6690 = 0;
        }
        for (type = 0; type < 6; type++) {
            DAT_004e6698[type] = 0;
        }
        return 0;
    }

    if (DAT_004e66a4 != 0) {
        FUN_0042ef10();
        return 0;
    }

    return -1;
}

/* <windows.h> is needed to reproduce the operand order of the dest address. */
#include <windows.h>

#include "hexplore_types.h"

extern u8 DAT_00453d20[];
extern u8 DAT_00473130[];

// @hexplore 0x00420070
// src: EXE 0x00420070
void FUN_00420070(u8* surface, s32 pitch, s32 unused, s32 x, s32 y)
{
    u8* source = DAT_00453d20;
    u8* dest = surface + x + (y + 0x12b) * pitch;

    // ORIGINAL-ASM: the loop reuses the frame pointer as the pitch register and pairs al/ah, bl/bh, dl/dh byte loads, which the compiler cannot emit
    __asm {
        mov ecx, 0A0h
        mov esi, source
        mov edi, dest
        xor ebx, ebx
        mov edx, pitch
        push ebp
        xor eax, eax
        mov ebp, edx
        xor edx, edx
    row_loop:
        push ecx
        push edi
        mov ecx, 96h
    pixel_loop:
        mov al, [esi]
        mov bl, [esi + 12Ch]
        mov bh, [esi + 258h]
        mov dl, [esi + 12Dh]
        mov ah, bl
        mov dh, [esi + 259h]
        mov bh, DAT_00473130[ebx]
        sub edi, ebp
        shl ebx, 10h
        mov ah, DAT_00473130[eax]
        or eax, ebx
        xor ebx, ebx
        mov [edi + ebp], eax
        mov bl, [esi + 1]
        mov bh, dl
        xor eax, eax
        sub edi, ebp
        mov dh, DAT_00473130[edx]
        shl edx, 10h
        mov bh, DAT_00473130[ebx]
        add esi, 2
        or edx, ebx
        xor ebx, ebx
        mov [edi + ebp], edx
        xor edx, edx
        dec ecx
        jnz pixel_loop
        pop edi
        pop ecx
        add esi, 12Ch
        add edi, 4
        dec ecx
        jnz row_loop
        pop ebp
    }
}

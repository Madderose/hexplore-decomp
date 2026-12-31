#include "hexplore_types.h"

// @hexplore 0x004217a0
// src: EXE 0x004217a0
s32 FUN_004217a0(const u8* tile_set, s32 tile_index, u16* surface, s32 x, s32 y)
{
    s32 rows_left;

    // ORIGINAL-ASM: pushad/popad around the whole body and al/ah run counters with dl/dh pixel pairing, none of which the compiler emits
    __asm {
        pushad
        mov edi, surface
        mov eax, x
        mov ebx, y
        and eax, 1FFh
        and ebx, 1FFh
        shl ebx, 9
        add eax, ebx
        add edi, eax
        add edi, eax
        mov esi, tile_set
        add esi, 10h
        mov ebx, tile_index
        mov eax, [esi + ebx*4]
        test eax, 0FF000000h
        je raw_tile
        mov ebx, eax
        and eax, 0FFFFFFh
        add esi, eax
        shr ebx, 18h
        xor eax, eax
        add ebx, esi
        mov rows_left, 10h
    packed_row:
        mov ecx, 10h
    packed_pixel:
        test al, 0FFh
        jne run_low
        test ah, 0FFh
        jne run_literal
        xor eax, eax
        mov al, [esi]
        inc esi
        test al, 80h
        je long_run
        mov dl, [esi]
        and al, 7Fh
        inc esi
        jmp put_pixel
    long_run:
        shl ax, 8
        jmp run_literal
    run_low:
        dec al
        jmp put_pixel
    run_literal:
        mov dl, [esi]
        dec ah
        inc esi
    put_pixel:
        mov dh, [ebx]
        inc ebx
        mov [edi], dx
        add edi, 2
        dec ecx
        jne packed_pixel
        add edi, 3E0h
        dec rows_left
        jne packed_row
        jmp done
    raw_tile:
        and eax, 0FFFFFFh
        add esi, eax
        mov edx, 10h
    raw_row:
        mov ecx, 8
        rep movsd
        add edi, 3E0h
        dec edx
        jne raw_row
    done:
        popad
    }
    return 0;
}

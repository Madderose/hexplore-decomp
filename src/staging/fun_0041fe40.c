#include <math.h>

#include "hexplore_types.h"

// @sym __ftol 0x0042af6c

extern u8 DAT_00453d28[];
extern u8 DAT_004541d8[];
extern s32 DAT_0044e128;
extern f64 DAT_00473128;
extern u8 DAT_004f30d0[];
extern s32 DAT_004f30ac;
extern s32 DAT_004f30b0;
extern s32 DAT_004f30b8;
extern s32 DAT_004f30bc;
extern s32 DAT_004f30c0;
extern s32 DAT_004f30c4;
extern s32 DAT_004f30c8;
extern s32 DAT_004f30cc;
extern s32 DAT_005730d0;
extern void FUN_00406dd0(void);

// @hexplore 0x0041fe40
// src: EXE 0x0041fe40
void FUN_0041fe40(u8* surface, const s32* base_entry, s32 start_x, s32 start_y, s32 angle)
{
    f64 radians;

    DAT_004f30ac = start_x;
    DAT_004f30b0 = start_y;
    DAT_004f30cc = *base_entry;
    DAT_005730d0 = DAT_004f30cc - 0x400000;
    radians = angle * 3.141592653589793;
    radians *= 0.0009765625;
    DAT_004f30c4 = (s32)(cos(radians) * 8388608.0);
    DAT_004f30c8 = (s32)(sin(radians) * 8388608.0);
    DAT_004f30b8 = -DAT_004f30c8;
    DAT_004f30bc = DAT_004f30c4;
    DAT_004f30c4 >>= 1;
    DAT_004f30c8 >>= 1;
    DAT_004f30c0 = (s32)(surface + DAT_0044e128 * 389);

    // ORIGINAL-ASM: pushad/popad around a call, the frame pointer reused as a coordinate register and counters kept on the stack across four nested loops, none of which the compiler emits
    __asm {
        push ebp
        mov esi, DAT_004f30ac
        mov ebp, DAT_004f30b0
        mov ecx, 280h
    block_loop:
        push ecx
        mov edi, offset DAT_004541d8
        mov ecx, 0FFFFFF6Ah
        fld qword ptr DAT_00473128
    clear_loop:
        fst qword ptr [edi + ecx*8]
        fst qword ptr [edi + ecx*8 + 8]
        add ecx, 2
        jl clear_loop
        fstp qword ptr [edi]
        mov edi, offset DAT_00453d28
        mov ecx, 4
    column_loop:
        push ecx
        push edi
        push esi
        mov ebx, 64h
        push ebp
        mov ecx, 0FFFFFFFFh
    step_loop:
        inc ecx
        cmp ecx, 190h
        ja column_done
        push esi
        and esi, 0FF800000h
        shr esi, 9
        push ebp
        and ebp, 0FF800000h
        xor eax, eax
        or esi, ebp
        shr esi, 0Dh
        add esi, offset DAT_004f30d0
        mov al, [esi]
        test al, 80h
        jne wall_cell
        add eax, ecx
        cmp eax, 190h
        ja clamp_floor
    floor_span:
        sub eax, ebx
        jbe step_next
        add ebx, eax
        mov dh, [esi + 1]
    floor_pixel:
        mov dl, [edi]
        add edi, 4
        test dl, dl
        jne floor_skip
        mov [edi - 4], dh
    floor_skip:
        dec eax
        jne floor_pixel
        jmp step_next
    clamp_floor:
        mov eax, 190h
        mov ecx, 190h
        jmp floor_span
    wall_cell:
        shl eax, 8
        mov edx, DAT_005730d0
        mov al, [esi + 1]
        shl eax, 7
        add eax, edx
        xor edx, edx
        mov dl, [eax]
        add edx, ecx
        cmp edx, 190h
        jb wall_in_range
        mov edx, 190h
    wall_in_range:
        sub edx, ebx
        jbe step_next
        lea esi, [eax + ebx + 2]
        xor edx, 0FFFFFFFFh
        sub esi, ecx
        inc edx
        push edi
        sub esi, edx
    wall_first:
        mov al, [edi]
        add edi, 4
        test al, al
        jne wall_skip
    wall_write:
        mov al, [esi + edx]
        inc edx
        mov [edi - 4], al
        jne wall_first
        pop edi
        jmp step_next
    wall_scan:
        mov al, [edi]
        add edi, 4
        test al, al
        je wall_write
    wall_skip:
        inc edx
        jne wall_scan
        pop edi
    step_next:
        pop ebp
        pop esi
        mov eax, DAT_004f30b8
        mov edx, DAT_004f30bc
        add esi, eax
        add ebp, edx
        jmp step_loop
    column_done:
        pop ebp
        pop esi
        pop edi
        pop ecx
        mov eax, DAT_004f30c4
        mov ebx, DAT_004f30c8
        add esi, eax
        add ebp, ebx
        inc edi
        dec ecx
        jne column_loop
        push esi
        mov esi, offset DAT_00453d28
        mov edi, DAT_004f30c0
        mov ecx, 12Ch
    copy_loop:
        mov eax, [esi]
        add esi, 4
        mov [edi], eax
        sub edi, 280h
        dec ecx
        jne copy_loop
        pop esi
        mov eax, DAT_004f30c0
        pop ecx
        add eax, 4
        test ecx, 3Fh
        jne no_update
        pushad
        call FUN_00406dd0
        popad
    no_update:
        mov DAT_004f30c0, eax
        sub ecx, 4
        jne block_loop
        pop ebp
    }
}

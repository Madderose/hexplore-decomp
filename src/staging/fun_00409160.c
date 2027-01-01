#include "hexplore_types.h"

extern s32 DAT_0044e128;
extern s32 DAT_0044e130;
extern s32 DAT_0044e134;
extern s32 DAT_0044e138;
extern s32 DAT_0044e13c;
extern u8* DAT_004e7488;
extern u8 DAT_004e748c;

// @hexplore 0x00409160
// src: EXE 0x00409160
void FUN_00409160(u8* surface, s32 x0, s32 y0, s32 x1, s32 y1, u8 color)
{
    // ORIGINAL-ASM: xchg register swaps, the frame pointer reused for clip outcodes and 16-bit register duplication ahead of rep stos, none of which the compiler emits
    __asm {
        mov al, color
        mov DAT_004e748c, al
        mov eax, surface
        mov DAT_004e7488, eax
        mov eax, x0
        mov ebx, y0
        mov ecx, x1
        mov edx, y1
        push ebp
        cmp eax, ecx
        jle clip_start
        xchg ecx, eax
        xchg ebx, edx
    clip_start:
        xor ebp, ebp
        cmp eax, DAT_0044e13c
        jge first_not_left
        or ebp, 1
        jmp first_y
    first_not_left:
        cmp eax, DAT_0044e138
        jg done
    first_y:
        cmp ebx, DAT_0044e130
        jge first_not_above
        or ebp, 8
        jmp first_coded
    first_not_above:
        cmp ebx, DAT_0044e134
        jle first_coded
        or ebp, 4
    first_coded:
        shl ebp, 8
        cmp ecx, DAT_0044e13c
        jl done
        cmp ecx, DAT_0044e138
        jle second_y
        or ebp, 2
    second_y:
        cmp edx, DAT_0044e130
        jge second_not_above
        or ebp, 8
        jmp second_coded
    second_not_above:
        cmp edx, DAT_0044e134
        jle second_coded
        or ebp, 4
    second_coded:
        mov esi, ebp
        shr esi, 8
        test esi, ebp
        jne done
        or esi, ebp
        and esi, 0FFh
        je draw_line
        mov edi, ecx
        sub edi, eax
        mov esi, edx
        sub esi, ebx
        test ebp, 100h
        je clip_first_above
        mov ebp, edx
        sub eax, DAT_0044e13c
        neg eax
        imul esi
        idiv edi
        add ebx, eax
        mov eax, DAT_0044e13c
        mov edx, ebp
        jmp clip_start
    clip_first_above:
        test ebp, 800h
        je clip_first_below
        mov ebp, edx
        xchg ebx, eax
        sub eax, DAT_0044e130
        neg eax
        imul edi
        idiv esi
        add eax, ebx
        mov ebx, DAT_0044e130
        mov edx, ebp
        jmp clip_start
    clip_first_below:
        test ebp, 400h
        je clip_second_right
        mov ebp, edx
        xchg ebx, eax
        sub eax, DAT_0044e134
        neg eax
        imul edi
        idiv esi
        add eax, ebx
        mov ebx, DAT_0044e134
        mov edx, ebp
        jmp clip_start
    clip_second_right:
        test ebp, 2
        je clip_second_above
        mov ecx, eax
        mov eax, DAT_0044e138
        sub eax, ecx
        imul esi
        idiv edi
        lea edx, [eax + ebx]
        mov eax, ecx
        mov ecx, DAT_0044e138
        jmp clip_start
    clip_second_above:
        test ebp, 8
        je clip_second_below
        mov ecx, eax
        mov eax, ebx
        sub eax, DAT_0044e130
        neg eax
        imul edi
        idiv esi
        mov edx, eax
        mov eax, ecx
        add ecx, edx
        mov edx, DAT_0044e130
        jmp clip_start
    clip_second_below:
        test ebp, 4
        je clip_start
        mov ecx, eax
        mov eax, ebx
        sub eax, DAT_0044e134
        neg eax
        imul edi
        idiv esi
        mov edx, eax
        mov eax, ecx
        add ecx, edx
        mov edx, DAT_0044e134
        jmp clip_start
    draw_line:
        mov esi, DAT_0044e128
        sub ecx, eax
        sub edx, ebx
        jns step_ready
        neg esi
        neg edx
    step_ready:
        imul ebx, DAT_0044e128
        mov edi, DAT_004e7488
        add edi, ebx
        add edi, eax
        mov al, DAT_004e748c
        cmp ecx, edx
        jl steep_line
        cmp edx, 0
        je flat_line
        mov ebp, ecx
        add ebp, ebp
        mov ebx, ecx
        add edx, edx
        inc ecx
        jmp shallow_pixel
    shallow_pixel:
        mov [edi], al
        inc edi
        sub ebx, edx
        jae shallow_same_row
        add ebx, ebp
        add edi, esi
        dec ecx
        jnz shallow_pixel
        jmp done
    shallow_same_row:
        dec ecx
        je done
        jmp shallow_pixel
    flat_line:
        inc ecx
        cmp ecx, 8
        jb short_run
        mov ah, al
        mov bx, ax
        shl eax, 10h
        mov ax, bx
        test edi, 1
        je word_align
        mov [edi], al
        inc edi
        dec ecx
    word_align:
        test edi, 2
        je fill_run
        mov [edi], ax
        add edi, 2
        sub ecx, 2
    fill_run:
        mov ebx, ecx
        shr ecx, 2
        rep stosd
        mov ecx, ebx
        and ecx, 3
        rep stosb
        jmp done
    short_run:
        rep stosb
        jmp done
    steep_line:
        xchg ecx, edx
        mov ebp, ecx
        add ebp, ebp
        mov ebx, ecx
        add edx, edx
        inc ecx
        jmp steep_pixel
    steep_pixel:
        mov [edi], al
        sub ebx, edx
        jae steep_same_column
        add ebx, ebp
        adc edi, esi
        dec ecx
        jnz steep_pixel
        jmp done
    steep_same_column:
        add edi, esi
        dec ecx
        je done
        jmp steep_pixel
    done:
        pop ebp
    }
}

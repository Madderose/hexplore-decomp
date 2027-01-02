#include <stdio.h>
#include "hexplore_types.h"

/* Per-handle CRT record, 32 records to a block. */
typedef struct Fun0042d3f0IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun0042d3f0IoInfo;

extern Fun0042d3f0IoInfo DAT_004e61f0;
extern Fun0042d3f0IoInfo *DAT_0058c580[];
extern FILE DAT_004e6920;
extern FILE DAT_004e6940;

extern s32 FUN_00430770(s32 file);
extern void FUN_00430720(FILE *stream);
extern s32 FUN_004304f0(s32 file, const void *buffer, u32 count);
extern s32 FUN_0042e100(s32 file, s32 offset, s32 origin);

#define FUN_0042d3f0_INFO(file) \
    (((file) != -1) ? DAT_0058c580[(file) >> 5] + ((file) & 0x1f) : &DAT_004e61f0)

/* Same shape as the C runtime routine that flushes a write buffer. */
// @hexplore 0x0042d3f0
// src: CRT_LIB _flsbuf.obj::__flsbuf
s32 crt_flsbuf(s32 character, FILE *source)
{
    FILE *stream;
    s32 file;
    s32 count;
    s32 written;

    stream = source;
    file = stream->_file;

    if (!(stream->_flag & (_IOWRT | 0x80)) || (stream->_flag & _IOSTRG)) {
        stream->_flag |= _IOERR;
        return EOF;
    }
    if (stream->_flag & _IOREAD) {
        stream->_cnt = 0;
        if (stream->_flag & _IOEOF) {
            stream->_ptr = stream->_base;
            stream->_flag &= ~_IOREAD;
        } else {
            stream->_flag |= _IOERR;
            return EOF;
        }
    }
    stream->_flag |= _IOWRT;
    stream->_flag &= ~_IOEOF;
    written = count = stream->_cnt = 0;

    if (!(stream->_flag & (_IOMYBUF | _IONBF | 0x100))) {
        if (!((stream == &DAT_004e6920 || stream == &DAT_004e6940) && FUN_00430770(file))) {
            FUN_00430720(stream);
        }
    }
    if (stream->_flag & (_IOMYBUF | 0x100)) {
        count = stream->_ptr - stream->_base;
        stream->_ptr = stream->_base + 1;
        stream->_cnt = stream->_bufsiz - 1;
        if (count > 0) {
            written = FUN_004304f0(file, stream->_base, count);
        } else if (FUN_0042d3f0_INFO(file)->flags & 0x20) {
            FUN_0042e100(file, 0, SEEK_END);
        }
        *stream->_base = (char)character;
    } else {
        count = 1;
        written = FUN_004304f0(file, &character, count);
    }
    if (written != count) {
        stream->_flag |= _IOERR;
        return EOF;
    }
    return character & 0xff;
}

#include <stdio.h>
#include "hexplore_types.h"

typedef struct Fun00430370IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun00430370IoInfo;

extern Fun00430370IoInfo DAT_004e61f0;
extern Fun00430370IoInfo *DAT_0058c580[];

extern void FUN_00430720(FILE *stream);
extern s32 FUN_0042e330(s32 file, void *buffer, u32 count);

#define FUN_00430370_INFO(file) \
    (((file) != -1) ? DAT_0058c580[(file) >> 5] + ((file) & 0x1f) : &DAT_004e61f0)

// @hexplore 0x00430370
// src: CRT_LIB _filbuf.obj::__filbuf
s32 crt_filbuf(FILE *source)
{
    FILE *stream;

    stream = source;

    if (!(stream->_flag & (_IOREAD | _IOWRT | 0x80)) || (stream->_flag & _IOSTRG)) {
        return EOF;
    }
    if (stream->_flag & _IOWRT) {
        stream->_flag |= _IOERR;
        return EOF;
    }
    stream->_flag |= _IOREAD;
    if (!(stream->_flag & (_IOMYBUF | _IONBF | 0x100))) {
        FUN_00430720(stream);
    } else {
        stream->_ptr = stream->_base;
    }
    stream->_cnt = FUN_0042e330(stream->_file, stream->_base, stream->_bufsiz);
    if (stream->_cnt == 0 || stream->_cnt == -1) {
        stream->_flag |= stream->_cnt ? _IOERR : _IOEOF;
        stream->_cnt = 0;
        return EOF;
    }
    if (!(stream->_flag & (_IOWRT | 0x80)) &&
        (FUN_00430370_INFO(stream->_file)->flags & 0x82) == 0x82) {
        stream->_flag |= 0x2000;
    }
    if (stream->_bufsiz == 512 && (stream->_flag & _IOMYBUF) && !(stream->_flag & 0x400)) {
        stream->_bufsiz = 4096;
    }
    stream->_cnt--;
    return 0xff & *stream->_ptr++;
}

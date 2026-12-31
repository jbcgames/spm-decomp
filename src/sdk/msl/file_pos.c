#include "msl_internal.h"

long _ftell(FILE* file) {
    int charsInUndoBuffer = 0;
    int position;
    unsigned char tmp_kind = file->mode.file_kind;

    if (!(tmp_kind == __disk_file || tmp_kind == __console_file) || file->state.error) {
        errno = 0x28;
        return -1L;
    }

    if (file->state.io_state == __neutral) {
        return file->position;
    }

    position = file->buffer_pos + (file->buffer_ptr - file->buffer);

    if (file->state.io_state >= __rereading) {
        charsInUndoBuffer = file->state.io_state - __rereading + 1;
        position -= charsInUndoBuffer;
    }

    if (!file->mode.binary_io) {
        int n = file->buffer_ptr - file->buffer - charsInUndoBuffer;
        unsigned char* p = (unsigned char*)file->buffer;

        while (n--) {
            if (*p++ == '\n') {
                position++;
            }
        }
    }

    return position;
}

long ftell(FILE* stream) {
    long retval;
    retval = _ftell(stream);
    return retval;
}

int _fseek(FILE* file, unsigned long offset, int mode) {
    fpos_t buffer_position;
    __pos_proc pos_proc;

    unsigned char tmp_kind = file->mode.file_kind;
    if (!(tmp_kind == __disk_file) || file->state.error) {
        errno = 0x28;
        return -1;
    }

    if (file->state.io_state == __writing) {
        if (__flush_buffer(file, 0) != __no_io_error) {
            file->state.error = 1;
            file->buffer_len = 0;
            errno = 0x28;
            return -1;
        }
    }

    if (mode == SEEK_CUR) {
        mode = SEEK_SET;
        if ((offset += _ftell(file)) < 0) {
            offset = 0;
        }
    }

    if ((mode != SEEK_END) && (file->mode.io_mode != __read_write) &&
        (file->state.io_state == __reading || file->state.io_state == __rereading)) {
        if ((offset >= file->buffer_pos) || !(offset < file->buffer_pos + (file->buffer_ptr - file->buffer))) {
            file->state.io_state = __neutral;
        }
    }

    if (!file->position_proc) {
        file->state.error = 1;
        file->buffer_len = 0;
        errno = 0x28;
        return -1;
    }

    pos_proc = file->position_proc;
    if ((*pos_proc)(file->handle, &offset, mode, file->ref_con)) {
        file->state.error = 1;
        file->buffer_len = 0;
        errno = 0x28;
        return -1;
    }

    file->state.io_state = __neutral;
    file->position = offset;
    file->buffer_len = 0;
    file->state.eof = 0;
    return 0;
}

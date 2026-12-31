#include "msl_internal.h"

void __close_all(void) {
    FILE* p = &__files[0];
    FILE* plast;

    while (p != 0) {
        if (p->mode.file_kind != __closed_file) {
            fclose(p);
        }
        plast = p;
        p = p->next_file_struct;
        if (plast->is_dynamically_allocated) {
            free(plast);
        } else {
            plast->mode.file_kind = __unavailable_file;
            if ((p != 0) && p->is_dynamically_allocated) {
                plast->next_file_struct = 0;
            }
        }
    }
}

unsigned int __flush_all(void) {
    unsigned int retval = 0;
    FILE* __stream = &__files[0];

    while (__stream) {
        if (__stream->mode.file_kind != __closed_file) {
            if (fflush(__stream)) {
                retval = (unsigned int)EOF;
            }
        }
        __stream = __stream->next_file_struct;
    }
    return retval;
}

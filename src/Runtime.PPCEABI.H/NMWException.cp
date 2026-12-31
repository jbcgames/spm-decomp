extern "C" void abort(void);

typedef void (*terminate_handler)(void);
typedef void (*unexpected_handler)(void);

extern "C" {
void dthandler(void) {
    abort();
}

void terminate(void);

void duhandler(void) {
    terminate();
}

static terminate_handler thandler = dthandler;
static unexpected_handler uhandler = duhandler;

void terminate(void) {
    thandler();
}

void unexpected(void) {
    uhandler();
}

char __throw_catch_compare(const char* throwtype, const char* catchtype, long* offset_result) {
    const char *cptr1, *cptr2;

    *offset_result = 0;
    if ((cptr2 = catchtype) == 0) {
        return 1;
    }

    cptr1 = throwtype;

    if (*cptr2 == 'P') {
        cptr2++;
        if (*cptr2 == 'C') {
            cptr2++;
        }
        if (*cptr2 == 'V') {
            cptr2++;
        }
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return 1;
            }
        }
        cptr2 = catchtype;
    }

    switch (*cptr1) {
    case '*':
    case '!':
        if (*cptr1++ != *cptr2++) {
            return 0;
        }
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    long offset;
                    for (offset = 0; *cptr1 != '!';) {
                        offset = offset * 10 + *cptr1++ - '0';
                    }
                    *offset_result = offset;
                    return 1;
                }
            } else {
                while (*cptr1++ != '!') {}
                while (*cptr1++ != '!') {}
                if (*cptr1 == 0) {
                    return 0;
                }
                cptr2 = catchtype + 1;
            }
        }
    }

    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        cptr1++;
        cptr2++;
        if (*cptr2 == 'C') {
            if (*cptr1 == 'C') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'C') {
            return 0;
        }
        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'V') {
            return 0;
        }
    }

    for (; *cptr1 == *cptr2; cptr1++, cptr2++) {
        if (*cptr1 == 0) {
            return 1;
        }
    }
    return 0;
}
}

typedef void* (*ctor_dtor_ptr)(void*, short);

class __partial_array_destructor {
private:
    void* p;
    unsigned long size;
    unsigned long n;
    ctor_dtor_ptr dtor;

public:
    unsigned long i;

    __partial_array_destructor(void* array, unsigned long elementsize, unsigned long nelements, ctor_dtor_ptr destructor) {
        p = array;
        size = elementsize;
        n = nelements;
        dtor = destructor;
        i = n;
    }

    ~__partial_array_destructor() {
        char* ptr;
        if (i < n && dtor) {
            for (ptr = (char*)p + size * i; i > 0; i--) {
                ptr -= size;
                dtor(ptr, -1);
            }
        }
    }
};

extern "C" void __construct_array(void* ptr, ctor_dtor_ptr ctor, ctor_dtor_ptr dtor, unsigned long size, unsigned long n) {
    __partial_array_destructor pad(ptr, size, n, dtor);
    char* p;

    for (pad.i = 0, p = (char*)ptr; pad.i < n; pad.i++, p += size) {
        ctor(p, 1);
    }
}

extern "C" void __destroy_arr(void* block, ctor_dtor_ptr dtor, unsigned long size, unsigned long n) {
    char* p;

    for (p = (char*)block + size * n; n > 0; n--) {
        p -= size;
        dtor(p, -1);
    }
}

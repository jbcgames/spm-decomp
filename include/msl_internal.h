#ifndef MSL_INTERNAL_H
#define MSL_INTERNAL_H

typedef unsigned long size_t;
typedef unsigned short wchar_t;
typedef unsigned long __file_handle;
typedef unsigned long fpos_t;

typedef struct {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} __file_modes;

typedef struct {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} __file_state;

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file
};

enum __open_modes {
    __must_exist,
    __create_if_necessary,
    __create_or_truncate
};

enum __file_orientation {
    __unoriented,
    __char_oriented,
    __wide_oriented
};

enum __io_modes {
    __read = 1,
    __write = 2,
    __read_write = 3,
    __append = 4
};

enum __io_states {
    __neutral,
    __writing,
    __reading,
    __rereading
};

enum __io_results {
    __no_io_error,
    __io_error,
    __io_EOF
};

#define _IONBF 0
#define _IOLBF 1
#define _IOFBF 2

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define EOF (-1)

typedef int (*__pos_proc)(__file_handle file, fpos_t* position, int mode, void* ref_con);
typedef int (*__io_proc)(__file_handle file, unsigned char* buff, size_t* count, void* ref_con);
typedef int (*__close_proc)(__file_handle file);

typedef struct _FILE {
    __file_handle handle;
    __file_modes mode;
    __file_state state;
    unsigned char is_dynamically_allocated;
    unsigned char char_buffer;
    unsigned char char_buffer_overflow;
    unsigned char ungetc_buffer[2];
    wchar_t ungetwc_buffer[2];
    unsigned long position;
    unsigned char* buffer;
    unsigned long buffer_size;
    unsigned char* buffer_ptr;
    unsigned long buffer_len;
    unsigned long buffer_alignment;
    unsigned long saved_buffer_len;
    unsigned long buffer_pos;
    __pos_proc position_proc;
    __io_proc read_proc;
    __io_proc write_proc;
    __close_proc close_proc;
    void* ref_con;
    struct _FILE* next_file_struct;
} FILE;

extern FILE __files[];
extern int errno;

extern void free(void* ptr);
extern void* memcpy(void* dst, const void* src, size_t n);
extern void* memchr(const void* s, int c, size_t n);
extern void* __memrchr(const void* s, int c, size_t n);
extern int fwide(FILE* stream, int mode);
extern void __prep_buffer(FILE* file);
extern int __flush_buffer(FILE* file, size_t* bytes_flushed);
extern int fclose(FILE* file);
extern int fflush(FILE* file);
extern long _ftell(FILE* file);

#endif

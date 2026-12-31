struct __locale_ctype {
    char* name;
    unsigned short* ctype_map_ptr;
    unsigned char* upper_map_ptr;
    unsigned char* lower_map_ptr;
    unsigned char* lower_map_ptr2;
};

struct __locale {
    struct __locale* next_locale;
    char locale_name[48];
    void* collate_cmpt_ptr;
    struct __locale_ctype* ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

static inline int tolower(int c) {
    return (c < 0 || c >= 0x100) ? c : (int)_current_locale.ctype_cmpt_ptr->lower_map_ptr2[c];
}

char* strlwr(char* string) {
    char* s = string;
    while (*s != 0) {
        *s = (char)tolower(*s);
        s++;
    }
    return string;
}

int stricmp(const char* s1, const char* s2) {
    char c1, c2;
    while (1) {
        c1 = (char)tolower(*s1++);
        c2 = (char)tolower(*s2++);
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
        if (c1 == 0) {
            return 0;
        }
    }
}

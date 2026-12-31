typedef unsigned long size_t;

__declspec(weak) size_t strlen(const char* str) {
    size_t len = -1;
    unsigned char* p = (unsigned char*)str - 1;
    do {
        len++;
    } while (*++p);
    return len;
}

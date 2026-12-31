typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

typedef struct CXCompressionHeader {
    u8 compType;
    u8 compParam;
    u8 padding_[2];
    u32 destSize;
} CXCompressionHeader;

static inline u32 CXiConvertEndian_(u32 x) {
    return ((x & 0xFF000000U) >> 24) |
           ((x & 0x00FF0000U) >> 8) |
           ((x & 0x0000FF00U) << 8) |
           ((x & 0x000000FFU) << 24);
}

u32 CXGetUncompressedSize(const void *src);
void CXUncompressLZ(const void *src, void *dst);
CXCompressionHeader CXGetCompressionHeader(const void *src);

u32 CXGetUncompressedSize(const void *src) {
    u32 size = CXiConvertEndian_(*(const u32 *)src) >> 8;
    if (size == 0) {
        size = CXiConvertEndian_(*((const u32 *)src + 1));
    }
    return size;
}

void CXUncompressLZ(const void *src, void *dst) {
    const u8 *pSrc = (const u8 *)src;
    u8 *pDst = (u8 *)dst;
    u32 size = CXiConvertEndian_(*(const u32 *)pSrc) >> 8;
    u32 isExFormat = (u32)(*pSrc & 0x0F);
    pSrc += 4;
    (void)isExFormat;
    if (size == 0) {
        size = CXiConvertEndian_(*(const u32 *)pSrc);
        pSrc += 4;
    }

    while (size != 0) {
        u32 i;
        u32 flags = *pSrc++;
        for (i = 0; i < 8; ++i) {
            if (!(flags & 0x80)) {
                *pDst++ = *pSrc++;
                size--;
            } else {
                s32 length = (*pSrc >> 4) + 3;
                s32 offset = ((*pSrc & 0xF) << 8) | pSrc[1];
                pSrc += 2;
                offset += 1;
                size -= (u32)length;
                do {
                    *pDst = pDst[-offset];
                    pDst++;
                } while (--length > 0);
            }
            if (size == 0) {
                break;
            }
            flags <<= 1;
        }
    }
}

CXCompressionHeader CXGetCompressionHeader(const void *src) {
    CXCompressionHeader header;

    header.compType = (u8)((*(const u8 *)src & 0xF0) >> 4);
    header.compParam = (u8)(*(const u8 *)src & 0x0F);
    header.destSize = CXiConvertEndian_(*(const u32 *)src) >> 8;
    if (header.destSize == 0) {
        header.destSize = CXiConvertEndian_(*((const u32 *)src + 1));
    }
    return header;
}

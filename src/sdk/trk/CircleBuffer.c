#include <common.h>
extern void* memcpy(void* dst, const void* src, u32 n);

typedef struct CircleBuffer {
    u8* mStartPtr;
    u8* mEndPtr;
    u8* mBuffer;
    u32 mSize;
    u32 mBytesToRead;
    u32 mBytesToWrite;
    u32 mSection;
} CircleBuffer;

extern void MWInitializeCriticalSection(u32* section);
extern void MWEnterCriticalSection(u32* section);
extern void MWExitCriticalSection(u32* section);

int CircleBufferReadBytes(CircleBuffer* cb, u8* buf, u32 size) {
    u32 r29;

    if (size > cb->mBytesToRead) {
        return -1;
    }
    MWEnterCriticalSection(&cb->mSection);
    r29 = cb->mSize - (u32)(cb->mStartPtr - cb->mBuffer);
    if (size < r29) {
        memcpy(buf, cb->mStartPtr, size);
        cb->mStartPtr += size;
    } else {
        memcpy(buf, cb->mStartPtr, r29);
        memcpy(buf + r29, cb->mBuffer, size - r29);
        cb->mStartPtr = cb->mBuffer + size - r29;
    }

    if (cb->mSize == (u32)(cb->mStartPtr - cb->mBuffer)) {
        cb->mStartPtr = cb->mBuffer;
    }

    cb->mBytesToWrite += size;
    cb->mBytesToRead -= size;
    MWExitCriticalSection(&cb->mSection);
    return 0;
}

int CircleBufferWriteBytes(CircleBuffer* cb, u8* buf, u32 size) {
    u32 r29;

    if (size > cb->mBytesToWrite) {
        return -1;
    }
    MWEnterCriticalSection(&cb->mSection);
    r29 = cb->mSize - (u32)(cb->mEndPtr - cb->mBuffer);
    if (r29 >= size) {
        memcpy(cb->mEndPtr, buf, size);
        cb->mEndPtr += size;
    } else {
        memcpy(cb->mEndPtr, buf, r29);
        memcpy(cb->mBuffer, buf + r29, size - r29);
        cb->mEndPtr = cb->mBuffer + size - r29;
    }

    if (cb->mSize == (u32)(cb->mEndPtr - cb->mBuffer)) {
        cb->mEndPtr = cb->mBuffer;
    }

    cb->mBytesToWrite -= size;
    cb->mBytesToRead += size;
    MWExitCriticalSection(&cb->mSection);
    return 0;
}

void CircleBufferInitialize(CircleBuffer* cb, u8* buf, u32 size) {
    cb->mBuffer = buf;
    cb->mSize = size;
    cb->mStartPtr = cb->mBuffer;
    cb->mEndPtr = cb->mBuffer;
    cb->mBytesToRead = 0;
    cb->mBytesToWrite = cb->mSize;
    MWInitializeCriticalSection(&cb->mSection);
}

u32 CBGetBytesAvailableForRead(CircleBuffer* cb) {
    return cb->mBytesToRead;
}

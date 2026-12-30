#include "MetroTRK/trk.h"

ui32 TRK_strlen(const char* str);
void OutputData(void* data, int length);

typedef struct TRKCommandHeader {
    ui32 msgLength;
    ui8 command;
    ui8 pad[3];
    union {
        struct {
            ui32 handle;
            ui32 offset;
            ui8 mode;
        } pos;
        struct {
            ui32 handle;
        } close;
        struct {
            ui8 mode;
            ui8 pad2[3];
            ui16 nameLen;
        } open;
        struct {
            ui32 handle;
            ui16 length;
        } access;
    } u;
    ui8 reserved[0x40 - 0x14];
} TRKCommandHeader;

DSError TRKRequestSend(TRKBuffer* msgBuf, int* bufferId, ui32 p1, ui32 p2, int p3);

DSError HandlePositionFileSupportRequest(ui32 file_handle, ui32* offset, ui8 mode, ui32* io_result) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKBuffer* buffer1;
    TRKBuffer* buffer2;
    ui8 header[0x40];

    TRK_memset(header, 0, 0x40);
    header[0x04] = 0xD4;
    *(ui32*)(header + 0x00) = 0x40;
    *(ui32*)(header + 0x08) = file_handle;
    *(ui32*)(header + 0x0C) = *offset;
    header[0x10] = mode;

    error = TRKGetFreeBuffer(&bufferId, &buffer1);
    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer1, header, 0x40);
    }

    if (error == kNoError) {
        *io_result = 0;
        *offset = (ui32)-1;

        error = TRKRequestSend(buffer1, &replyBufferId, 3, 3, 0);
        if (error == kNoError) {
            buffer2 = TRKGetBuffer(replyBufferId);
            if (buffer2 != 0) {
                *io_result = *(ui32*)(buffer2->data + 0x10);
                *offset = *(ui32*)(buffer2->data + 0x18);
            }
        }
        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError HandleCloseFileSupportRequest(ui32 file_handle, ui32* io_result) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKBuffer* buffer1;
    TRKBuffer* buffer2;
    ui8 header[0x40];

    TRK_memset(header, 0, 0x40);
    header[0x04] = 0xD3;
    *(ui32*)(header + 0x00) = 0x40;
    *(ui32*)(header + 0x08) = file_handle;

    error = TRKGetFreeBuffer(&bufferId, &buffer1);
    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer1, header, 0x40);
    }

    if (error == kNoError) {
        *io_result = 0;
        error = TRKRequestSend(buffer1, &replyBufferId, 3, 3, 0);
        if (error == kNoError) {
            buffer2 = TRKGetBuffer(replyBufferId);
        }
        if (error == kNoError) {
            *io_result = *(ui32*)(buffer2->data + 0x10);
        }
        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError HandleOpenFileSupportRequest(const char* path, ui8 mode, ui32* file_handle, ui32* io_result) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKBuffer* buffer1;
    TRKBuffer* buffer2;
    ui8 header[0x40];

    TRK_memset(header, 0, 0x40);
    *file_handle = 0;
    header[0x04] = 0xD2;
    *(ui32*)(header + 0x00) = TRK_strlen(path) + 0x41;
    header[0x08] = mode;
    *(ui16*)(header + 0x0C) = (ui16)(TRK_strlen(path) + 1);

    TRKGetFreeBuffer(&bufferId, &buffer1);
    error = TRKAppendBuffer_ui8(buffer1, header, 0x40);
    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer1, (const ui8*)path, (int)(TRK_strlen(path) + 1));
    }

    if (error == kNoError) {
        *io_result = 0;
        error = TRKRequestSend(buffer1, &replyBufferId, 7, 3, 0);
        if (error == kNoError) {
            buffer2 = TRKGetBuffer(replyBufferId);
        }
        *io_result = *(ui32*)(buffer2->data + 0x10);
        *file_handle = *(ui32*)(buffer2->data + 0x08);
        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError TRKRequestSend(TRKBuffer* msgBuf, int* bufferId, ui32 p1, ui32 p2, int p3) {
    DSError error = kNoError;
    TRKBuffer* buffer;
    ui32 timer;
    int tries = (int)p2 + 1;
    ui8 msg_command;
    ui8 msg_error;
    BOOL badReply = 1;

    *bufferId = kInvalidMessageBufferId;

    while (tries != 0 && *bufferId == kInvalidMessageBufferId && error == kNoError) {
        error = TRKMessageSend(msgBuf);
        if (error == kNoError) {
            if (p3) {
                timer = 0;
            }

            while (1) {
                do {
                    *bufferId = TRKTestForPacket();
                    if (*bufferId != kInvalidMessageBufferId) {
                        break;
                    }
                } while (!p3 || ++timer < 79999980);

                if (*bufferId == kInvalidMessageBufferId) {
                    break;
                }

                badReply = 0;
                buffer = TRKGetBuffer(*bufferId);
                TRKSetBufferPosition(buffer, 0);
                OutputData(buffer->data, buffer->length);
                msg_command = buffer->data[4];

                if (msg_command >= 0x80) {
                    break;
                }

                TRKProcessInput(*bufferId);
                *bufferId = kInvalidMessageBufferId;
            }

            if (*bufferId != kInvalidMessageBufferId) {
                if (buffer->length < 0x40) {
                    badReply = 1;
                }

                if (error == kNoError && !badReply) {
                    msg_error = buffer->data[8];
                }

                if (error == kNoError && !badReply) {
                    if ((int)msg_command != 0x80 || (int)msg_error != 0) {
                        badReply = 1;
                    }
                }

                if (error != kNoError || badReply) {
                    TRKReleaseBuffer(*bufferId);
                    *bufferId = kInvalidMessageBufferId;
                }
            }
        }
        tries--;
    }

    if (*bufferId == kInvalidMessageBufferId) {
        error = 0x800;
    }

    return error;
}

DSError TRKSuppAccessFile(ui32 file_handle, ui8* data, ui32* count, ui32* io_result, BOOL need_reply, BOOL read) {
    DSError error;
    int replyBufferId;
    TRKBuffer* replyBuffer;
    int bufferId;
    TRKBuffer* buffer;
    ui32 length;
    ui32 done;
    ui8 replyIOResult;
    ui16 replyLength;
    BOOL exit;
    ui8 header[0x40];

    if (data == 0 || *count == 0) {
        return 2;
    }

    exit = 0;
    *io_result = 0;
    done = 0;
    error = kNoError;

    while (!exit && done < *count && error == kNoError && *io_result == 0) {
        TRK_memset(header, 0, 0x40);
        if (*count - done > 0x800) {
            length = 0x800;
        } else {
            length = *count - done;
        }

        header[0x04] = read ? 0xD1 : 0xD0;
        *(ui32*)(header + 0x00) = read ? 0x40 : (length + 0x40);
        *(ui32*)(header + 0x08) = file_handle;
        *(ui16*)(header + 0x0C) = (ui16)length;

        TRKGetFreeBuffer(&bufferId, &buffer);
        error = TRKAppendBuffer_ui8(buffer, header, 0x40);

        if (!read && error == kNoError) {
            error = TRKAppendBuffer_ui8(buffer, data + done, (int)length);
        }

        if (error == kNoError) {
            if (need_reply) {
                BOOL wait = !(read && file_handle == 0);
                error = TRKRequestSend(buffer, &replyBufferId, read ? 5 : 5, 3, wait);
                if (error == kNoError) {
                    replyBuffer = TRKGetBuffer(replyBufferId);
                }

                replyIOResult = (ui8)(*(ui32*)(replyBuffer->data + 0x10));
                replyLength = *(ui16*)(replyBuffer->data + 0x14);

                if (read && error == kNoError && replyLength <= length) {
                    TRKSetBufferPosition(replyBuffer, 0x40);
                    error = TRKReadBuffer_ui8(replyBuffer, data + done, replyLength);
                    if (error == kMessageBufferReadError) {
                        error = kNoError;
                    }
                }

                if (replyLength != length) {
                    length = replyLength;
                    exit = 1;
                }

                *io_result = replyIOResult;
                TRKReleaseBuffer(replyBufferId);
            } else {
                error = TRKMessageSend(buffer);
            }
        }

        TRKReleaseBuffer(bufferId);
        done += length;
    }

    *count = done;
    return error;
}

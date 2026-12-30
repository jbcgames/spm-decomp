#include <common.h>

static s32 IpcNumPendingReqs;
static s32 IpcNumUnIssuedReqs;
static u32 IpcReqPtrArray[32];
static s32 IpcFdArray[32];

void IPCiProfInit(void);
void IPCiProfQueueReq(void *req, s32 fd);
void IPCiProfAck(void);
void IPCiProfReply(void *req, s32 fd);

void IPCiProfInit(void) {
    u32 i;
    IpcNumPendingReqs = 0;
    IpcNumUnIssuedReqs = 0;
    for (i = 0; i < 32; i++) {
        IpcReqPtrArray[i] = 0;
        IpcFdArray[i] = -1;
    }
}

void IPCiProfQueueReq(void *req, s32 fd) {
    s32 i;
    IpcNumPendingReqs++;
    IpcNumUnIssuedReqs++;
    for (i = 0; i < 32; i++) {
        if (IpcReqPtrArray[i] == 0 && IpcFdArray[i] == -1) {
            IpcReqPtrArray[i] = (u32)req;
            IpcFdArray[i] = fd;
            break;
        }
    }
}

void IPCiProfAck(void) {
    IpcNumUnIssuedReqs--;
}

void IPCiProfReply(void *req, s32 fd) {
    u32 i;
    IpcNumPendingReqs--;
    for (i = 0; i < 32; i++) {
        if (IpcReqPtrArray[i] == (u32)req && IpcFdArray[i] == fd) {
            IpcReqPtrArray[i] = 0;
            IpcFdArray[i] = -1;
            break;
        }
    }
}

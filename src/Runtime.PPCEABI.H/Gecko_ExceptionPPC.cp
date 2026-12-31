#include <stddef.h>

extern "C" {
void terminate(void);
void unexpected(void);
char __throw_catch_compare(const char* throwtype, const char* catchtype, long* offset_result);
}

#define MAXFRAGMENTS 1

typedef struct ProcessInfo {
    void* exception_info;
    char* TOC;
    int active;
} ProcessInfo;

typedef struct FragmentInfo {
    void* exception_start;
    void* exception_end;
    char* code_start;
    char* code_end;
    char* data_start;
    char* data_end;
    char* TOC;
    int active;
} FragmentInfo;

typedef struct __eti_init_info {
    void* eti_start;
    void* eti_end;
    void* code_start;
    unsigned long code_size;
} __eti_init_info;

typedef struct ExceptionTableIndex {
    unsigned long function_offset;
    unsigned long eti_field;
    unsigned long exception_offset;
} ExceptionTableIndex;

#define ETI_GetDirectStore(x) (((x) >> 31) & 1)
#define ETI_GetFunctionSize(x) ((x) & 0x7FFFFFFFUL)

typedef struct ExceptionTableSmall {
    unsigned short et_field;
} ExceptionTableSmall;

typedef struct ExceptionTableLarge {
    unsigned short et_field1;
    unsigned short et_field2;
} ExceptionTableLarge;

#define ET_GetSavedCR(x) (((x) >> 15) & 1)
#define ET_GetSavedGPRs(x) (((int)(x) >> 11))
#define ET_GetSavedFPRs(x) (((x) >> 6) & 0x1F)
#define ET_GetIsLargeFrame(x) (((x) >> 5) & 1)
#define ET_GetHasFramePtr(x) (((x) >> 4) & 1)
#define ET_GetIsLargeTable(x) (((x) >> 3) & 1)
#define ET_GetHasElfVector(x) (((x) >> 1) & 1)

typedef unsigned char exaction_type;

#define EXACTION_ENDBIT 0x80
#define EXACTION_MASK 0x7F

#define EXACTION_ENDOFLIST 0
#define EXACTION_BRANCH 1
#define EXACTION_DESTROYLOCAL 2
#define EXACTION_DESTROYLOCALCOND 3
#define EXACTION_DESTROYLOCALPOINTER 4
#define EXACTION_DESTROYLOCALARRAY 5
#define EXACTION_DESTROYBASE 6
#define EXACTION_DESTROYMEMBER 7
#define EXACTION_DESTROYMEMBERCOND 8
#define EXACTION_DESTROYMEMBERARRAY 9
#define EXACTION_DELETEPOINTER 10
#define EXACTION_DELETEPOINTERCOND 11
#define EXACTION_CATCHBLOCK 12
#define EXACTION_ACTIVECATCHBLOCK 13
#define EXACTION_TERMINATE 14
#define EXACTION_SPECIFICATION 15
#define EXACTION_CATCHBLOCK_32 16

typedef struct ex_destroylocal {
    exaction_type action;
    unsigned char unused;
    short local;
    void* dtor;
} ex_destroylocal;

#define ex_destroylocalcond_GetRegCond(field) ((int)(field) >> 7)
#define ex_destroylocalpointer_GetRegPointer(field) ((int)(field) >> 7)
#define ex_destroymember_GetRegPointer(field) ((int)(field) >> 7)
#define ex_destroymembercond_GetRegCond(field) (((field) >> 7) & 1)
#define ex_destroymembercond_GetRegPointer(field) (((field) >> 6) & 1)
#define ex_destroymemberarray_GetRegPointer(field) ((int)(field) >> 7)
#define ex_deletepointer_GetRegPointer(field) ((int)(field) >> 7)
#define ex_deletepointercond_GetRegCond(field) (((field) >> 7) & 1)
#define ex_deletepointercond_GetRegPointer(field) (((field) >> 6) & 1)

typedef struct ex_destroylocalcond {
    exaction_type action;
    unsigned char action_param;
    short cond;
    short local;
    void* dtor;
} ex_destroylocalcond;

typedef struct ex_destroylocalpointer {
    exaction_type action;
    unsigned char action_param;
    short pointer;
    void* dtor;
} ex_destroylocalpointer;

typedef struct ex_destroylocalarray {
    exaction_type action;
    unsigned char unused;
    short localarray;
    unsigned short elements;
    unsigned short element_size;
    void* dtor;
} ex_destroylocalarray;

typedef struct ex_destroymember {
    exaction_type action;
    unsigned char action_param;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroymember;

typedef struct ex_destroymembercond {
    exaction_type action;
    unsigned char action_param;
    short cond;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroymembercond;

typedef struct ex_destroymemberarray {
    exaction_type action;
    unsigned char action_param;
    short objectptr;
    long offset;
    long elements;
    long element_size;
    void* dtor;
} ex_destroymemberarray;

typedef struct ex_deletepointer {
    exaction_type action;
    unsigned char action_param;
    short objectptr;
    void* deletefunc;
} ex_deletepointer;

typedef struct ex_deletepointercond {
    exaction_type action;
    unsigned char action_param;
    short cond;
    short objectptr;
    void* deletefunc;
} ex_deletepointercond;

typedef struct ex_catchblock {
    exaction_type action;
    unsigned char unused;
    char* catch_type;
    unsigned short catch_pcoffset;
    short cinfo_ref;
} ex_catchblock;

typedef struct ex_catchblock_32 {
    exaction_type action;
    unsigned char unused;
    char* catch_type;
    long catch_pcoffset;
    long cinfo_ref;
} ex_catchblock_32;

typedef struct ex_activecatchblock {
    exaction_type action;
    unsigned char unused;
    short cinfo_ref;
} ex_activecatchblock;

typedef struct ex_specification {
    exaction_type action;
    unsigned char unused;
    unsigned short nspecs;
    long pcoffset;
    long cinfo_ref;
    char* specs;
} ex_specification;

typedef struct MWExceptionInfo {
    ExceptionTableSmall* exception_record;
    char* current_function;
    char* action_pointer;
    char* code_section;
    char* data_section;
    char* TOC;
} MWExceptionInfo;

typedef struct ActionIterator {
    MWExceptionInfo info;
    char* current_SP;
    char* current_FP;
    long current_R31;
} ActionIterator;

typedef struct CatchInfo {
    void* location;
    void* typeinfo;
    void* dtor;
    void* sublocation;
    long pointercopy;
    void* stacktop;
} CatchInfo;

typedef struct ThrowContext {
    struct {
        double d;
        double v;
    } FPR[32];
    long GPR[32];
    long CR;
    char* SP;
    char* FP;
    char* throwSP;
    char* returnaddr;
    char* throwtype;
    void* location;
    void* dtor;
    CatchInfo* catchinfo;
} ThrowContext;

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef void (*DeleteFunc)(void*);
typedef void (*DtorFunc)(void*, short);

#define RETURN_ADDRESS 4

static ProcessInfo fragmentinfo[MAXFRAGMENTS];

extern "C" int __register_fragment(__eti_init_info* info, char* TOC) {
    ProcessInfo* f = fragmentinfo;
    int i;

    for (i = 0; i < MAXFRAGMENTS; i++, f++) {
        if (f->active == 0) {
            f->exception_info = info;
            f->TOC = TOC;
            f->active = 1;
            return i;
        }
    }
    return -1;
}

extern "C" void __unregister_fragment(int fragmentID) {
    ProcessInfo* f;
    if (fragmentID >= 0 && fragmentID < MAXFRAGMENTS) {
        f = &fragmentinfo[fragmentID];
        f->exception_info = 0;
        f->TOC = 0;
        f->active = 0;
    }
}

static int ExPPC_FindExceptionFragment(char* returnaddr, FragmentInfo* frag) {
    ProcessInfo* f;
    int i;
    __eti_init_info* eti_info;

    for (i = 0, f = fragmentinfo; i < MAXFRAGMENTS; ++i, ++f) {
        if (f->active) {
            eti_info = (__eti_init_info*)f->exception_info;
            while (1) {
                if (eti_info->code_size == 0) {
                    break;
                }
                if (returnaddr >= (char*)eti_info->code_start &&
                    returnaddr < (char*)eti_info->code_start + eti_info->code_size) {
                    frag->exception_start = eti_info->eti_start;
                    frag->exception_end = eti_info->eti_end;
                    frag->code_start = 0;
                    frag->code_end = 0;
                    frag->data_start = 0;
                    frag->data_end = 0;
                    frag->TOC = f->TOC;
                    frag->active = f->active;
                    return 1;
                }
                eti_info++;
            }
        }
    }
    return 0;
}

static void ExPPC_FindExceptionRecord(char* returnaddr, MWExceptionInfo* info) {
    FragmentInfo* fragment;
    FragmentInfo frag;
    ExceptionTableIndex *exceptionindex, *p;
    unsigned long returnoffset;
    long i, m, n;

    info->exception_record = 0;
    info->action_pointer = 0;

    if ((ExPPC_FindExceptionFragment(returnaddr, &frag)) == 0) {
        return;
    }
    fragment = &frag;

    info->code_section = fragment->code_start;
    info->data_section = fragment->data_start;
    info->TOC = fragment->TOC;

    returnoffset = returnaddr - fragment->code_start;
    exceptionindex = (ExceptionTableIndex*)fragment->exception_start;
    for (i = 0, n = ((ExceptionTableIndex*)fragment->exception_end - (ExceptionTableIndex*)fragment->exception_start);;) {
        if (i > n) {
            return;
        }
        p = &exceptionindex[m = (i + n) / 2];
        if (returnoffset < p->function_offset) {
            n = m - 1;
        } else if (returnoffset > p->function_offset + ETI_GetFunctionSize(p->eti_field)) {
            i = m + 1;
        } else {
            break;
        }
    }
    info->current_function = fragment->code_start + p->function_offset;
    info->exception_record = ETI_GetDirectStore(p->eti_field)
                                 ? (ExceptionTableSmall*)&p->exception_offset
                                 : (ExceptionTableSmall*)(fragment->data_start + p->exception_offset);

    returnoffset -= p->function_offset;

    if (ET_GetIsLargeTable(info->exception_record->et_field)) {
        typedef struct ExceptionRangeLarge {
            unsigned long start;
            unsigned short size;
            unsigned short action;
        } ExceptionRangeLarge;
        ExceptionTableLarge* etl = (ExceptionTableLarge*)info->exception_record;
        ExceptionRangeLarge* pcrange = (ExceptionRangeLarge*)(etl + 1);
        while (pcrange->start != 0) {
            unsigned long end = pcrange->start + (pcrange->size * 4);
            if (pcrange->start <= returnoffset && end >= returnoffset) {
                info->action_pointer = (char*)etl + pcrange->action;
                break;
            }
            pcrange++;
        }
    } else {
        typedef struct ExceptionRangeSmall {
            unsigned short start;
            unsigned short end;
            unsigned short action;
        } ExceptionRangeSmall;
        ExceptionTableSmall* ets = info->exception_record;
        ExceptionRangeSmall* pcrange = (ExceptionRangeSmall*)(ets + 1);
        while (pcrange->start != 0) {
            if (pcrange->start <= returnoffset && pcrange->end >= returnoffset) {
                info->action_pointer = (char*)ets + pcrange->action;
                break;
            }
            pcrange++;
        }
    }
}

static long ExPPC_PopR31(char* SP, MWExceptionInfo* info) {
    double* fpr;
    long* gpr;
    int saved_fprs;

    saved_fprs = ET_GetSavedFPRs(info->exception_record->et_field);
    fpr = (double*)(SP - saved_fprs * 8);
    gpr = (long*)fpr - 1;
    return *gpr;
}

static exaction_type ExPPC_CurrentAction(const ActionIterator* iter) {
    if (iter->info.action_pointer == 0) {
        return EXACTION_ENDOFLIST;
    }
    return *(exaction_type*)iter->info.action_pointer & EXACTION_MASK;
}

static exaction_type ExPPC_NextAction(ActionIterator* iter) {
    exaction_type action;

    for (;;) {
        if (iter->info.action_pointer == 0 ||
            (*(exaction_type*)iter->info.action_pointer & EXACTION_ENDBIT)) {
            char* return_addr;
            char* next_SP;

            next_SP = *(char**)iter->current_SP;
            if (ET_GetSavedGPRs(iter->info.exception_record->et_field)) {
                iter->current_R31 = ExPPC_PopR31(next_SP, &iter->info);
            }
            return_addr = *(char**)(next_SP + RETURN_ADDRESS);
            ExPPC_FindExceptionRecord(return_addr, &iter->info);
            if (iter->info.exception_record == 0) {
                terminate();
            }
            iter->current_SP = next_SP;
            iter->current_FP = ET_GetHasFramePtr(iter->info.exception_record->et_field)
                                   ? (char*)iter->current_R31
                                   : iter->current_SP;
            if (iter->info.action_pointer == 0) {
                continue;
            }
        } else {
            switch (*(exaction_type*)iter->info.action_pointer) {
            case EXACTION_DESTROYLOCAL:
                iter->info.action_pointer += sizeof(ex_destroylocal);
                break;
            case EXACTION_DESTROYLOCALCOND:
                iter->info.action_pointer += sizeof(ex_destroylocalcond);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                iter->info.action_pointer += sizeof(ex_destroylocalpointer);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                iter->info.action_pointer += sizeof(ex_destroylocalarray);
                break;
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
                iter->info.action_pointer += sizeof(ex_destroymember);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                iter->info.action_pointer += sizeof(ex_destroymembercond);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                iter->info.action_pointer += sizeof(ex_destroymemberarray);
                break;
            case EXACTION_DELETEPOINTER:
                iter->info.action_pointer += sizeof(ex_deletepointer);
                break;
            case EXACTION_DELETEPOINTERCOND:
                iter->info.action_pointer += sizeof(ex_deletepointercond);
                break;
            case EXACTION_CATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_catchblock);
                break;
            case EXACTION_CATCHBLOCK_32:
                iter->info.action_pointer += sizeof(ex_catchblock_32);
                break;
            case EXACTION_ACTIVECATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_activecatchblock);
                break;
            case EXACTION_SPECIFICATION:
                iter->info.action_pointer += sizeof(ex_specification) - sizeof(char*) +
                                             ((ex_specification*)iter->info.action_pointer)->nspecs * sizeof(char*);
                break;
            default:
                terminate();
            }
        }
        action = *(exaction_type*)iter->info.action_pointer & EXACTION_MASK;
        if (action == EXACTION_BRANCH) {
            iter->info.action_pointer = (char*)iter->info.exception_record +
                                        *(unsigned short*)(iter->info.action_pointer + 2);
            action = *(exaction_type*)iter->info.action_pointer & EXACTION_MASK;
        }
        return action;
    }
}

static char* ExPPC_PopStackFrame(ThrowContext* context, MWExceptionInfo* info) {
    char* SP;
    char* return_addr;
    double* fpr;
    long* gpr;
    int saved_fprs, saved_gprs;
    int i;

    SP = *(char**)context->SP;
    return_addr = *(char**)(SP + RETURN_ADDRESS);

    saved_fprs = ET_GetSavedFPRs(info->exception_record->et_field);
    fpr = (double*)(SP - saved_fprs * 8);
    if (ET_GetHasElfVector(info->exception_record->et_field)) {
        for (i = 32 - saved_fprs; i < 32; i++) {
            context->FPR[i].d = *fpr++;
        }
        fpr = (double*)((char*)SP - saved_fprs * 16);
        for (i = 32 - saved_fprs; i < 32; i++) {
            context->FPR[i].v = *fpr++;
        }
        fpr = (double*)((char*)SP - saved_fprs * 16);
    } else {
        for (i = 32 - saved_fprs; i < 32; i++) {
            context->FPR[i].d = *fpr++;
        }
        fpr = (double*)(SP - saved_fprs * 8);
    }

    saved_gprs = ET_GetSavedGPRs(info->exception_record->et_field);
    gpr = (long*)fpr - saved_gprs;
    for (i = 32 - saved_gprs; i < 32; i++) {
        context->GPR[i] = *gpr++;
    }

    context->SP = SP;
    context->FP = ET_GetHasFramePtr(info->exception_record->et_field) ? (char*)context->GPR[31] : SP;

    return return_addr;
}

extern "C" void __destroy_arr(void* block, DtorFunc dtor, size_t size, size_t n);

static void ExPPC_UnwindStack(ThrowContext* context, MWExceptionInfo* info, void* catcher) {
    exaction_type action;

#pragma exception_terminate

    for (;;) {
        if (info->action_pointer == 0) {
            char* return_addr;
            return_addr = ExPPC_PopStackFrame(context, info);
            ExPPC_FindExceptionRecord(return_addr, info);
            if (info->exception_record == 0) {
                terminate();
            }
            context->FP = ET_GetHasFramePtr(info->exception_record->et_field) ? (char*)context->GPR[31] : context->SP;
            continue;
        }

        action = *(exaction_type*)info->action_pointer;
        switch (action & EXACTION_MASK) {
        case EXACTION_BRANCH:
            info->action_pointer = (char*)info->exception_record + *(unsigned short*)(info->action_pointer + 2);
            break;
        case EXACTION_DESTROYLOCAL: {
            ex_destroylocal* p = (ex_destroylocal*)info->action_pointer;
            ((DtorFunc)p->dtor)(context->FP + p->local, -1);
            info->action_pointer += sizeof(ex_destroylocal);
            break;
        }
        case EXACTION_DESTROYLOCALCOND: {
            ex_destroylocalcond* p = (ex_destroylocalcond*)info->action_pointer;
            char cond = ex_destroylocalcond_GetRegCond(p->action_param) ? (char)context->GPR[p->cond] : *(char*)(context->FP + p->cond);
            if (cond) {
                ((DtorFunc)p->dtor)(context->FP + p->local, -1);
            }
            info->action_pointer += sizeof(ex_destroylocalcond);
            break;
        }
        case EXACTION_DESTROYLOCALPOINTER: {
            ex_destroylocalpointer* p = (ex_destroylocalpointer*)info->action_pointer;
            void* ptr = ex_destroylocalpointer_GetRegPointer(p->action_param) ? (void*)context->GPR[p->pointer] : *(void**)(context->FP + p->pointer);
            ((DtorFunc)p->dtor)(ptr, -1);
            info->action_pointer += sizeof(ex_destroylocalpointer);
            break;
        }
        case EXACTION_DESTROYLOCALARRAY: {
            ex_destroylocalarray* p = (ex_destroylocalarray*)info->action_pointer;
            long n = p->elements;
            long size = p->element_size;
            char* ptr = context->FP + p->localarray;
            for (ptr += n * size; n > 0; n--) {
                ptr -= size;
                ((DtorFunc)p->dtor)(ptr, -1);
            }
            info->action_pointer += sizeof(ex_destroylocalarray);
            break;
        }
        case EXACTION_DESTROYBASE: {
            ex_destroymember* p = (ex_destroymember*)info->action_pointer;
            char* ptr = ex_destroymember_GetRegPointer(p->action_param) ? (char*)context->GPR[p->objectptr] : *(char**)(context->FP + p->objectptr);
            ((DtorFunc)p->dtor)(ptr + p->offset, 0);
            info->action_pointer += sizeof(ex_destroymember);
            break;
        }
        case EXACTION_DESTROYMEMBER: {
            ex_destroymember* p = (ex_destroymember*)info->action_pointer;
            char* ptr = ex_destroymember_GetRegPointer(p->action_param) ? (char*)context->GPR[p->objectptr] : *(char**)(context->FP + p->objectptr);
            ((DtorFunc)p->dtor)(ptr + p->offset, -1);
            info->action_pointer += sizeof(ex_destroymember);
            break;
        }
        case EXACTION_DESTROYMEMBERCOND: {
            ex_destroymembercond* p = (ex_destroymembercond*)info->action_pointer;
            unsigned char ap = p->action_param;
            char* ptr = ex_destroymembercond_GetRegPointer(ap) ? (char*)context->GPR[p->objectptr] : *(char**)(context->FP + p->objectptr);
            short cond = ex_destroymembercond_GetRegCond(ap) ? (short)context->GPR[p->cond] : *(short*)(context->FP + p->cond);
            if (cond) {
                ((DtorFunc)p->dtor)(ptr + p->offset, 0);
            }
            info->action_pointer += sizeof(ex_destroymembercond);
            break;
        }
        case EXACTION_DESTROYMEMBERARRAY: {
            ex_destroymemberarray* p = (ex_destroymemberarray*)info->action_pointer;
            char* ptr = ex_destroymemberarray_GetRegPointer(p->action_param) ? (char*)context->GPR[p->objectptr] : *(char**)(context->FP + p->objectptr);
            long n = p->elements;
            long size = p->element_size;
            ptr = ptr + p->offset;
            for (ptr += n * size; n > 0; n--) {
                ptr -= size;
                ((DtorFunc)p->dtor)(ptr, -1);
            }
            info->action_pointer += sizeof(ex_destroymemberarray);
            break;
        }
        case EXACTION_DELETEPOINTER: {
            ex_deletepointer* p = (ex_deletepointer*)info->action_pointer;
            void* ptr = ex_deletepointer_GetRegPointer(p->action_param) ? (void*)context->GPR[p->objectptr] : *(void**)(context->FP + p->objectptr);
            ((DeleteFunc)p->deletefunc)(ptr);
            info->action_pointer += sizeof(ex_deletepointer);
            break;
        }
        case EXACTION_DELETEPOINTERCOND: {
            ex_deletepointercond* p = (ex_deletepointercond*)info->action_pointer;
            unsigned char ap = p->action_param;
            void* ptr = ex_deletepointercond_GetRegPointer(ap) ? (void*)context->GPR[p->objectptr] : *(void**)(context->FP + p->objectptr);
            char cond = ex_deletepointercond_GetRegCond(ap) ? (char)context->GPR[p->cond] : *(char*)(context->FP + p->cond);
            if (cond) {
                ((DeleteFunc)p->deletefunc)(ptr);
            }
            info->action_pointer += sizeof(ex_deletepointercond);
            break;
        }
        case EXACTION_CATCHBLOCK:
            if (catcher == (void*)info->action_pointer) {
                return;
            }
            info->action_pointer += sizeof(ex_catchblock);
            break;
        case EXACTION_CATCHBLOCK_32:
            if (catcher == (void*)info->action_pointer) {
                return;
            }
            info->action_pointer += sizeof(ex_catchblock_32);
            break;
        case EXACTION_ACTIVECATCHBLOCK: {
            ex_activecatchblock* p = (ex_activecatchblock*)info->action_pointer;
            CatchInfo* catchinfo = (CatchInfo*)(context->FP + p->cinfo_ref);
            if (catchinfo->dtor) {
                if (context->location == catchinfo->location) {
                    context->dtor = catchinfo->dtor;
                } else {
                    ((DtorFunc)catchinfo->dtor)(catchinfo->location, -1);
                }
            }
            info->action_pointer += sizeof(ex_activecatchblock);
            break;
        }
        case EXACTION_SPECIFICATION:
            if (catcher == (void*)info->action_pointer) {
                return;
            }
            info->action_pointer += sizeof(ex_specification) - sizeof(char*) +
                                    ((ex_specification*)info->action_pointer)->nspecs * sizeof(char*);
            break;
        default:
            terminate();
        }

        if (action & EXACTION_ENDBIT) {
            info->action_pointer = 0;
        }
    }
}

static int ExPPC_IsInSpecification(char* extype, ex_specification* spec) {
    long i, offset;
    for (i = 0; i < spec->nspecs; i++) {
        if (__throw_catch_compare(extype, (&spec->specs)[i], &offset)) {
            return 1;
        }
    }
    return 0;
}

namespace std {
class exception {
public:
    exception() {}
    exception(const exception&) {}
    exception& operator=(const exception&) { return *this; }
    virtual ~exception() {}
    virtual const char* what() const { return "exception"; }
};

class bad_exception : public exception {
public:
    bad_exception() {}
    bad_exception(const bad_exception&) {}
    bad_exception& operator=(const bad_exception&) { return *this; }
    virtual ~bad_exception() {}
    virtual const char* what() const { return "bad_exception"; }
};
}

extern "C" void __unexpected(CatchInfo* catchinfo) {
    ex_specification* unexp = (ex_specification*)catchinfo->stacktop;

#pragma exception_magic
    try {
        unexpected();
    } catch (...) {
        if (ExPPC_IsInSpecification((char*)((ThrowContext*)&__exception_magic)->throwtype, unexp)) {
            throw;
        }
        if (ExPPC_IsInSpecification("!bad_exception!!", unexp)) {
            throw std::bad_exception();
        }
        terminate();
    }
}

static asm void ExPPC_LongJump(register ThrowContext* context, register void* newRTOC, register void* newPC) {
    nofralloc
    mr r8, newPC
    mr r2, newRTOC
    lwz r0, context->CR
    mtcrf 255, r0
    lmw r13, context->GPR[13]
    addi r7, context, 232
    psq_lx f14, 0, r7, 0, 0
    lfd f14, context->FPR[14].d
    addi r7, context, 248
    psq_lx f15, 0, r7, 0, 0
    lfd f15, context->FPR[15].d
    addi r7, context, 264
    psq_lx f16, 0, r7, 0, 0
    lfd f16, context->FPR[16].d
    addi r7, context, 280
    psq_lx f17, 0, r7, 0, 0
    lfd f17, context->FPR[17].d
    addi r7, context, 296
    psq_lx f18, 0, r7, 0, 0
    lfd f18, context->FPR[18].d
    addi r7, context, 312
    psq_lx f19, 0, r7, 0, 0
    lfd f19, context->FPR[19].d
    addi r7, context, 328
    psq_lx f20, 0, r7, 0, 0
    lfd f20, context->FPR[20].d
    addi r7, context, 344
    psq_lx f21, 0, r7, 0, 0
    lfd f21, context->FPR[21].d
    addi r7, context, 360
    psq_lx f22, 0, r7, 0, 0
    lfd f22, context->FPR[22].d
    addi r7, context, 376
    psq_lx f23, 0, r7, 0, 0
    lfd f23, context->FPR[23].d
    addi r7, context, 392
    psq_lx f24, 0, r7, 0, 0
    lfd f24, context->FPR[24].d
    addi r7, context, 408
    psq_lx f25, 0, r7, 0, 0
    lfd f25, context->FPR[25].d
    addi r7, context, 424
    psq_lx f26, 0, r7, 0, 0
    lfd f26, context->FPR[26].d
    addi r7, context, 440
    psq_lx f27, 0, r7, 0, 0
    lfd f27, context->FPR[27].d
    addi r7, context, 456
    psq_lx f28, 0, r7, 0, 0
    lfd f28, context->FPR[28].d
    addi r7, context, 472
    psq_lx f29, 0, r7, 0, 0
    lfd f29, context->FPR[29].d
    addi r7, context, 488
    psq_lx f30, 0, r7, 0, 0
    lfd f30, context->FPR[30].d
    addi r7, context, 504
    psq_lx f31, 0, r7, 0, 0
    lfd f31, context->FPR[31].d
    mtlr r8
    lwz r1, context->throwSP
    lwz r3, context->SP
    lwz r3, 0(r3)
    stw r3, 0(r1)
    blr
}

static void ExPPC_HandleUnexpected(ThrowContext* context, MWExceptionInfo* info, ex_specification* unexp) {
    CatchInfo* catchinfo;

#pragma exception_terminate

    ExPPC_UnwindStack(context, info, unexp);

    catchinfo = (CatchInfo*)(context->FP + unexp->cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    catchinfo->stacktop = unexp;

    ExPPC_LongJump(context, info->TOC, info->current_function + unexp->pcoffset);
}

static void ExPPC_ThrowHandler(ThrowContext* context) {
    ActionIterator iter;
    MWExceptionInfo info;
    exaction_type action;
    CatchInfo* catchinfo;
    long offset;

    ExPPC_FindExceptionRecord(context->returnaddr, &info);
    if (info.exception_record == 0) {
        terminate();
    }
    context->FP = ET_GetHasFramePtr(info.exception_record->et_field) ? (char*)context->GPR[31] : context->SP;

    if (context->throwtype == 0) {
        iter.info = info;
        iter.current_SP = context->SP;
        iter.current_FP = context->FP;
        iter.current_R31 = context->GPR[31];
        for (action = ExPPC_CurrentAction(&iter);; action = ExPPC_NextAction(&iter)) {
            switch (action) {
            case EXACTION_ACTIVECATCHBLOCK:
                break;
            case EXACTION_ENDOFLIST:
            case EXACTION_DESTROYLOCAL:
            case EXACTION_DESTROYLOCALCOND:
            case EXACTION_DESTROYLOCALPOINTER:
            case EXACTION_DESTROYLOCALARRAY:
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
            case EXACTION_DESTROYMEMBERCOND:
            case EXACTION_DESTROYMEMBERARRAY:
            case EXACTION_DELETEPOINTER:
            case EXACTION_DELETEPOINTERCOND:
            case EXACTION_CATCHBLOCK:
            case EXACTION_CATCHBLOCK_32:
            case EXACTION_SPECIFICATION:
                continue;
            case EXACTION_TERMINATE:
            default:
                terminate();
            }
            break;
        }
        catchinfo = (CatchInfo*)(iter.current_FP + ((ex_activecatchblock*)iter.info.action_pointer)->cinfo_ref);
        context->throwtype = (char*)catchinfo->typeinfo;
        context->location = catchinfo->location;
        context->dtor = 0;
        context->catchinfo = catchinfo;
    } else {
        context->catchinfo = 0;
    }

    iter.info = info;
    iter.current_SP = context->SP;
    iter.current_FP = context->FP;
    iter.current_R31 = context->GPR[31];
    for (action = ExPPC_CurrentAction(&iter);; action = ExPPC_NextAction(&iter)) {
        switch (action) {
        case EXACTION_CATCHBLOCK_32:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock_32*)iter.info.action_pointer)->catch_type, &offset)) {
                goto found_catch;
            }
            break;
        case EXACTION_CATCHBLOCK:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock*)iter.info.action_pointer)->catch_type, &offset)) {
                goto found_catch;
            }
            break;
        case EXACTION_SPECIFICATION:
            if (!ExPPC_IsInSpecification(context->throwtype, (ex_specification*)iter.info.action_pointer)) {
                ExPPC_HandleUnexpected(context, &info, (ex_specification*)iter.info.action_pointer);
            }
            break;
        case EXACTION_ENDOFLIST:
        case EXACTION_TERMINATE:
        default:
            terminate();
            goto found_catch;
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
            break;
        }
    }
found_catch:

    if (action == EXACTION_CATCHBLOCK_32) {
        ex_catchblock_32* catchblock = (ex_catchblock_32*)iter.info.action_pointer;
        ExPPC_UnwindStack(context, &info, catchblock);
        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }
        ExPPC_LongJump(context, info.TOC, info.current_function + catchblock->catch_pcoffset);
    } else {
        ex_catchblock* catchblock = (ex_catchblock*)iter.info.action_pointer;
        ExPPC_UnwindStack(context, &info, catchblock);
        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }
        ExPPC_LongJump(context, info.TOC, info.current_function + catchblock->catch_pcoffset);
    }
}

extern "C" asm void __throw(char* throwtype, void* location, void* dtor) {
    ThrowContext throwcontext;
    fralloc
    stmw r13, throwcontext.GPR[13]
    stfd f14, throwcontext.FPR[14].d
    addi r3, r1, 256
    psq_stx f14, 0, r3, 0, 0
    stfd f15, throwcontext.FPR[15].d
    addi r3, r1, 272
    psq_stx f15, 0, r3, 0, 0
    stfd f16, throwcontext.FPR[16].d
    addi r3, r1, 288
    psq_stx f16, 0, r3, 0, 0
    stfd f17, throwcontext.FPR[17].d
    addi r3, r1, 304
    psq_stx f17, 0, r3, 0, 0
    stfd f18, throwcontext.FPR[18].d
    addi r3, r1, 320
    psq_stx f18, 0, r3, 0, 0
    stfd f19, throwcontext.FPR[19].d
    addi r3, r1, 336
    psq_stx f19, 0, r3, 0, 0
    stfd f20, throwcontext.FPR[20].d
    addi r3, r1, 352
    psq_stx f20, 0, r3, 0, 0
    stfd f21, throwcontext.FPR[21].d
    addi r3, r1, 368
    psq_stx f21, 0, r3, 0, 0
    stfd f22, throwcontext.FPR[22].d
    addi r3, r1, 384
    psq_stx f22, 0, r3, 0, 0
    stfd f23, throwcontext.FPR[23].d
    addi r3, r1, 400
    psq_stx f23, 0, r3, 0, 0
    stfd f24, throwcontext.FPR[24].d
    addi r3, r1, 416
    psq_stx f24, 0, r3, 0, 0
    stfd f25, throwcontext.FPR[25].d
    addi r3, r1, 432
    psq_stx f25, 0, r3, 0, 0
    stfd f26, throwcontext.FPR[26].d
    addi r3, r1, 448
    psq_stx f26, 0, r3, 0, 0
    stfd f27, throwcontext.FPR[27].d
    addi r3, r1, 464
    psq_stx f27, 0, r3, 0, 0
    stfd f28, throwcontext.FPR[28].d
    addi r3, r1, 480
    psq_stx f28, 0, r3, 0, 0
    stfd f29, throwcontext.FPR[29].d
    addi r3, r1, 496
    psq_stx f29, 0, r3, 0, 0
    stfd f30, throwcontext.FPR[30].d
    addi r3, r1, 512
    psq_stx f30, 0, r3, 0, 0
    stfd f31, throwcontext.FPR[31].d
    addi r3, r1, 528
    psq_stx f31, 0, r3, 0, 0
    mfcr r3
    stw r3, throwcontext.CR
    lwz r3, 0(r1)
    lwz r4, RETURN_ADDRESS(r3)
    stw r3, throwcontext.SP
    stw r3, throwcontext.throwSP
    stw r4, throwcontext.returnaddr
    lwz r3, throwtype
    stw r3, throwcontext.throwtype
    lwz r3, location
    stw r3, throwcontext.location
    lwz r3, dtor
    stw r3, throwcontext.dtor
    addi r3, r1, 0x18
    bl ExPPC_ThrowHandler
    nop
    frfree
    blr
}

extern "C" void __end__catch(CatchInfo* catchinfo) {
    if (catchinfo->location && catchinfo->dtor) {
        ((DtorFunc)catchinfo->dtor)(catchinfo->location, -1);
    }
}

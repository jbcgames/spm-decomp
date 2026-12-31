#include "msl_internal.h"

extern void __sys_free(void* ptr);

typedef unsigned long tag_word;

typedef struct Block {
    struct Block* prev_;
    struct Block* next_;
    unsigned long max_size_;
    unsigned long size_;
} Block;

typedef struct SubBlock {
    unsigned long size_;
    Block* bp_;
    struct SubBlock* prev_;
    struct SubBlock* next_;
} SubBlock;

typedef struct FixSubBlock {
    struct FixBlock* block_;
    struct FixSubBlock* next_;
} FixSubBlock;

typedef struct FixBlock {
    struct FixBlock* prev_;
    struct FixBlock* next_;
    unsigned long client_size_;
    FixSubBlock* start_;
    unsigned long n_allocated_;
} FixBlock;

typedef struct FixStart {
    FixBlock* tail_;
    FixBlock* head_;
} FixStart;

typedef struct __mem_pool_obj {
    Block* start_;
    FixStart fix_start[6];
} __mem_pool_obj;

static const size_t fix_pool_sizes[6] = {4, 12, 20, 36, 52, 68};

#define this_size_mask (~7UL)
#define this_alloc_flag 2UL
#define prev_alloc_flag 4UL

static inline size_t SubBlock_size(const SubBlock* ths) {
    return ths->size_ & this_size_mask;
}

static inline int SubBlock_is_free(const SubBlock* ths) {
    return !(ths->size_ & this_alloc_flag);
}

static inline void SubBlock_set_free(SubBlock* ths) {
    size_t sz = SubBlock_size(ths);
    ths->size_ &= ~this_alloc_flag;
    *(size_t*)((char*)ths + sz) &= ~prev_alloc_flag;
    *(size_t*)((char*)ths + sz - sizeof(size_t)) = sz;
}

static inline void SubBlock_set_size(SubBlock* ths, size_t sz) {
    ths->size_ = (ths->size_ & ~this_size_mask) | (sz & this_size_mask);
    if (SubBlock_is_free(ths)) {
        *(size_t*)((char*)ths + sz - sizeof(size_t)) = sz;
    }
}

static inline Block* SubBlock_block(SubBlock* ths) {
    return (Block*)((unsigned long)ths->bp_ & ~1UL);
}

static inline SubBlock** Block_start(Block* ths) {
    return (SubBlock**)((char*)ths + (ths->size_ & this_size_mask) - sizeof(SubBlock*));
}

static inline size_t Block_size(const Block* ths) {
    return ths->size_ & this_size_mask;
}

static inline int Block_empty(const Block* ths) {
    SubBlock* sb = (SubBlock*)((char*)ths + sizeof(Block));
    return SubBlock_is_free(sb) && SubBlock_size(sb) == Block_size(ths) - sizeof(Block) - 2 * sizeof(size_t);
}

static inline void Block_unlink(Block* bp, Block** start) {
    Block* next = bp->next_;
    if (next == bp) {
        next = 0;
    }
    if (*start == bp) {
        *start = next;
    }
    if (next != 0) {
        Block* prev = bp->prev_;
        next->prev_ = prev;
        prev->next_ = next;
    }
    bp->next_ = 0;
    bp->prev_ = 0;
}

static inline SubBlock* SubBlock_merge_prev(SubBlock* ths, SubBlock** start) {
    if (!(ths->size_ & prev_alloc_flag)) {
        size_t prevsz = *(size_t*)((char*)ths - sizeof(size_t));
        if (!(prevsz & this_alloc_flag)) {
            SubBlock* p = (SubBlock*)((char*)ths - prevsz);
            SubBlock_set_size(p, prevsz + SubBlock_size(ths));
            if (*start == ths) {
                *start = (*start)->next_;
            }
            ths->next_->prev_ = ths->prev_;
            ths->next_->prev_->next_ = ths->next_;
            return p;
        }
    }
    return ths;
}

void SubBlock_merge_next(SubBlock* ths, SubBlock** start);

void Block_subBlock(Block* ths, SubBlock* sb) {
    SubBlock** st;
    SubBlock_set_free(sb);
    st = Block_start(ths);
    if (*st != 0) {
        sb->prev_ = (*st)->prev_;
        sb->prev_->next_ = sb;
        sb->next_ = *st;
        (*st)->prev_ = sb;
        *st = sb;
        sb = SubBlock_merge_prev(sb, st);
        *st = sb;
        SubBlock_merge_next(sb, st);
    } else {
        *st = sb;
        sb->prev_ = sb;
        sb->next_ = sb;
    }
    if (ths->max_size_ < SubBlock_size(*st)) {
        ths->max_size_ = SubBlock_size(*st);
    }
}

void SubBlock_merge_next(SubBlock* ths, SubBlock** start) {
    size_t sz = SubBlock_size(ths);
    SubBlock* next_sub = (SubBlock*)((char*)ths + sz);
    if (SubBlock_is_free(next_sub)) {
        sz += SubBlock_size(next_sub);
        SubBlock_set_size(ths, sz);
        if (SubBlock_is_free(ths)) {
            *(size_t*)((char*)ths + sz) &= ~prev_alloc_flag;
        } else {
            *(size_t*)((char*)ths + sz) |= prev_alloc_flag;
        }
        if (*start == next_sub) {
            *start = (*start)->next_;
        }
        if (*start == next_sub) {
            *start = 0;
        }
        next_sub->next_->prev_ = next_sub->prev_;
        next_sub->prev_->next_ = next_sub->next_;
    }
}

void deallocate_from_fixed_pools(__mem_pool_obj* pool_obj, void* ptr, size_t size) {
    size_t i = 0;
    FixSubBlock* p;
    FixBlock* b;
    FixStart* fs;

    while (size > fix_pool_sizes[i]) {
        ++i;
    }
    fs = &pool_obj->fix_start[i];
    p = (FixSubBlock*)((char*)ptr - sizeof(FixBlock*));
    b = p->block_;
    if (b->start_ == 0 && fs->head_ != b) {
        if (fs->tail_ == b) {
            fs->head_ = fs->head_->prev_;
            fs->tail_ = fs->tail_->prev_;
        } else {
            b->prev_->next_ = b->next_;
            b->next_->prev_ = b->prev_;
            {
                FixBlock* head = fs->head_;
                b->next_ = head;
                b->prev_ = head->prev_;
                b->prev_->next_ = b;
                b->next_->prev_ = b;
                fs->head_ = b;
            }
        }
    }
    p->next_ = b->start_;
    b->start_ = p;
    if (--b->n_allocated_ == 0) {
        if (fs->head_ == b) {
            fs->head_ = b->next_;
        }
        if (fs->tail_ == b) {
            fs->tail_ = b->prev_;
        }
        b->prev_->next_ = b->next_;
        b->next_->prev_ = b->prev_;
        if (fs->head_ == b) {
            fs->head_ = 0;
        }
        if (fs->tail_ == b) {
            fs->tail_ = 0;
        }
        {
            SubBlock* sb = (SubBlock*)((char*)b - 2 * sizeof(size_t));
            Block* bp = SubBlock_block(sb);
            Block_subBlock(bp, sb);
            if (Block_empty(bp)) {
                Block_unlink(bp, &pool_obj->start_);
                __sys_free(bp);
            }
        }
    }
}

static __mem_pool_obj* get_malloc_pool(void) {
    static __mem_pool_obj protopool;
    static unsigned char init = 0;
    if (!init) {
        memset(&protopool, 0, sizeof(__mem_pool_obj));
        init = 1;
    }
    return &protopool;
}

static inline void __pool_free(__mem_pool_obj* pool_obj, void* ptr) {
    if (ptr == 0) {
        return;
    }
    {
        size_t size;
        unsigned long tag = *((unsigned long*)ptr - 1);
        if ((tag & 1) == 0) {
            size = ((FixBlock*)tag)->client_size_;
        } else {
            size = (*((unsigned long*)ptr - 2) & this_size_mask) - 2 * sizeof(size_t);
        }
        if (size <= 68) {
            deallocate_from_fixed_pools(pool_obj, ptr, size);
        } else {
            SubBlock* sb = (SubBlock*)((char*)ptr - 2 * sizeof(size_t));
            Block* bp = SubBlock_block(sb);
            Block_subBlock(bp, sb);
            if (Block_empty(bp)) {
                Block_unlink(bp, &pool_obj->start_);
                __sys_free(bp);
            }
        }
    }
}

void free(void* ptr) {
    __mem_pool_obj* pool_obj = get_malloc_pool();
    __pool_free(pool_obj, ptr);
}

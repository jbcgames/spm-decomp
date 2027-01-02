#include <common.h>

extern "C" {

extern void *lbl_805ae8b0;
extern void effSoftDelete(void *p);

void func_800b6948(void);

void func_800b6948(void)
{
    if (lbl_805ae8b0 != NULL) {
        effSoftDelete(lbl_805ae8b0);
        lbl_805ae8b0 = NULL;
    }
}

} // extern "C"

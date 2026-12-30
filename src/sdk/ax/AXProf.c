#include <common.h>

typedef struct AXPROFILE {
    u64 axFrameStart;
    u64 auxProcessingStart;
    u64 auxProcessingEnd;
    u64 userCallbackStart;
    u64 userCallbackEnd;
    u64 axFrameEnd;
    u32 axNumVoices;
    u32 pad;
} AXPROFILE;

static AXPROFILE *__AXProfile;
static u32 __AXMaxProfiles;
static u32 __AXCurrentProfile;
static s32 __AXProfileInitialized;

AXPROFILE *__AXGetCurrentProfile(void);

AXPROFILE *__AXGetCurrentProfile(void) {
    if (__AXProfileInitialized) {
        AXPROFILE *profile = &__AXProfile[__AXCurrentProfile];
        __AXCurrentProfile++;
        __AXCurrentProfile %= __AXMaxProfiles;
        return profile;
    }
    return NULL;
}

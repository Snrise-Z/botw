#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"
#include "xlink2/xlink2UserInstanceSLink.h"

namespace ksys::snd {

class ResourceList;

/// An XLink user instance used for sound, together with the resource list it was loaded from.
class SoundXLinkUserEntry {
public:
    virtual ~SoundXLinkUserEntry();

private:
    xlink2::UserInstanceSLink* mUserInstance = nullptr;  // 0x08
    ResourceList* mResourceList = nullptr;               // 0x10
    s32 mState = 0;                                      // 0x18
    sead::CriticalSection mCriticalSection;              // 0x20
};
KSYS_CHECK_SIZE_NX150(SoundXLinkUserEntry, 0x60);

}  // namespace ksys::snd

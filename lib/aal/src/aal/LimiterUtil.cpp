#include "aal/LimiterUtil.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

#include "aal/ActiveSoundLimiterEarlier.h"
#include "aal/ActiveSoundLimiterLater.h"
#include "aal/ActiveSoundLimiterPriorityEarlier.h"
#include "aal/ActiveSoundLimiterPriorityLater.h"

namespace aal {

ActiveSoundLimiter* LimiterUtil::createActiveSoundLimiter(ActiveSoundLimiterType type,
                                                          sead::Heap* heap) {
    switch (type) {
    case ActiveSoundLimiterType::PriorityEarlier:
        return new (heap) ActiveSoundLimiterPriorityEarlier;
    case ActiveSoundLimiterType::PriorityLater:
        return new (heap) ActiveSoundLimiterPriorityLater;
    case ActiveSoundLimiterType::Earlier:
        return new (heap) ActiveSoundLimiterEarlier;
    case ActiveSoundLimiterType::Later:
        return new (heap) ActiveSoundLimiterLater;
    default:
        return nullptr;
    }
}

s32 LimiterUtil::getMaxActiveSoundLimiterSize() {
    return sizeof(ActiveSoundLimiter);
}

}  // namespace aal

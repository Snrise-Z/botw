#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class Metadata;

/// Arguments used to set up an event's BaseProcLinkForEvent.
struct CallArg {
    sead::Matrix34f mTransform;         // 0x00
    bool mIsForceStart = false;         // 0x30
    bool mIsAsync = false;              // 0x31
    bool mIsSkipStartInterval = false;  // 0x32
    bool mIsDemoEvent = false;          // 0x33
    const Metadata* mMetadata;          // 0x38
    /// Caller-provided context pointer that is carried along with the event link.
    void* mUserData;     // 0x40
    act::Actor* mActor;  // 0x48
};

}  // namespace ksys::evt

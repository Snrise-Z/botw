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
    sead::Matrix34f mTransform;  // 0x00
    u8 _30 = 0;                  // 0x30
    u8 _31 = 0;                  // 0x31
    u8 _32 = 0;                  // 0x32
    u8 _33 = 0;                  // 0x33
    const Metadata* mMetadata;   // 0x38
    void* _40;                   // 0x40
    act::Actor* mActor;          // 0x48
};

}  // namespace ksys::evt

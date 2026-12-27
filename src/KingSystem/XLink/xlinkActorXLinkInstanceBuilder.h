#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}
namespace ksys::act {
class Actor;
}
namespace gsys {
class Model;
}

namespace ksys::xlink {
class ActorEffects;

class ActorXLinkInstanceBuilder {
public:
    ActorXLinkInstanceBuilder();

    /// Returns null when both resolved user names are "Dummy".
    ActorEffects* build(sead::Heap* heap) const;

    // Public so that ActorEffects can read the data it needs to build its user instances.
    /* 0x00 */ act::Actor* mActor;
    /* 0x08 */ sead::SafeString mActorName;
    /* 0x18 */ sead::SafeString mXLinkSettingName;
    /* 0x28 */ sead::Matrix34f* mMtx;
    /* 0x30 */ sead::Vector3f* mRootPos;
    /* 0x38 */ sead::Vector3f* mScale;
    /* 0x40 */ gsys::Model* mModel;
    /* 0x48 */ s32 mType;
};
}  // namespace ksys::xlink

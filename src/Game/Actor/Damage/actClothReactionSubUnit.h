#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A cloth collidable driven by one of the owner's bones.
class ClothReactionSubUnit {
public:
    virtual void activate();
    virtual void deactivate();
    virtual ~ClothReactionSubUnit();
    virtual void resetBone();
    virtual void calc();
    virtual bool shouldSkipCalc();

    void unbindBoneHandle();

protected:
    void disableCollidable();

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ sead::SafeString mCollidableName;
    /* 0x20 */ sead::SafeString mBoneName;

public:
    /// A reaction can stay active while its collidable is temporarily disabled.
    /* 0x30 */ bool mIsActive = true;

protected:
    /* 0x38 */ ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(ClothReactionSubUnit, 0xe0);

}  // namespace uking::act

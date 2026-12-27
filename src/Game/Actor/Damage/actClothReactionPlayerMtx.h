#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actBoneHandleWithAccessKey.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Drives the collidable from the player's transform rather than an owner-local bone matrix.
class ClothReactionPlayerMtx {
public:
    virtual void activate();
    virtual void deactivate();
    virtual ~ClothReactionPlayerMtx();
    virtual void resetBone();
    virtual void calc();
    virtual bool shouldSkipCalc();

private:
    friend class ClothReactionUnit;
    void unbindBoneHandle();

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ sead::SafeString mCollidableName;
    /* 0x20 */ sead::SafeString mBoneName;

public:
    /* 0x30 */ bool mIsActive = true;

private:
    /* 0x38 */ BoneHandleWithAccessKey mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(ClothReactionPlayerMtx, 0xd8);

}  // namespace uking::act

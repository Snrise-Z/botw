#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Turns an animal around a point captured from the animation's supporting leg.
class AnimalLegTurn {
public:
    explicit AnimalLegTurn(ksys::act::Actor* actor) : mActor(actor) {}

private:
    /* 0x00 */ ksys::act::Actor* mActor;
    /* 0x08 */ f32 mTurnSpeed{};
    /* 0x0c */ bool mBoneBound{};
    /* 0x10 */ sead::Vector3f mPivotPos;
    /* 0x1c */ sead::Matrix33f mBoneRotation;
    /* 0x40 */ sead::Vector3f mLocalPivot;
    /* 0x4c */ sead::Matrix33f mActorRotation;
    /* 0x70 */ ksys::act::BoneHandle mBone;
};
KSYS_CHECK_SIZE_NX150(AnimalLegTurn, 0x118);

}  // namespace uking::act

#include "Game/Actor/Action/actionNearHomePosTeleport.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::action {

NearHomePosTeleport::NearHomePosTeleport(const InitArg& arg) : LandTeleport(arg) {}

NearHomePosTeleport::~NearHomePosTeleport() = default;

bool NearHomePosTeleport::init_(sead::Heap* heap) {
    return LandTeleport::init_(heap);
}

void NearHomePosTeleport::enter_(ksys::act::ai::InlineParamPack* params) {
    LandTeleport::enter_(params);
}

void NearHomePosTeleport::leave_() {
    LandTeleport::leave_();
}

void NearHomePosTeleport::loadParams_() {
    LandTeleport::loadParams_();
}

void NearHomePosTeleport::calc_() {
    LandTeleport::calc_();
}

// NON_MATCHING: pure codegen; the constant Y component of mTeleportOffset is stored at a
// different point in the sequence and the scaled X component is kept in a different temporary.
// Every value, call and branch is identical.
void NearHomePosTeleport::calcTeleportOffset() {
    sead::Vector3f offset;
    mActor->getHomePos(&offset);
    offset -= mActor->getMtx().getTranslation();
    offset.normalize();

    const s32 angle_deg = static_cast<s32>(sead::GlobalRandom::instance()->getU32(90)) - 45;
    const f32 angle = angle_deg / 360.0f * (2.0f * sead::Mathf::pi());
    sead::rotateY(&offset, angle);

    mTeleportOffset.x = *mDistXZ_s * offset.x;
    mTeleportOffset.y = 1.0f;
    mTeleportOffset.z = *mDistXZ_s * offset.z;
}

bool NearHomePosTeleport::canTeleportToPos() {
    return isNonAutoPlacementPos(this, getTeleportPos());
}

}  // namespace uking::action

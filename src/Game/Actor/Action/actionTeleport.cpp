#include "Game/Actor/Action/actionTeleport.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

namespace uking::action {

Teleport::Teleport(const InitArg& arg) : TeleportBase(arg) {}

Teleport::~Teleport() = default;

bool Teleport::init_(sead::Heap* heap) {
    return TeleportBase::init_(heap);
}

void Teleport::enter_(ksys::act::ai::InlineParamPack* params) {
    TeleportBase::enter_(params);

    mOffset = sead::Vector3f::zero;

    const s32 angle_deg = sead::GlobalRandom::instance()->getU32(360);
    const f32 angle = angle_deg / 360.0f * sead::Mathf::pi2();
    mOffset.x = sead::Mathf::sin(angle) * *mDistXZ_s;
    mOffset.z = sead::Mathf::cos(angle) * *mDistXZ_s;
    mOffset.y = *mDistY_s;
}

void Teleport::leave_() {
    TeleportBase::leave_();
}

void Teleport::loadParams_() {
    TeleportBase::loadParams_();
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
}

void Teleport::calc_() {
    TeleportBase::calc_();
}

sead::Vector3f* Teleport::getTeleportPos() {
    return &mTeleportPos;
}

void Teleport::updateTeleportPos() {
    mTeleportPos = *getTargetPosParam() + mOffset;
}

}  // namespace uking::action

#include "Game/Actor/Action/actionGanonBeamMove.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GanonBeamMove::GanonBeamMove(const InitArg& arg) : BeamMove(arg) {}

GanonBeamMove::~GanonBeamMove() = default;

bool GanonBeamMove::init_(sead::Heap* heap) {
    return BeamMove::init_(heap);
}

void GanonBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    BeamMove::enter_(params);
    if (auto* owner = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent())) {
        owner->getMtx().getTranslation(mOwnerPos);
        mActor->resetConnectedCalcParent(false);
    } else {
        mActor->getMtx().getTranslation(mOwnerPos);
    }
}

void GanonBeamMove::leave_() {
    BeamMove::leave_();
}

void GanonBeamMove::loadParams_() {
    BeamMove::loadParams_();
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void GanonBeamMove::calc_() {
    BeamMove::calc_();
}

s32 GanonBeamMove::getAttackPower() {
    return *mAttackPower_m;
}

s32 GanonBeamMove::getAttackPowerForPlayer() {
    return *mAttackPowerForPlayer_m;
}

bool GanonBeamMove::shouldReflect(const act::AttackInfo* info) {
    return !*mIsReflectThrownBullet_a && BeamMove::shouldReflect(info);
}

bool GanonBeamMove::shouldDeflect(const act::AttackInfo* info) {
    return !*mIsReflectThrownBullet_a && BeamMove::shouldDeflect(info);
}

void GanonBeamMove::getReflectDir(sead::Vector3f* dir) {
    const auto position = mActor->getMtx().getTranslation();
    auto to_owner = mOwnerPos + *mPosOffset_m - position;
    to_owner.normalize();
    *dir = to_owner * mMoveDir.length();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionGanonFallAttack.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

constexpr int cFallAttackBit = 3;

}  // namespace

GanonFallAttack::GanonFallAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonFallAttack::~GanonFallAttack() = default;

bool GanonFallAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GanonFallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getCharacterController()) {
        setFailed();
        return;
    }

    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mTurnSpeed.value = mTurnSpeed.prev_value = 0.0f;
    mWaitingForFallStart = true;
    mHasLanded = false;
    playAS("Fall_Attack", false, 0, 0, -1.0f);
    if (auto* boss = sead::DynamicCast<act::LastBoss>(mActor))
        boss->mStateFlags.setBit(cFallAttackBit);
}

void GanonFallAttack::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }
    if (auto* boss = sead::DynamicCast<act::LastBoss>(mActor))
        boss->mStateFlags.resetBit(cFallAttackBit);
}

void GanonFallAttack::loadParams_() {
    getStaticParam(&mIsEmitShockWave_s, "IsEmitShockWave");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonFallAttack::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

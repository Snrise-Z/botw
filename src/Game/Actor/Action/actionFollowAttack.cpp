#include "Game/Actor/Action/actionFollowAttack.h"

namespace uking::action {

FollowAttack::FollowAttack(const InitArg& arg)
    : ASPlayRotateTurnToTarget(arg), mAttackASController(this) {}

FollowAttack::~FollowAttack() = default;

bool FollowAttack::init_(sead::Heap* heap) {
    if (!ASPlayRotateTurnToTarget::init_(heap))
        return false;

    ASController& controller = mAttackASController;
    controller.init(heap);
    return true;
}

void FollowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateTurnToTarget::enter_(params);
    initAttackType();
    mAttackASController.mIsRodDirHosei = *mIsRodDirHosei_s;
    mAttackASController.resetFlags();
    ASController& controller = mAttackASController;
    controller.enter(params);
}

void FollowAttack::leave_() {
    ASPlayRotateTurnToTarget::leave_();
    ASController& controller = mAttackASController;
    controller.leave();
}

void FollowAttack::loadParams_() {
    ASPlayRotateTurnToTarget::loadParams_();
    ASController& controller = mAttackASController;
    controller.loadParams();
    getStaticParam(&mForceKillMode_s, "ForceKillMode");
    getStaticParam(&mIsRodDirHosei_s, "IsRodDirHosei");
}

void FollowAttack::calc_() {
    ASPlayRotateTurnToTarget::calc_();
    ASController& controller = mAttackASController;
    controller.calc();
}

void FollowAttack::initAttackType() {
    // ForceKillMode requests the extra "force kill" behaviour on top of the normal attack type.
    mAttackASController.mAttackType = *mForceKillMode_s ? 0x40000001 : 1;
}

}  // namespace uking::action

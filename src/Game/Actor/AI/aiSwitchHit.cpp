#include "Game/Actor/AI/aiSwitchHit.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

SwitchHit::SwitchHit(const InitArg& arg) : SwitchAI(arg) {}

SwitchHit::~SwitchHit() = default;

bool SwitchHit::init_(sead::Heap* heap) {
    if (!SwitchAI::init_(heap))
        return false;

    auto* body = mActor->getMainBody();
    if (body) {
        if (mActor->getConstraints().hasConstraints()) {
            body->enableContactLayer(ksys::phys::ContactLayer::EntityGround);
            body->enableContactLayer(ksys::phys::ContactLayer::EntityGroundRough);
        }
        body->clearImpulseAccumulationDisabled(false);
    }
    return true;
}

void SwitchHit::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
    mWaitTimer = *mWaitTime_s;
    mIsHit = false;
    mWaitFinished = false;
}

void SwitchHit::leave_() {
    SwitchAI::leave_();
}

void SwitchHit::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mWaitTime_s, "WaitTime");
}

bool SwitchHit::shouldTurnOn() {
    if (!isCurrentChild("オフ待機"))
        return false;
    return mIsHit && mWaitFinished;
}

bool SwitchHit::shouldTurnOff() {
    if (!isCurrentChild("オン待機"))
        return false;
    return mIsHit && mWaitFinished;
}

bool SwitchHit::isTurnOnFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オン"))
        return child->isChangeable();
    return false;
}

bool SwitchHit::isTurnOffFinished() {
    auto* child = getCurrentChild();
    if (isCurrentChild("オフ"))
        return child->isChangeable();
    return false;
}

void SwitchHit::changeToOffWait() {
    mWaitTimer = 0;
    changeChild("オフ待機");
}

void SwitchHit::changeToOnWait() {
    mWaitTimer = 0;
    changeChild("オン待機");
}

void SwitchHit::changeToOff() {
    changeChild("オフ");
}

void SwitchHit::changeToOn() {
    changeChild("オン");
}

}  // namespace uking::ai

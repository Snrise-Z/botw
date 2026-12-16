#include "Game/Actor/Action/actionLastBossJustGuard.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LastBossJustGuard::LastBossJustGuard(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossJustGuard::~LastBossJustGuard() = default;

bool LastBossJustGuard::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossJustGuard::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("GuardJust", false, 0, 0, -1.0f);
}

void LastBossJustGuard::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossJustGuard::loadParams_() {}

bool LastBossJustGuard::isFinished() const {
    return ksys::act::ai::ActionBase::isFinished() ||
           const_cast<LastBossJustGuard*>(this)->isFinishedAS(0, 0);
}

bool LastBossJustGuard::isChangeable() const {
    return true;
}

void LastBossJustGuard::calc_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action

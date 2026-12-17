#include "Game/Actor/Action/actionGuardianActionBase.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianActionBase::GuardianActionBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GuardianActionBase::~GuardianActionBase() = default;

bool GuardianActionBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GuardianActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* move = getGuardianMoveController())
        move->mMoveDirCalc = this;
}

void GuardianActionBase::leave_() {
    if (auto* move = getGuardianMoveController())
        move->mMoveDirCalc = nullptr;
}

void GuardianActionBase::loadParams_() {}

uking::act::Enemy* GuardianActionBase::getGuardian() {
    return sead::DynamicCast<uking::act::Enemy>(mActor);
}

uking::act::Guardian* GuardianActionBase::getGuardianActor() {
    return static_cast<uking::act::Guardian*>(getGuardian());
}

uking::act::GuardianMoveBase* GuardianActionBase::getGuardianMoveController() {
    if (!mActor)
        return nullptr;

    ksys::act::BaseProc* proc = mActor;
    if (!sead::IsDerivedFrom<uking::act::Enemy>(proc)) {
        // Guardians that are parts of another actor use the movement controller of the actor
        // they are attached to.
        proc = proc->getConnectedCalcParent();
        if (!sead::IsDerivedFrom<ksys::act::BaseProc>(proc))
            return nullptr;
        if (!sead::IsDerivedFrom<uking::act::Enemy>(proc))
            return nullptr;
    }

    return static_cast<uking::act::Guardian*>(proc)->mMoveController;
}

void GuardianActionBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

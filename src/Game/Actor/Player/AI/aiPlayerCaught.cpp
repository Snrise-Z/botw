#include "Game/Actor/Player/AI/aiPlayerCaught.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PlayerCaught::PlayerCaught(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerCaught::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerCaught::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::Hover);

    act::setPhysicsGroupHandlerFromActor(
        mActor, sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent()));

    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("掴まれる");
}

void PlayerCaught::calc_() {
    if (handlePendingChildChange())
        return;

    auto* child = getCurrentChild();
    if (child->isChangeable() && isCurrentChild("掴まれる") && !mActor->getConnectedCalcParent())
        setFailed();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("掴まれる")) {
            auto* actor = mActor;
            auto* parent = actor->getConnectedCalcParent();
            setFailed();
            if (parent)
                actor->resetConnectedCalcParent(false);
        } else {
            setFinished();
        }
    }
}

void PlayerCaught::leave_() {
    act::restorePhysicsGroupHandler(mActor);
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::InAir);
}

bool PlayerCaught::isFinished() const {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;
    return true;
}

bool PlayerCaught::isChangeable() const {
    return false;
}

}  // namespace uking::ai

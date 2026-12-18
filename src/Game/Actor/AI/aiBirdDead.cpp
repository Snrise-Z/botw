#include "Game/Actor/AI/aiBirdDead.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

BirdDead::BirdDead(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BirdDead::~BirdDead() = default;

bool BirdDead::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The original spills the value returned by
// CharacterController::getState() to the stack before comparing it (the getter returns an enum
// wrapper class there); our build keeps the value in a register. The calls, the branch and the
// child transitions are identical.
void BirdDead::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    mSavedGravityFactor = controller->mGravityFactor;

    if (controller->isOnGround()) {
        controller->setMotionType(ksys::act::MotionType::Normal);
        changeChild("通常死亡", params);
        return;
    }

    // A character that is already jumping keeps its motion type.
    if (controller->getState() != 1)
        controller->setMotionType(ksys::act::MotionType::InAir);

    controller->setGravityFactor(*mGravityScale_s);
    changeChild("空中死亡", params);
}

void BirdDead::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        setFinished();
        return;
    }

    // The original code also queries the child's changeable state and ignores the result.
    child->isChangeable();
}

void BirdDead::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setGravityFactor(mSavedGravityFactor);
}

void BirdDead::loadParams_() {
    getStaticParam(&mGravityScale_s, "GravityScale");
}

}  // namespace uking::ai

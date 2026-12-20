#include "Game/Actor/AI/aiRemainsElectricRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

RemainsElectricRoot::RemainsElectricRoot(const InitArg& arg) : RemainsRoot(arg) {}

RemainsElectricRoot::~RemainsElectricRoot() = default;

bool RemainsElectricRoot::init_(sead::Heap* heap) {
    return RemainsRoot::init_(heap);
}

void RemainsElectricRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    RemainsRoot::enter_(params);
}

void RemainsElectricRoot::calc_() {
    RemainsRoot::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeToNormalAction();

    // The world manager compares the camera distance stored here against a threshold to decide
    // whether the electric battle is close.
    ksys::world::Manager::instance()->setCameraDistForRemainsElectric(
        mActor->getMtx().getTranslation());
}

void RemainsElectricRoot::leave_() {
    RemainsRoot::leave_();
}

void RemainsElectricRoot::loadParams_() {
    RemainsRoot::loadParams_();
}

void RemainsElectricRoot::setupRailMove() {}

void RemainsElectricRoot::updateChildAction(bool onEnter) {
    RemainsRoot::updateChildAction(onEnter);
}

}  // namespace uking::ai

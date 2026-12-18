#include "Game/Actor/Action/actionDynamicFireWood.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Message that tells the dynamically created firewood that it should disappear.
static constexpr u32 cEatenMessageType = 0x080000be;

DynamicFireWood::DynamicFireWood(const InitArg& arg) : FireWood(arg) {}

DynamicFireWood::~DynamicFireWood() = default;

bool DynamicFireWood::init_(sead::Heap* heap) {
    return FireWood::init_(heap);
}

void DynamicFireWood::enter_(ksys::act::ai::InlineParamPack* params) {
    FireWood::enter_(params);
    mIsEaten = false;
}

void DynamicFireWood::leave_() {
    FireWood::leave_();
}

void DynamicFireWood::loadParams_() {
    FireWood::loadParams_();
}

void DynamicFireWood::calc_() {
    FireWood::calc_();

    if (!mIsEaten)
        return;

    if (auto* die_info = mActor->getDieInfo())
        die_info->mState = 1;

    mActor->deleteAndCreateDropAndEmit(0);
}

bool DynamicFireWood::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cEatenMessageType && !mIsDemoTriggered) {
        mIsEaten = true;
        return true;
    }

    return FireWood::handleMessage_(message);
}

bool DynamicFireWood::canTriggerDemo() {
    if (mIsEaten)
        return false;

    return FireWood::canTriggerDemo();
}

}  // namespace uking::action

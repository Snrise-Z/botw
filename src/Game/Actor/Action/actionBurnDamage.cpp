#include "Game/Actor/Action/actionBurnDamage.h"

#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BurnDamage::BurnDamage(const InitArg& arg) : TimeredASPlay(arg) {}

BurnDamage::~BurnDamage() = default;

bool BurnDamage::init_(sead::Heap* heap) {
    return TimeredASPlay::init_(heap);
}

void BurnDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);
    mFlags.reset(Flag::Changeable);
}

void BurnDamage::leave_() {
    TimeredASPlay::leave_();
}

void BurnDamage::loadParams_() {
    TimeredASPlay::loadParams_();
}

void BurnDamage::calc_() {
    TimeredASPlay::calc_();

    // The action only ends once the actor's burning element state has been cleared.
    auto* actor = static_cast<uking::act::DynamicActor*>(mActor);
    if (actor && actor->hasElementState(2))
        return;

    setFinished();
}

}  // namespace uking::action

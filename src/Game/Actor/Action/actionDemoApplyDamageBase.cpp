#include "Game/Actor/Action/actionDemoApplyDamageBase.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DemoApplyDamageBase::DemoApplyDamageBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoApplyDamageBase::~DemoApplyDamageBase() = default;

bool DemoApplyDamageBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoApplyDamageBase::oneShot_() {
    s32* life = mActor->getLife();
    s32 remaining = life ? *life : 1;

    const s32 damage = *mValue_d;
    if (remaining > damage)
        remaining -= damage;
    else
        remaining = 0;

    *mActor->getLife() = remaining;
    return true;
}

void DemoApplyDamageBase::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
}

}  // namespace uking::action

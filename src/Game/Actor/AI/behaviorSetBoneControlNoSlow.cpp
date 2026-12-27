#include "Game/Actor/AI/behaviorSetBoneControlNoSlow.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"

namespace uking::behavior {

SetBoneControlNoSlow::SetBoneControlNoSlow(const InitArg& arg) : Behavior(arg) {}

SetBoneControlNoSlow::~SetBoneControlNoSlow() = default;

bool SetBoneControlNoSlow::init_(sead::Heap*) {
    return true;
}

void SetBoneControlNoSlow::enter() {
    auto* control = mActor->getActorBoneControl();
    const f32 rate = [] {
        if (!act::isSlowTimeMaybe())
            return 1.0f;
        if (act::cSlowTimeRate > 0.001f)
            return 1.0f / act::cSlowTimeRate;
        return 1.0f;
    }();
    if (control)
        control->setRateScale(rate);
}

void SetBoneControlNoSlow::calc() {}

void SetBoneControlNoSlow::leave() {
    if (auto* control = mActor->getActorBoneControl())
        control->setRateScale(1.0f);
}

void SetBoneControlNoSlow::loadParams() {}

}  // namespace uking::behavior

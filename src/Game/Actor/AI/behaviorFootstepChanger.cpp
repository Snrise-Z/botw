#include "Game/Actor/AI/behaviorFootstepChanger.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkUtil.h"

namespace uking::behavior {

FootstepChanger::FootstepChanger(const InitArg& arg) : Behavior(arg) {}

bool FootstepChanger::init_(sead::Heap* heap) {
    return true;
}

void FootstepChanger::enter() {
    auto* effects = mActor->getXLink();
    if (effects && effects->mFootStepProc)
        ksys::xlink::changeFootStepKey(effects->mFootStepProc, mFootstepKey.cstr(),
                                       *mChangeDuration);
}

void FootstepChanger::calc() {}

void FootstepChanger::leave() {
    auto* effects = mActor->getXLink();
    if (effects && effects->mFootStepProc)
        ksys::xlink::resetFootStepKey(effects->mFootStepProc);
}

void FootstepChanger::loadParams() {
    getS32(&mChangeDuration, "ChangeDuration");
    getString(&mFootstepKey, "FootstepKey");
}

}  // namespace uking::behavior

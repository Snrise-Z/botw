#include "Game/Actor/AI/behaviorFootstepSilencer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkFootStepProc.h"

namespace uking::behavior {

FootstepSilencer::FootstepSilencer(const InitArg& arg) : Behavior(arg) {}

FootstepSilencer::~FootstepSilencer() = default;

bool FootstepSilencer::init_(sead::Heap* heap) {
    return true;
}

void FootstepSilencer::enter() {
    auto* effects = mActor->getXLink();
    if (effects && effects->mFootStepProc)
        effects->mFootStepProc->setSilenced(true);
}

void FootstepSilencer::calc() {}

void FootstepSilencer::leave() {
    auto* effects = mActor->getXLink();
    if (effects && effects->mFootStepProc)
        effects->mFootStepProc->setSilenced(false);
}

void FootstepSilencer::loadParams() {}

}  // namespace uking::behavior

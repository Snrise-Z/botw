#include "Game/Actor/AI/behaviorFootstepReactionChanger.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkUtil.h"

namespace uking::behavior {

namespace {

template <typename Type>
Type reactionTypeFromText(const sead::SafeString& name) {
    for (auto type : Type()) {
        if (name == type.text())
            return type;
    }
    return {};
}

}  // namespace

FootstepReactionChanger::FootstepReactionChanger(const InitArg& arg) : Behavior(arg) {}

bool FootstepReactionChanger::init_(sead::Heap* heap) {
    return true;
}

void FootstepReactionChanger::enter() {
    ksys::xlink::changeFootStepReaction(mActor->getXLink()->mFootStepProc, mReactionType,
                                        mScaleType, *mChangeDuration);
}

void FootstepReactionChanger::calc() {}

void FootstepReactionChanger::leave() {
    ksys::xlink::resetFootStepReaction(mActor->getXLink()->mFootStepProc);
}

void FootstepReactionChanger::loadParams() {
    getS32(&mChangeDuration, "ChangeDuration");
    getString(&mReactionTypeName, "ReactionType");
    getString(&mScaleTypeName, "ScaleType");
    mReactionType = reactionTypeFromText<ksys::reaction::ReactionType>(mReactionTypeName);
    mScaleType = reactionTypeFromText<ksys::reaction::ScaleType>(mScaleTypeName);
}

}  // namespace uking::behavior

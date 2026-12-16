#include "Game/Actor/AI/aiGuardianMiniRecognizeTarget.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GuardianMiniRecognizeTarget::GuardianMiniRecognizeTarget(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GuardianMiniRecognizeTarget::~GuardianMiniRecognizeTarget() = default;

bool GuardianMiniRecognizeTarget::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void GuardianMiniRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getActor()->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsAware)) {
        changeChild("発見");
    } else {
        // The actor has already been noticed: clear the alert flag before entering the
        // "not found yet" child.
        getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
        changeChild("未発見");
    }
}

void GuardianMiniRecognizeTarget::calc_() {
    ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("未発見")) {
            changeChild("発見");
            return;
        }
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("発見")) {
            if (getCurrentChild()->isFinished())
                setFinished();
            else
                setFailed();
        }
    }
}

void GuardianMiniRecognizeTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GuardianMiniRecognizeTarget::loadParams_() {}

}  // namespace uking::ai

#include "KingSystem/Effect/Actor/Action/actionOneTimeEffectLocaterAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace ksys::eft {

OneTimeEffectLocaterAction::OneTimeEffectLocaterAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OneTimeEffectLocaterAction::~OneTimeEffectLocaterAction() = default;

bool OneTimeEffectLocaterAction::init_(sead::Heap* heap) {
    mLocated = false;
    return true;
}

void OneTimeEffectLocaterAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void OneTimeEffectLocaterAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void OneTimeEffectLocaterAction::loadParams_() {}

void OneTimeEffectLocaterAction::calc_() {
    if (!mLocated) {
        mLocated = true;
        auto* actor = getActor();
        if (actor && actor->getXLink()) {
            xlink::xlinkSearchAndEmit(actor->getXLink(), "_OneTime", xlink::SearchType::Both,
                                      &mEffect);
            sead::Matrix34f scale;
            scale.makeS(actor->getScale());
            mEffect.setMtx(actor->getMtx() * scale);
        }
    }

    auto* actor = getActor();
    if (actor && (!actor->getXLink() || actor->getXLink()->areUserInstancesIdle()))
        actor->deleteAndEmit(act::BaseProc::DeleteReason::Normal);
}

}  // namespace ksys::eft

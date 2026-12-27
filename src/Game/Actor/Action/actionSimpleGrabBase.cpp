#include "Game/Actor/Action/actionSimpleGrabBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SimpleGrabBase::SimpleGrabBase(const InitArg& arg) : Grab(arg) {}

SimpleGrabBase::~SimpleGrabBase() = default;

void SimpleGrabBase::loadParams_() {
    Grab::loadParams_();
}

bool SimpleGrabBase::canGrabTarget() {
    auto* child = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (!child)
        return false;
    if (act::hasBodyHitFromActor(mActor, child))
        return true;

    const auto offset = mActor->getMtx().getTranslation() - child->getMtx().getTranslation();
    return offset.length() <= *mCheckRadius_s;
}

}  // namespace uking::action

#include "Game/Actor/Action/actionAreaFireObserve.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmElementInstance.h"

namespace uking::action {

AreaFireObserve::AreaFireObserve(const InitArg& arg) : FireObserveBase(arg) {}

AreaFireObserve::~AreaFireObserve() = default;

void AreaFireObserve::preObserve() {
    mIsObserved = false;
}

bool AreaFireObserve::observeElementMaybe(ksys::chm::ElementInstance* instance) {
    if (!instance)
        return false;

    if (!instance->mConfig)
        return false;

    if (instance->mConfig->type.ref() != 0)
        return false;

    if (instance->mIsActive) {
        mIsObserved = true;
        return true;
    }

    return false;
}

void AreaFireObserve::postObserve() {
    if (mIsObserved)
        mActor->emitBasicSigOn();
    else
        mActor->emitBasicSigOff();
}

}  // namespace uking::action

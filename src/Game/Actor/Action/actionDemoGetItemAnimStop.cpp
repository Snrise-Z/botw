#include "Game/Actor/Action/actionDemoGetItemAnimStop.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace uking::action {

DemoGetItemAnimStop::DemoGetItemAnimStop(const InitArg& arg) : DemoGetItem(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor itself is a no-op.
DemoGetItemAnimStop::~DemoGetItemAnimStop() {
    mWaitASKeyName_s.~SafeStringBase();
}

bool DemoGetItemAnimStop::init_(sead::Heap* heap) {
    return DemoGetItem::init_(heap);
}

bool DemoGetItemAnimStop::oneShot_() {
    if (!DemoGetItem::oneShot_())
        return false;

    auto* actor = mActor;
    playAS(mWaitASKeyName_s.cstr(), false, 0, 0, -1.0f);

    if (auto* as_list = actor->getASList())
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);

    return true;
}

void DemoGetItemAnimStop::loadParams_() {
    DemoGetItem::loadParams_();
    getStaticParam(&mWaitASKeyName_s, "WaitASKeyName");
}

}  // namespace uking::action

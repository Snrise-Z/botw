#include "Game/Actor/AI/behaviorOnTrgGuardOffTargetXLinkCreateBase.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnTrgGuardOffTargetXLinkCreateBase::OnTrgGuardOffTargetXLinkCreateBase(const InitArg& arg)
    : Behavior(arg) {}

bool OnTrgGuardOffTargetXLinkCreateBase::init_(sead::Heap* heap) {
    return true;
}

void OnTrgGuardOffTargetXLinkCreateBase::enter() {}

void OnTrgGuardOffTargetXLinkCreateBase::calc() {
    if (!mActor->getASList()->invokeSequenceCallback(0xe, nullptr, 0, 0,
                                                     &ksys::as::getASEventForThirdSlot, 0, true))
        return;

    eft::Effect effect;
    ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both, &effect);
    setXLinkMtx(&effect);
}

void OnTrgGuardOffTargetXLinkCreateBase::leave() {}

void OnTrgGuardOffTargetXLinkCreateBase::loadParams() {
    getString(&mKey, "Key");
}

}  // namespace uking::behavior

#include "Game/Actor/AI/behaviorGuardFrontBarrierBase.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

GuardFrontBarrierBase::GuardFrontBarrierBase(const InitArg& arg) : OnStateXLinkCreate(arg) {}

GuardFrontBarrierBase::~GuardFrontBarrierBase() = default;

bool GuardFrontBarrierBase::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void GuardFrontBarrierBase::enter() {
    OnStateXLinkCreate::enter();
}

void GuardFrontBarrierBase::calc() {
    OnStateXLinkCreate::calc();
    if (!shouldEmitXLink()) {
        killXLinkHandlesAndEmit();
        return;
    }

    if (!mEffect.isValid() && !mKey.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both,
                                        &mEffect);
}

void GuardFrontBarrierBase::leave() {
    OnStateXLinkCreate::leave();
}

void GuardFrontBarrierBase::loadParams() {
    OnStateXLinkCreate::loadParams();
}

bool GuardFrontBarrierBase::shouldEmitXLink() {
    return mActor->getASList()->invokeSequenceCallback(0xe, nullptr, 0, 0,
                                                       &ksys::as::getASEventForFourthSlot, 0, true);
}

}  // namespace uking::behavior

#include "Game/Actor/AI/behaviorOnChangeXLinkCreateTrgDrop.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnChangeXLinkCreateTrgDrop::OnChangeXLinkCreateTrgDrop(const InitArg& arg)
    : OnChangeXLinkCreate(arg) {}

OnChangeXLinkCreateTrgDrop::~OnChangeXLinkCreateTrgDrop() = default;

bool OnChangeXLinkCreateTrgDrop::init_(sead::Heap* heap) {
    return OnChangeXLinkCreate::init_(heap);
}

void OnChangeXLinkCreateTrgDrop::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateTrgDrop::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateTrgDrop::leave() {
    OnChangeXLinkCreate::leave();
}

void OnChangeXLinkCreateTrgDrop::loadParams() {
    OnChangeXLinkCreate::loadParams();
    mActor->getRootAi()->getAITreeVariable2(&mIsDrop, "IsDrop");
}

void OnChangeXLinkCreateTrgDrop::emitXLink() {
    if (*mIsDrop)
        ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);
}

}  // namespace uking::behavior

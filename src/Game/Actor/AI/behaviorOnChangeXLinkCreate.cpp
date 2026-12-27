#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"

#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnChangeXLinkCreate::OnChangeXLinkCreate(const InitArg& arg) : Behavior(arg) {}

bool OnChangeXLinkCreate::init_(sead::Heap* heap) {
    return true;
}

void OnChangeXLinkCreate::enter() {
    emitXLink();
}

void OnChangeXLinkCreate::calc() {}

void OnChangeXLinkCreate::leave() {}

void OnChangeXLinkCreate::loadParams() {
    auto& do_on_change_ai = mDoOnChangeAI;
    getString(&mKey, "Key");
    getBool(&do_on_change_ai, "DoOnChangeAI");
}

void OnChangeXLinkCreate::onChangeChild() {
    if (*mDoOnChangeAI)
        emitXLink();
}

void OnChangeXLinkCreate::emitXLink() {
    ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both, nullptr);
}

}  // namespace uking::behavior

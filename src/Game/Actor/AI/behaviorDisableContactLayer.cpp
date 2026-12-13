#include "Game/Actor/AI/behaviorDisableContactLayer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

DisableContactLayer::DisableContactLayer(const InitArg& arg) : Behavior(arg) {}

// NON_MATCHING: the original destructor also stores the vtable pointer (the sead SafeString
// destructor it latches onto is non-trivial there); clang elides that store because every member
// is trivially destructible. Codegen only.
DisableContactLayer::~DisableContactLayer() = default;

// NON_MATCHING: sead's inline string comparison calls assureTerminationImpl_() through the vtable
// once more than the original does, so a stack temporary is materialised; the search and the
// values that are stored are identical.
bool DisableContactLayer::init_(sead::Heap* heap) {
    const bool found = mContactLayer.fromText(mLayerName);
    mContactCallback.mLayer = mContactLayer;
    return found;
}

void DisableContactLayer::enter() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->disableContactLayer(mContactLayer);
        if (*mIgnoreContactPoint) {
            if (auto* info = cc->getContactPointInfo())
                info->setContactCallback(&mContactCallback);
        }
    } else if (auto* body = mActor->getMainBody()) {
        body->enableContactLayer(mContactLayer);
        if (*mIgnoreContactPoint) {
            if (auto* info = body->getContactPointInfo())
                info->setContactCallback(&mContactCallback);
        }
    }
}

void DisableContactLayer::calc() {}

void DisableContactLayer::leave() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->enableContactLayer(mContactLayer);
        if (*mIgnoreContactPoint) {
            if (auto* info = cc->getContactPointInfo())
                info->setContactCallback(nullptr);
        }
    } else if (auto* body = mActor->getMainBody()) {
        body->disableContactLayer(mContactLayer);
        if (*mIgnoreContactPoint) {
            if (auto* info = body->getContactPointInfo())
                info->setContactCallback(nullptr);
        }
    }
}

// NON_MATCHING: same two calls in the same order; clang keeps the temporary key strings' vtable
// pointers in a different callee-saved register, which shrinks the stack frame. Codegen only.
void DisableContactLayer::loadParams() {
    getString(&mLayerName, "LayerNameToDisable");
    getBool(&mIgnoreContactPoint, "IgnoreContactPoint");
}

// NON_MATCHING: identical logic; clang turns the comparison straight into the return value and
// keeps the contact layer in a register, while the original produces the result with separate
// branches and keeps the layer in a stack slot.
bool DisableContactLayer::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    if (!event.body)
        return true;
    return event.body->getContactLayer() != mLayer;
}

}  // namespace uking::behavior

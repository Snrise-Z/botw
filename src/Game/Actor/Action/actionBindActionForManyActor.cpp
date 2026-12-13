#include "Game/Actor/Action/actionBindActionForManyActor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

BindActionForManyActor::BindActionForManyActor(const InitArg& arg) : BindAction(arg) {}

BindActionForManyActor::~BindActionForManyActor() = default;

bool BindActionForManyActor::init_(sead::Heap* heap) {
    return BindAction::init_(heap);
}

void BindActionForManyActor::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::Actor* parent =
        sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
    if (parent != nullptr) {
        mParentActorLink.acquire(parent, false);
    } else if (!(*mIsKeepParentActor_d && mParentActorLink.hasProc())) {
        parent = sead::DynamicCast<ksys::act::Actor>(mParentActor_d->getProc(nullptr, nullptr));
        // The original re-runs the runtime type check on the already-casted pointer.
        if (sead::DynamicCast<ksys::act::Actor>(parent) != nullptr)
            mParentActorLink.acquire(parent, false);
        else
            setFailed();
    }

    BindAction::enter_(params);
    mIsFirstCalc = true;
}

void BindActionForManyActor::leave_() {
    BindAction::leave_();
}

void BindActionForManyActor::loadParams_() {
    BindAction::loadParams_();
    getDynamicParam(&mIsKeepParentActor_d, "IsKeepParentActor");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BindActionForManyActor::calc_() {
    BindAction::calc_();
    if (mIsFirstCalc) {
        mIsFirstCalc = false;
        return;
    }

    if (sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent()))
        mActor->resetConnectedCalcParent(false);

    if (!mParentActorLink.hasProc())
        setFailed();
}

void BindActionForManyActor::playBindAS() {}

ksys::act::Actor* BindActionForManyActor::getBindParentActor() {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mParentActorLink.getProc(nullptr, nullptr));
    // The original re-runs the runtime type check on the already-casted pointer.
    return sead::DynamicCast<ksys::act::Actor>(actor);
}

bool BindActionForManyActor::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check. Reading the pointer through an empty
    // asm block defeats that assumption.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    // 0x3000003: unbinds the model from the parent actor.
    if (msg->getType().value != 0x3000003)
        return false;

    clearModelBind();
    return true;
}

}  // namespace uking::action

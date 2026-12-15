#include "KingSystem/ActorSystem/Reaction/actSLinkEmitter.h"

#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace ksys::reaction {

namespace {

/// Fades the event held by `handle`, mirroring xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 time) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));

    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));

    handle->getEvent()->fade(time);
}

}  // namespace

// NON_MATCHING: the address of the FixedSafeString buffer is computed into a different register
// and one instruction later than in the original; the constructed state is identical
// (register allocation only).
SLinkEmitter::SLinkEmitter() = default;

SLinkEmitter::~SLinkEmitter() {
    clear();
}

void SLinkEmitter::clear() {
    for (Node** it = mNodes.data(); it != mNodes.data() + mNodes.size(); ++it) {
        Node* node = *it;
        fadeHandle(&node->mHandle, -1);
        node->mHasEmitted = false;
    }
    mNodes.freeBuffer();

    for (sead::PtrArray<act::Actor>** it = mProcBuckets.data();
         it != mProcBuckets.data() + mProcBuckets.size(); ++it)
        (*it)->freeBuffer();
    mProcBuckets.freeBuffer();

    mProc = nullptr;
}

}  // namespace ksys::reaction

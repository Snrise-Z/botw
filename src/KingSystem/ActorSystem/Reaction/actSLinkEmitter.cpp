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

SLinkEmitter::SLinkEmitter() = default;

SLinkEmitter::~SLinkEmitter() {
    clear();
}

// NON_MATCHING: the loop preheaders test the byte length of each array (the element count scaled
// to pointer size) instead of the element count itself, adding one shift per loop; the loop bodies,
// iteration counts and effects are identical (codegen only).
void SLinkEmitter::clear() {
    for (auto it = mNodes.begin(); it != mNodes.end(); ++it) {
        Node& node = *it;
        fadeHandle(&node.mHandle, -1);
        node.mHasEmitted = false;
    }
    mNodes.freeBuffer();

    for (auto it = mProcBuckets.begin(); it != mProcBuckets.end(); ++it)
        it->freeBuffer();
    mProcBuckets.freeBuffer();

    mProc = nullptr;
}

}  // namespace ksys::reaction

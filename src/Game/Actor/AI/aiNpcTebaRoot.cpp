#include "Game/Actor/AI/aiNpcTebaRoot.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

NpcTebaRoot::NpcTebaRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NpcTebaRoot::~NpcTebaRoot() = default;

bool NpcTebaRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NpcTebaRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void NpcTebaRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NpcTebaRoot::loadParams_() {
    getStaticParam(&mShowMessageLockonMinInterval_s, "ShowMessageLockonMinInterval");
    getStaticParam(&mApproachPlayerHeight_s, "ApproachPlayerHeight");
    getStaticParam(&mShowMessageDoDist_s, "ShowMessageDoDist");
}

// NON_MATCHING: the original checks for a null message before reading its type. ActionBase
// forwards a reference to the live message, so that extra branch is unreachable.
bool NpcTebaRoot::handleMessage_(const ksys::Message& message) {
    constexpr u32 cLockOnMessageType = 0x0800000e;
    if (message.getType().value != cLockOnMessageType)
        return false;

    mLockOnMessagePending = true;
    return true;
}

}  // namespace uking::ai

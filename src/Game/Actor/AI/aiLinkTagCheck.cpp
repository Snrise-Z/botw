#include "Game/Actor/AI/aiLinkTagCheck.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

LinkTagCheck::LinkTagCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool LinkTagCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler hoists the actor pointer load above the
// signal type load and emits the signal type comparisons in a different order, and it materialises
// the isCurrentChild string argument with separate stores instead of a paired store. The values
// computed and the control flow are identical.
void LinkTagCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    bool on = false;
    if (hasPlacementLink()) {
        on = isSignalOn();
    } else {
        on = *mIsNotConnectOn_s;
    }

    if (on) {
        changeChild("オン");
        setEnableJobTimer();
    } else {
        changeChild("オフ");
        setEnableJobTimer();
    }

    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: pure codegen difference. The compiler hoists the actor pointer load above the
// signal type load, allocates different registers for the child-ended flag and the string
// temporaries, and materialises the isCurrentChild string argument with separate stores instead of
// a paired store. The values computed and the control flow are identical.
void LinkTagCheck::calc_() {
    if (hasPlacementLink()) {
        const bool active = isSignalOn();

        bool child_ended = true;
        if (*mIsCheckChildEnd_s) {
            auto* child = getCurrentChild();
            child_ended = child->isFinished() || child->isFailed();
        }

        if (active) {
            if (child_ended && isCurrentChild("オフ"))
                changeChild("オン");
            setEnableJobTimer();
        } else {
            if (child_ended && isCurrentChild("オン"))
                changeChild("オフ");
            setEnableJobTimer();
        }
    } else if (*mIsNotConnectOn_s) {
        if (isCurrentChild("オフ"))
            changeChild("オン");
        setEnableJobTimer();
    } else {
        setEnableJobTimer();
    }
}

inline bool LinkTagCheck::hasPlacementLink() const {
    switch (*mSignalType_s) {
    case 0:
        return mActor->hasPlacementLinkForBasicSig();
    case 1:
        return mActor->hasForbidAttentionLink_0();
    case 2:
        return mActor->hasPlacementLinkWithTypeRemains();
    }
    return false;
}

inline bool LinkTagCheck::isSignalOn() const {
    switch (*mSignalType_s) {
    case 0:
        return mActor->checkBasicSig();
    case 1:
        return mActor->checkForbidAttentionSignal();
    case 2:
        return mActor->checkRemainsSignal();
    }
    return false;
}

inline void LinkTagCheck::setEnableJobTimer() {
    switch (*mSetEnableJobTimerTiming_s) {
    case 1:
        if (isCurrentChild("オン"))
            mActor->refreshState();
        break;
    case 2:
        if (isCurrentChild("オフ"))
            mActor->refreshState();
        break;
    case 3:
        mActor->refreshState();
        break;
    }
}

void LinkTagCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LinkTagCheck::loadParams_() {
    getStaticParam(&mSignalType_s, "SignalType");
    getStaticParam(&mSetEnableJobTimerTiming_s, "SetEnableJobTimerTiming");
    getStaticParam(&mIsNotConnectOn_s, "IsNotConnectOn");
    getStaticParam(&mIsCheckChildEnd_s, "IsCheckChildEnd");
}

}  // namespace uking::ai

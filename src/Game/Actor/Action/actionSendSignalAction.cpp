#include "Game/Actor/Action/actionSendSignalAction.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

SendSignalAction::SendSignalAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SendSignalAction::~SendSignalAction() = default;

bool SendSignalAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SendSignalAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mSignalType_d != 0) {
        setFailed();
    } else if (getActor()->checkLinkBasicSig() == *mValue_d) {
        setFinished();
    } else {
        mTimer.reset(300.0f);
        return;
    }

    mFlags.set(Flag::Changeable);
}

void SendSignalAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void SendSignalAction::loadParams_() {
    getDynamicParam(&mSignalType_d, "SignalType");
    getDynamicParam(&mValue_d, "Value");
}

// NON_MATCHING: register allocation differs and the compiler strength-reduces the copy loop for
// the (unused) signal-name string; control flow, calls and signal handling are identical.
// Codegen only.
void SendSignalAction::calc_() {
    if (isFinished())
        return;
    if (isFailed())
        return;

    if (mTimer.value <= sead::Mathf::epsilon()) {
        sead::FixedSafeString<16> name;
        if (*mSignalType_d == 0) {
            if (*mValue_d)
                name = "OnBasic";
            else
                name = "OffBasic";
        }
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (*mSignalType_d != 0) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (getActor()->checkLinkBasicSig() == *mValue_d) {
        const s32 signal = *mSignalType_d * 2;
        const auto signal_is_set = [&](s32 bit) {
            auto* child_ai = getActor()->getRootAi()->getFirstAiChild();
            // The signal bitfield lives just past the Ai subobject.
            const u16 signals =
                *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(child_ai) + 0x4a);
            return (signals & (1 << bit)) != 0;
        };
        if (signal_is_set(signal) || signal_is_set(signal | 1)) {
            setFinished();
            mFlags.set(Flag::Changeable);
        }
    } else if (*mSignalType_d == 0) {
        if (*mValue_d)
            getActor()->emitBasicSigOn();
        else
            getActor()->emitBasicSigOff();
    }

    mTimer.update();
}

}  // namespace uking::action

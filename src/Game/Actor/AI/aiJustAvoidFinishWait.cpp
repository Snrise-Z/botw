#include "Game/Actor/AI/aiJustAvoidFinishWait.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

JustAvoidFinishWait::JustAvoidFinishWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

JustAvoidFinishWait::~JustAvoidFinishWait() = default;

bool JustAvoidFinishWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void JustAvoidFinishWait::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("メイン", params);
}

void JustAvoidFinishWait::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isChangeable())
        mFlags.set(Flag::Changeable);

    if (child->isFinished() || child->isFailed()) {
        if (!uking::act::isSlowTimeActiveMaybe()) {
            if (isCurrentChild("メイン") && *mIsUseWaitAfterMain_s)
                changeChild("待機", nullptr);
            else if (child->isFinished())
                setFinished();
            else
                setFailed();
        }
    }
}

void JustAvoidFinishWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void JustAvoidFinishWait::loadParams_() {
    getStaticParam(&mIsUseWaitAfterMain_s, "IsUseWaitAfterMain");
}

}  // namespace uking::ai

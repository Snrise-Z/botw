#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

SeqTwoAction::SeqTwoAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool SeqTwoAction::isChangeable() const {
    if (*mIsNoChangeable_s)
        return false;
    auto* child = getCurrentChild();
    if (child->isChangeable())
        return true;
    if (!*mIsEndChangeable_s)
        return false;
    return child->isFinished() || child->isFailed();
}

bool SeqTwoAction::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (shouldFinish())
        return true;
    if (!isCurrentChild("後行動"))
        return false;
    return getCurrentChild()->isFinished();
}

// NON_MATCHING: pure codegen difference. clang places the `return false` block after the common
// epilogue instead of inline, and drops the dead flag computation the original kept.
bool SeqTwoAction::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!*mIsFinishedByFailAction_s && !isCurrentChild("後行動"))
        return false;
    return getCurrentChild()->isFailed();
}

void SeqTwoAction::calc_() {
    auto* child = getCurrentChild();
    if (shouldChangeToSecondAction() && isCurrentChild("先行動")) {
        changeChild("後行動");
        return;
    }
    if (shouldFinish()) {
        setFinished();
        return;
    }
    if (child->isFinished() || child->isFailed()) {
        if (!child->isFailed() || !*mIsFinishedByFailAction_s) {
            if (isCurrentChild("先行動")) {
                changeChild("後行動");
                return;
            }
            if (child->isFinished()) {
                setFinished();
                return;
            }
        }
        setFailed();
    }
}

void SeqTwoAction::handlePendingChildChange_() {
    changeChild(mPendingChildIdx);
}

void SeqTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (handlePendingChildChange())
        return;
    if (shouldSkipFirstAction())
        changeChild("後行動", params);
    else
        changeChild("先行動", params);
}

void SeqTwoAction::loadParams_() {
    getStaticParam(&mIsFinishedByFailAction_s, "IsFinishedByFailAction");
    getStaticParam(&mIsEndChangeable_s, "IsEndChangeable");
    getStaticParam(&mIsNoChangeable_s, "IsNoChangeable");
}

bool SeqTwoAction::shouldFinish() const {
    return false;
}

bool SeqTwoAction::shouldChangeToSecondAction() const {
    return false;
}

bool SeqTwoAction::shouldSkipFirstAction() const {
    return false;
}

}  // namespace uking::ai

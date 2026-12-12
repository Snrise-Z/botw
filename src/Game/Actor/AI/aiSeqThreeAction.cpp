#include "Game/Actor/AI/aiSeqThreeAction.h"

namespace uking::ai {

SeqThreeAction::SeqThreeAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqThreeAction::~SeqThreeAction() = default;

bool SeqThreeAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqThreeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (handlePendingChildChange())
        return;
    changeChild("先行動", params);
}

void SeqThreeAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqThreeAction::loadParams_() {
    getStaticParam(&mIsFinishedByFailAction_s, "IsFinishedByFailAction");
    getStaticParam(&mIsEndChangeable_s, "IsEndChangeable");
    getStaticParam(&mIsNoChangeable_s, "IsNoChangeable");
}

bool SeqThreeAction::isChangeable() const {
    if (*mIsNoChangeable_s)
        return false;
    if (ksys::act::ai::Ai::isChangeable())
        return true;
    if (!*mIsEndChangeable_s)
        return false;
    auto* child = getCurrentChild();
    if (child->isFinished())
        return true;
    return child->isFailed();
}

bool SeqThreeAction::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("後行動"))
        return false;
    return getCurrentChild()->isFinished();
}

// NON_MATCHING: pure codegen difference. clang places the `return false` block after the common
// epilogue instead of inline, and drops the dead flag computation the original kept.
bool SeqThreeAction::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!*mIsFinishedByFailAction_s && !isCurrentChild("後行動"))
        return false;
    return getCurrentChild()->isFailed();
}

void SeqThreeAction::handlePendingChildChange_() {
    changeChild(mPendingChildIdx);
}

void SeqThreeAction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (*mIsFinishedByFailAction_s && child->isFailed()) {
            setFailed();
            return;
        }

        if (isCurrentChild("先行動"))
            changeChild("中行動");
        else if (isCurrentChild("中行動"))
            changeChild("後行動");
        else if (child->isFinished())
            setFinished();
        else
            setFailed();
    }
}

}  // namespace uking::ai

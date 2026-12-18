#include "Game/Actor/AI/aiChildHaveSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::ai {

ChildHaveSelect::ChildHaveSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChildHaveSelect::~ChildHaveSelect() = default;

bool ChildHaveSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

bool ChildHaveSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;

    return getCurrentChild() && getCurrentChild()->isFailed();
}

bool ChildHaveSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    return getCurrentChild() && getCurrentChild()->isFinished();
}

void ChildHaveSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor->getConnectedCalcChild())
        changeChild("子所持", params);
    else
        changeChild("非子所持", params);
}

void ChildHaveSelect::calc_() {
    if (!*mIsCheckEveryFrame_s)
        return;

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed() && !child->isChangeable())
        return;

    if (mActor->getConnectedCalcChild()) {
        if (isCurrentChild("非子所持"))
            changeChild("子所持", nullptr);
    } else {
        if (isCurrentChild("子所持"))
            changeChild("非子所持", nullptr);
    }
}

void ChildHaveSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChildHaveSelect::loadParams_() {
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiForkActionAndJoin.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForkActionAndJoin::ForkActionAndJoin(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ForkActionAndJoin::~ForkActionAndJoin() = default;

bool ForkActionAndJoin::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ForkActionAndJoin::enter_(ksys::act::ai::InlineParamPack* params) {
    mResult = 0;
    changeChild("行動", params);
}

void ForkActionAndJoin::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("行動")) {
            mResult = !child->isFinished();
            changeChild("同期待ち");
            return;
        }

        if (mResult == 0)
            setFinished();
        else
            setFailed();
        return;
    }

    child->isChangeable();
}

bool ForkActionAndJoin::isFinished() const {
    if (isCurrentChild("行動"))
        return getCurrentChild()->isFinished();
    return mResult == 0;
}

bool ForkActionAndJoin::isFailed() const {
    if (isCurrentChild("行動"))
        return getCurrentChild()->isFailed();
    return mResult == 1;
}

void ForkActionAndJoin::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ForkActionAndJoin::loadParams_() {}

}  // namespace uking::ai

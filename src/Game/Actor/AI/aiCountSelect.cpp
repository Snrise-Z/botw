#include "Game/Actor/AI/aiCountSelect.h"

namespace uking::ai {

CountSelect::CountSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CountSelect::~CountSelect() = default;

bool CountSelect::init_(sead::Heap* heap) {
    mEntryCount = 0;
    return true;
}

void CountSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 count = mEntryCount++;
    if (count < *mCounter_s)
        changeChild("以前", params);
    else
        changeChild("以後", params);
}

void CountSelect::calc_() {}

bool CountSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool CountSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void CountSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CountSelect::loadParams_() {
    getStaticParam(&mCounter_s, "Counter");
}

}  // namespace uking::ai

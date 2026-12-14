#include "Game/Actor/AI/aiSeqRandomRepeat.h"

#include <random/seadGlobalRandom.h>

namespace uking::ai {

SeqRandomRepeat::SeqRandomRepeat(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqRandomRepeat::~SeqRandomRepeat() {
    // Keep the destructor out of line so the compiler emits the class's vtable update.
    asm volatile("" ::: "memory");
}

bool SeqRandomRepeat::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqRandomRepeat::enter_(ksys::act::ai::InlineParamPack* params) {
    s32 count = 0;
    if (*mMaxActionNum_s >= 1) {
        const s32 min = *mMinActionNum_s;
        count = sead::GlobalRandom::instance()->getU32(*mMaxActionNum_s + 1 - min) + min;
    }
    mCount = count;

    changeChild("行動", params);
}

// NON_MATCHING: pure codegen difference. The check on the maximum action count is emitted as a
// test against one instead of against zero; both are equivalent for signed values, and the
// control flow, the loaded values and the function size are identical.
void SeqRandomRepeat::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (--mCount > 0) {
            changeChild("行動");
            return;
        }

        if (*mMaxActionNum_s >= 1) {
            setFinished();
            return;
        }

        mCount = 0;
        changeChild("行動");
    }
}

void SeqRandomRepeat::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqRandomRepeat::loadParams_() {
    getStaticParam(&mMinActionNum_s, "MinActionNum");
    getStaticParam(&mMaxActionNum_s, "MaxActionNum");
    getStaticParam(&mIsEndChangeable_s, "IsEndChangeable");
}

bool SeqRandomRepeat::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (*mMaxActionNum_s < 1)
        return false;
    if (!getCurrentChild()->isFinished())
        return false;
    return mCount < 2;
}

bool SeqRandomRepeat::isChangeable() const {
    auto* child = getCurrentChild();
    if (child->isChangeable())
        return true;
    if (!*mIsEndChangeable_s)
        return false;
    return child->isFinished() || child->isFailed();
}

}  // namespace uking::ai

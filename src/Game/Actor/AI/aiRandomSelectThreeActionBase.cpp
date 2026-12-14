#include "Game/Actor/AI/aiRandomSelectThreeActionBase.h"

#include <random/seadGlobalRandom.h>

namespace uking::ai {

RandomSelectThreeActionBase::RandomSelectThreeActionBase(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

RandomSelectThreeActionBase::~RandomSelectThreeActionBase() = default;

bool RandomSelectThreeActionBase::init_(sead::Heap* heap) {
    mNumSkippedActionA = 0;
    mNumSkippedActionB = 0;
    mNumSkippedActionC = 0;
    return true;
}

bool RandomSelectThreeActionBase::isFailed() const {
    if (ksys::act::ai::ActionBase::isFailed())
        return true;

    return getCurrentChild()->isFailed();
}

bool RandomSelectThreeActionBase::isFinished() const {
    if (ksys::act::ai::ActionBase::isFinished())
        return true;

    return getCurrentChild()->isFinished();
}

void RandomSelectThreeActionBase::calc_() {}

void RandomSelectThreeActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    // The original uses the "CorrectRatioA" param for all three actions.
    const f32 rate_a = getRateActionA() + *mCorrectRatioA_s * static_cast<f32>(mNumSkippedActionA);
    const f32 rate_b = getRateActionB() + *mCorrectRatioA_s * static_cast<f32>(mNumSkippedActionB);
    const f32 rate_c = getRateActionC() + *mCorrectRatioA_s * static_cast<f32>(mNumSkippedActionC);

    const f32 total = rate_a + rate_b + rate_c;
    const f32 roll = sead::GlobalRandom::instance()->getF32() * total;
    if (roll < rate_a) {
        mNumSkippedActionA = 0;
        ++mNumSkippedActionB;
        ++mNumSkippedActionC;
        changeChild("行動Ａ", params);
    } else if (roll < rate_a + rate_b) {
        ++mNumSkippedActionA;
        mNumSkippedActionB = 0;
        ++mNumSkippedActionC;
        changeChild("行動Ｂ", params);
    } else {
        ++mNumSkippedActionA;
        ++mNumSkippedActionB;
        mNumSkippedActionC = 0;
        changeChild("行動Ｃ", params);
    }
}

void RandomSelectThreeActionBase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RandomSelectThreeActionBase::loadParams_() {
    getStaticParam(&mCorrectRatioA_s, "CorrectRatioA");
    getStaticParam(&mCorrectRatioB_s, "CorrectRatioB");
    getStaticParam(&mCorrectRatioC_s, "CorrectRatioC");
}

}  // namespace uking::ai

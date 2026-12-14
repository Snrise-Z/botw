#include "Game/Actor/AI/aiRandomSelectTwoActionBase.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

namespace uking::ai {

RandomSelectTwoActionBase::RandomSelectTwoActionBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RandomSelectTwoActionBase::~RandomSelectTwoActionBase() = default;

bool RandomSelectTwoActionBase::init_(sead::Heap* heap) {
    mCountAction = 0;
    return true;
}

bool RandomSelectTwoActionBase::isFailed() const {
    if (ksys::act::ai::ActionBase::isFailed())
        return true;

    return getCurrentChild()->isFailed();
}

bool RandomSelectTwoActionBase::isFinished() const {
    if (ksys::act::ai::ActionBase::isFinished())
        return true;

    return getCurrentChild()->isFinished();
}

void RandomSelectTwoActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 roll = static_cast<s32>(sead::GlobalRandom::instance()->getU32(100));

    s32 rate = getActionARate();
    if (mCountAction >= 1)
        rate -= *mCorrectRateToB_s * mCountAction;
    else if (mCountAction < 0)
        rate -= *mCorrectRateToA_s * mCountAction;

    rate = sead::Mathi::clamp(rate, 0, 100);
    if (roll < rate)
        changeToActionA(params);
    else
        changeToActionB(params);
}

void RandomSelectTwoActionBase::calc_() {
    if (getCurrentChild()->isFinished()) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isFailed())
        setFailed();
}

void RandomSelectTwoActionBase::changeToActionA(ksys::act::ai::InlineParamPack* params) {
    mCountAction = mCountAction < 1 ? 1 : mCountAction + 1;
    changeChild("行動Ａ", params);
}

void RandomSelectTwoActionBase::changeToActionB(ksys::act::ai::InlineParamPack* params) {
    mCountAction = mCountAction < 0 ? mCountAction - 1 : -1;
    changeChild("行動Ｂ", params);
}

void RandomSelectTwoActionBase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RandomSelectTwoActionBase::loadParams_() {
    getStaticParam(&mCorrectRateToA_s, "CorrectRateToA");
    getStaticParam(&mCorrectRateToB_s, "CorrectRateToB");
}

}  // namespace uking::ai

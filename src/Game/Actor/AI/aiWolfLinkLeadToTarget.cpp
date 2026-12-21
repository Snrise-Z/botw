#include "Game/Actor/AI/aiWolfLinkLeadToTarget.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"

namespace uking::ai {

WolfLinkLeadToTarget::WolfLinkLeadToTarget(const InitArg& arg)
    : LeadToTarget(arg), mWolfLink(nullptr), mIsGiveUpTimerRunning(false) {}

WolfLinkLeadToTarget::~WolfLinkLeadToTarget() = default;

bool WolfLinkLeadToTarget::init_(sead::Heap* heap) {
    if (!LeadToTarget::init_(heap))
        return false;

    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(getActor());
    return mWolfLink != nullptr;
}

void WolfLinkLeadToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    LeadToTarget::enter_(params);
    mIsGiveUpTimerRunning = false;
}

// NON_MATCHING: codegen only. The compiler schedules the reload of the actor pointer and the
// store of the materialised timer index in a different order and passes the index to resetTimer
// with a narrower register move; the timer accesses, calls and control flow are identical.
void WolfLinkLeadToTarget::calc_() {
    LeadToTarget::calc_();

    if (isCurrentChild("待機")) {
        if (mIsGiveUpTimerRunning) {
            // Materialised so that the bounded timer access is emitted, as in the original.
            volatile s32 index = 13;
            if (mWolfLink->getTimerValue(index) <= sead::Mathf::epsilon())
                setFailed();
        } else {
            mIsGiveUpTimerRunning = true;
            mWolfLink->resetTimer(13);
            volatile s32 index = 13;
            mWolfLink->setTimerRate(index, -1.0f);
        }
    } else {
        if (mIsGiveUpTimerRunning) {
            mWolfLink->resetTimer(13);
            mIsGiveUpTimerRunning = false;
        }

        if (!uking::act::isNavMeshFrontClear(nullptr, -1.0f, mWolfLink))
            setFailed();
    }
}

void WolfLinkLeadToTarget::leave_() {
    LeadToTarget::leave_();
}

void WolfLinkLeadToTarget::loadParams_() {
    LeadToTarget::loadParams_();
}

}  // namespace uking::ai

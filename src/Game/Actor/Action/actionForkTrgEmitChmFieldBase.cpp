#include "Game/Actor/Action/actionForkTrgEmitChmFieldBase.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

ForkTrgEmitChmFieldBase::ForkTrgEmitChmFieldBase(const InitArg& arg) : ForkEmitExpandField(arg) {}

ForkTrgEmitChmFieldBase::~ForkTrgEmitChmFieldBase() = default;

bool ForkTrgEmitChmFieldBase::init_(sead::Heap* heap) {
    return ForkEmitExpandField::init_(heap);
}

void ForkTrgEmitChmFieldBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkEmitExpandField::enter_(params);

    mIsEmitted = false;
    mTimer.reset(0.0f);
}

void ForkTrgEmitChmFieldBase::leave_() {
    ForkEmitExpandField::leave_();
}

void ForkTrgEmitChmFieldBase::loadParams_() {
    ForkEmitExpandField::loadParams_();
    getStaticParam(&mEmitIntervalTime_s, "EmitIntervalTime");
}

void ForkTrgEmitChmFieldBase::calc_() {
    ForkEmitExpandField::calc_();

    if (*mEmitIntervalTime_s >= 0) {
        // Keep counting the interval down instead of emitting while it is still running.
        const bool interval_elapsed = mTimer.value <= sead::Mathf::epsilon();
        if (!interval_elapsed)
            mTimer.update();
    }

    if (shouldEmit()) {
        sead::Matrix34f mtx;
        if (getEmitMtx(&mtx))
            emitFieldActor(mtx);
    }
}

// NON_MATCHING: the original materialises the returned sleep state with a branch that sets the
// result to 1 or 0, while this build folds the conditional return into the boolean value returned
// by isStateSleep() directly; every call and the returned value are identical. Codegen only.
bool ForkTrgEmitChmFieldBase::shouldEmit() {
    if (*mEmitIntervalTime_s >= 0) {
        // The field actor can only be emitted again once the interval has elapsed.
        const bool interval_elapsed = mTimer.value <= sead::Mathf::epsilon();
        if (!interval_elapsed)
            return false;
    } else if (mIsEmitted) {
        return false;
    }

    auto& link = getEmitterActorLink();
    if (!link.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    return accessor.isStateSleep();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionHorseWaitEx.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

HorseWaitEx::HorseWaitEx(const InitArg& arg)
    : HorseWaitAction(arg), mLookAtPos(sead::Vector3f::zero) {}

HorseWaitEx::~HorseWaitEx() = default;

bool HorseWaitEx::init_(sead::Heap* heap) {
    return HorseWaitAction::init_(heap);
}

void HorseWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseWaitAction::enter_(params);

    mLookAtTimer = 0.0f;
    mLookAtState = 0;
    mActor->getMtx().getTranslation(mLookAtPos);
}

void HorseWaitEx::leave_() {
    HorseWaitAction::leave_();

    if (auto* rideable = mActor->getRideable()) {
        rideable->mASController.requestSubSlotResync();
        rideable->clearPendingASIfNamedMaybe(uking::act::cASNameRideableWaitSearch.cstr(), nullptr);
    }
}

void HorseWaitEx::loadParams_() {
    HorseWaitAction::loadParams_();
    getStaticParam(&mKeepFrame_s, "KeepFrame");
}

// NON_MATCHING: code generation only. The original combines the two gear checks of the "standing
// still" test into a single conditional read of one of the two fields, keeps the ride state in a
// stack temporary, and allocates the action and the rideable to different registers than this
// build. All calls, conditions and stored values are identical.
void HorseWaitEx::calc_() {
    HorseWaitAction::calc_();

    auto* rideable = mActor->getRideable();
    if (!rideable)
        return;

    auto* as_list = mActor->getASList();

    mFlags.change(Flag::Changeable, !uking::act::isASHoldEventActiveOnSlot0(as_list));

    // While the horse is not mounted and standing still, it occasionally starts searching for
    // something to look at.
    if (rideable->mProcLink.mAppliedRideState != 1) {
        if (rideable->mASController.mRequestedGear == 0 &&
            rideable->mASController.mCurrentGear == 0 &&
            as_list->getCurrentASName(0, 0) != uking::act::cASNameRideableWaitSearch &&
            !uking::act::isASHoldEventActiveOnSlot0(as_list) &&
            sead::GlobalRandom::instance()->getF32() <
                rideable->getAlertProbability() * ksys::VFR::instance()->getDeltaFrame()) {
            rideable->mASController.requestAS(uking::act::cASNameRideableWaitSearch, false);
        }

        mLookAtState = 0;
        return;
    }

    // While mounted, the horse only looks around while playing the wait animation and when no
    // hold event is active.
    if (as_list->getCurrentASName(0, 0) != uking::act::cASNameRideableWait) {
        mLookAtState = 0;
        return;
    }

    if (uking::act::isASHoldEventActiveOnSlot0(as_list)) {
        mLookAtState = 0;
        return;
    }

    sead::Vector3f pos;
    const s32 type = getAwarenessPlayerPosMaybe(this, &pos);

    // When the player is found, look at them and remember the position for a limited number of
    // frames. Otherwise keep looking at the remembered position until the timer runs out.
    if (type == 0 || (type == 2 && (mLookAtState == 1 || rideable->getFamiliarity() < 1.0f))) {
        ksys::Timer::update(&mLookAtTimer, 1.0f);

        if (*mKeepFrame_s < mLookAtTimer) {
            mLookAtState = 0;
            return;
        }

        if (mLookAtState == 0)
            return;

        as_list->setObjectStateFlag(0x42, 3, false, 0);
        as_list->setObjectStateFlag(0x42, 0xc, mLookAtState == 2, 0);
        rideable->setLookAtPos(mLookAtPos, nullptr, 0);
        return;
    }

    mLookAtTimer = 0.0f;
    mLookAtState = type;
    mLookAtPos = pos;
    as_list->setObjectStateFlag(0x42, 3, false, 0);
    as_list->setObjectStateFlag(0x42, 0xc, type == 2, 0);
    rideable->setLookAtPos(pos, nullptr, 0);
}

}  // namespace uking::action

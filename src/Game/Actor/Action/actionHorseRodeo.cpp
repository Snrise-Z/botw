#include "Game/Actor/Action/actionHorseRodeo.h"

#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace uking::action {

HorseRodeo::HorseRodeo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseRodeo::~HorseRodeo() = default;

bool HorseRodeo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseRodeo::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideable();
    mActor->getASList()->setObjectValue(1, 0, 0.0f);

    if (!rideable || (rideable->mFlags & 0x800) == 0)
        rideable->mASController.requestAS(uking::act::cASNameRideableSurprised, false);
    else
        rideable->mASController.requestAS(uking::act::cASNameRideableCourbetteForRodeo, false);

    ksys::PlayReportMgr::instance()->reportDebug("HorseRodeo", mActor->getName());

    mCalmDownCounter = 0;
    mFlags.setDirect(Flag::ASRequested);
}

void HorseRodeo::leave_() {
    if (auto* rideable = mActor->getRideable())
        rideable->mASController.clearRequestedAS(false);
}

void HorseRodeo::loadParams_() {}

// NON_MATCHING: code generation only. The original keeps the progress-flag and ProcLink flag
// indices in stack temporaries and builds their masks with a variable shift, whereas this build
// folds the constant masks into direct bit operations; the branching around the stop condition is
// also scheduled slightly differently. All calls, branches and compared values are identical.
void HorseRodeo::calc_() {
    auto* rideable = mActor->getRideable();
    if (!rideable) {
        setFailed();
        return;
    }

    auto* as_list = mActor->getASList();
    const u32 is_gear_top = rideable->mProcLink.mFlags & 0x8;
    const u32 was_at_gear_top = rideable->mProcLink.mFlags & 0x28;

    const u32 stop_bits = is_gear_top | was_at_gear_top;
    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() ?
             (stop_bits | (mActor->getMapObject()->getFlags0().getDirect() & 0x20000)) :
             stop_bits)) {
        uking::act::updateHorseStopAS(mActor, mFlags.isOff(Flag::StopASRequested), is_gear_top != 0,
                                      was_at_gear_top != 0);
        mFlags.set(Flag::StopASRequested);
        return;
    }

    if (mFlags.isOn(Flag::StopASRequested)) {
        as_list->setObjectValue(1, 0, 0.0f);
        if (rideable->mFlags & 0x800)
            rideable->mASController.requestAS(uking::act::cASNameRideableCourbetteForRodeo, false);
        else
            rideable->mASController.requestAS(uking::act::cASNameRideableSurprised, false);
        mFlags.setDirect(Flag::ASRequested);
    }

    uking::act::triggerRumbleFromASEvents(as_list);

    if (auto* cc = mActor->getCharacterController())
        uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);

    if (as_list->getCurrentASName(0, 0) != uking::act::cASNameRideableRodeo) {
        if (mFlags.isOn(Flag::ASRequested) || !as_list->isASFinished(0, 0)) {
            mFlags.reset(Flag::ASRequested);
            return;
        }

        if (rideable->mFlags & 0x800) {
            rideable->mASController.requestAS(uking::act::cASNameRideableRodeo, false);
        } else {
            uking::act::setAnimalGear(rideable, 0, 3);
            as_list->setObjectValue(10, 0, 3.0f);
            ksys::PlayReportMgr::instance()->reportDebug("HorseCaptureSuccess", mActor->getName());
            setFinished();
            return;
        }
    }

    if (rideable->mRideInputMoveType < 0) {
        rideable->mMoveTargetPos = sead::Vector3f::zero;
        ksys::PlayReportMgr::instance()->reportDebug("HorseCaptureFailure", mActor->getName());
        setFailed();
    } else {
        mCalmDownCounter += rideable->mRideInputMoveType;
        if (mCalmDownCounter >= rideable->getCalmDownNum()) {
            setFinished();
            ksys::PlayReportMgr::instance()->reportDebug("HorseCaptureSuccess", mActor->getName());
        }
    }

    mFlags.reset(Flag::ASRequested);
}

}  // namespace uking::action

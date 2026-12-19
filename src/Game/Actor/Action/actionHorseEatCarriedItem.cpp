#include "Game/Actor/Action/actionHorseEatCarriedItem.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

HorseEatCarriedItem::HorseEatCarriedItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseEatCarriedItem::~HorseEatCarriedItem() = default;

bool HorseEatCarriedItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: our build folds the constant bit flag mask into a direct store, where the original
// builds it with a variable shift and keeps the flag index in a stack temporary. Codegen only.
void HorseEatCarriedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    rideable->mASController.requestAS(uking::act::cASNameRideableEatCarriedItem, false);

    mFlags.setDirect(Flag::ASRequested);
    mName = sead::SafeString::cEmptyString;
}

void HorseEatCarriedItem::leave_() {
    if (auto* rideable = mActor->getRideable())
        rideable->mASController.clearRequestedAS(false);
}

void HorseEatCarriedItem::loadParams_() {
    getStaticParam(&mThresholdForEat_s, "ThresholdForEat");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

// NON_MATCHING: as in enter_, our build folds the constant bit flag masks and so builds the flag
// checks without the variable shifts the original uses; the register allocation also differs in
// places; the position and angle checks, the flags and every call are identical. Codegen only.
void HorseEatCarriedItem::calc_() {
    auto* as_list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();

    if (mFlags.isOff(Flag::ASRequested) && as_list->isASFinished(0, 0)) {
        setFinished();
        if (auto* cc = mActor->getCharacterController())
            uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);
        return;
    }

    ksys::act::ActorLinkConstDataAccess access;
    if (ksys::act::acquireActor(mTargetActor_d, &access) && mFlags.isOff(Flag::ASStarted)) {
        const sead::Vector3f item_pos = access.getActorMtx().getTranslation();
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f actor_pos = mtx.getTranslation();
        const sead::Vector3f base0 = mtx.getBase(0);
        const sead::Vector3f base1 = mtx.getBase(1);
        const sead::Vector3f base2 = mtx.getBase(2);

        // The position of the item relative to the actor, in the actor's local frame.
        const f32 local_x = item_pos.dot(base0) - actor_pos.dot(base0);
        const f32 local_z = item_pos.dot(base2) - actor_pos.dot(base2);
        const f32 distance = sead::Mathf::sqrt(local_x * local_x + local_z * local_z);
        const f32 angle = sead::Mathf::atan2(-local_x, local_z);

        as_list->setObjectValue(
            1, 0, sead::Mathf::clamp(angle / mCarriedItemPosRTYWidth_s->y, -1.0f, 1.0f));

        if (as_list->invokeSequenceCallback(0x38, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot,
                                            0, true)) {
            mFlags.set(Flag::ASStarted);

            if (auto* mgr = PlayerCarryBoxMgr::instance()) {
                const f32 local_y = item_pos.dot(base1) - actor_pos.dot(base1);
                const f32 threshold = *mThresholdForEat_s;
                const sead::Vector3f& offset = *mCarriedItemPosRTYOffset_s;
                const sead::Vector3f& width = *mCarriedItemPosRTYWidth_s;

                if (sead::Mathf::abs(distance - offset.x) < threshold * width.x &&
                    sead::Mathf::abs(angle - offset.y) < threshold * width.y &&
                    sead::Mathf::abs(local_y - offset.z) < threshold * width.z) {
                    access.getSameGroupActorName(&mName);
                    if (mgr->removeCarriedItem(mTargetActor_d)) {
                        uking::act::onEatActor(mActor, mName);
                        mTimer = 0.0f;
                    } else {
                        mName = sead::SafeString::cEmptyString;
                    }
                }
            }
        }
    }

    if (!mName.isEmpty()) {
        if (mTimer >= *mDelayFrames_s) {
            uking::act::emitSootheXLinkIfRidden(mActor, mName);
            mName = sead::SafeString::cEmptyString;
        }

        ksys::Timer::update(&mTimer, 1.0f);
    }

    if (auto* cc = mActor->getCharacterController())
        uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);

    mFlags.reset(Flag::ASRequested);
}

}  // namespace uking::action

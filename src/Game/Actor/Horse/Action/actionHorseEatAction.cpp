#include "Game/Actor/Horse/Action/actionHorseEatAction.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

HorseEatAction::HorseEatAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseEatAction::~HorseEatAction() = default;

bool HorseEatAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseEatAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }

    mActor->getASList()->setObjectValue(1, 0, 0.0f);
    mActor->getASList()->setObjectValue(2, 0, 0.0f);

    rideable->mASController.requestAS(uking::act::cASNameRideableEat, false);

    mFlags.setDirect(sead::BitFlag8::makeMask(Flag(Flag::ASRequested)));
    mName = sead::SafeString::cEmptyString;
}

void HorseEatAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseEatAction::loadParams_() {
    getStaticParam(&mTargetDirToStickX_s, "TargetDirToStickX");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
    getStaticParam(&mTargetDistToStickY_s, "TargetDistToStickY");
    getStaticParam(&mMaxStickXForEat_s, "MaxStickXForEat");
    getStaticParam(&mMaxStickYForEat_s, "MaxStickYForEat");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

// NON_MATCHING: codegen only. The body consists of the same instructions as the original in the
// same order, except that the compiler interleaves the loads and products of the two dot products
// with the actor's basis vectors differently, gives each of the flag index temporaries its own
// stack slot instead of reusing one (a frame 16 bytes larger), and picks the opposite operand
// order for the two commutative bitwise flag operations. All calls, branches and values match,
// and the function has the same size.
void HorseEatAction::calc_() {
    auto* as_list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();

    if (mFlags.isOffBit(Flag(Flag::ASRequested)) && as_list->isASFinished(0, 0)) {
        setFinished();
        as_list->setObjectValue(1, 0, 0.0f);
        as_list->setObjectValue(2, 0, 0.0f);
        if (auto* cc = mActor->getCharacterController())
            uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);
        return;
    }

    ksys::act::ActorLinkConstDataAccess access;
    if (ksys::act::acquireActor(mTargetActor_d, &access)) {
        const sead::Vector3f item_pos = access.getActorMtx().getTranslation();
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f actor_pos = mtx.getTranslation();
        const sead::Vector3f base0 = mtx.getBase(0);
        const sead::Vector3f base2 = mtx.getBase(2);

        // The position of the item relative to the actor, in the actor's local frame.
        const f32 local_x = item_pos.dot(base0) - actor_pos.dot(base0);
        const f32 local_z = item_pos.dot(base2) - actor_pos.dot(base2);
        const f32 distance = sead::Mathf::sqrt(local_x * local_x + local_z * local_z);
        const f32 angle = sead::Mathf::atan2(-local_x, local_z);

        // The stick input that turns the horse towards the item and makes it step up to it.
        const f32 stick_x = angle * *mTargetDirToStickX_s;
        const f32 stick_y = (distance - *mTargetDistOffset_s) * *mTargetDistToStickY_s;
        const f32 clamped_x = sead::Mathf::clamp(stick_x, -1.0f, 1.0f);
        const f32 clamped_y = sead::Mathf::clamp(stick_y, -1.0f, 1.0f);
        const f32 abs_x = sead::Mathf::abs(clamped_x);
        const f32 abs_y = sead::Mathf::abs(clamped_y);

        // The stick may only be pushed all the way in one direction at a time, so the horizontal
        // input takes priority over the vertical one when both are large.
        f32 y_out;
        if (abs_x + abs_y >= 1.0f) {
            as_list->setObjectValue(1, 0, clamped_x / (abs_x + abs_y));
            y_out = clamped_y >= 0.0f ? 1.0f : -1.0f;
        } else {
            as_list->setObjectValue(1, 0, clamped_x);
            y_out = clamped_y / (1.0f - abs_x);
        }
        as_list->setObjectValue(2, 0, y_out);

        if (as_list->invokeSequenceCallback(0x38, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot,
                                            0, true)) {
            if (sead::Mathf::abs(stick_x) < *mMaxStickXForEat_s &&
                sead::Mathf::abs(stick_y) < *mMaxStickYForEat_s) {
                access.getSameGroupActorName(&mName);
                // The eaten actor fades out, its DieInfo state being set to the eat state (0xb).
                access.deleteExFadeOut(0xb);
                uking::act::onEatActor(mActor, mName);
                mTimer = 0.0f;
            }
        }
    }

    if (!mName.isEmpty()) {
        if (mTimer >= *mDelayFrames_s) {
            uking::act::emitSootheXLinkIfRidden(mActor, mName);
            mName = sead::SafeString::cEmptyString;
            mFlags.setBit(Flag(Flag::EatFinished));
        }

        ksys::Timer::update(&mTimer, 1.0f);
    }

    if (auto* cc = mActor->getCharacterController())
        uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);

    mFlags.resetBit(Flag(Flag::ASRequested));
}

}  // namespace uking::action

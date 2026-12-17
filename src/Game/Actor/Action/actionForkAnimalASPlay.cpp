#include "Game/Actor/Action/actionForkAnimalASPlay.h"

#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAnimalASPlay::ForkAnimalASPlay(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAnimalASPlay::~ForkAnimalASPlay() = default;

bool ForkAnimalASPlay::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAnimalASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!as_list || !cc || !rideable)
        return setFailed();

    // Count down from the frame at which the action may be changed.
    const f32 changeable_frame = static_cast<f32>(*mAllowChangeableFrame_s);
    if (changeable_frame < 0.0f) {
        mChangeableTimer.reset(changeable_frame, 0.0f);
    } else {
        mChangeableTimer.reset(changeable_frame + 0.5f, -1.0f);
        if (changeable_frame + 0.5f < 1.0f)
            mFlags.set(Flag::Changeable);
    }

    if (mASKeyName_s.isEmpty())
        return setFailed();

    // Replaying the animation that is already playing is pointless unless the AS key is the same.
    if (*mIsIgnoreSameAS_s && as_list->getCurrentASName(0, 0) == mASKeyName_s)
        return;

    uking::act::playASByName(&rideable->mASController, mASKeyName_s);
}

void ForkAnimalASPlay::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAnimalASPlay::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mSelectNextGearType_s, "SelectNextGearType");
    getStaticParam(&mSelectNextGear_s, "SelectNextGear");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

// NON_MATCHING: the original passes the gear argument as a 64-bit value, while our build passes the
// same value with a 32-bit copy; the upper half is zero, so the argument is identical.
void ForkAnimalASPlay::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return setFailed();

    updateChangeableTimer();

    // Finish the action once the requested animation has played to the end.
    if (mASKeyName_s == as_list->getCurrentASName(0, 0)) {
        if (isFinishedAS(0, 0)) {
            updateAnimalGear();
            setFinished();
        }
    }
}

// NON_MATCHING: the original passes the gear argument as a 64-bit value, while our build passes the
// same value with a 32-bit copy (the upper half is zero); additionally the two argument stores of
// the second AS-list call are emitted in the opposite order, but they are independent.
void ForkAnimalASPlay::updateAnimalGear() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    const s32 gear = *mSelectNextGear_s;
    if (gear < 0)
        return;

    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable)
        return;

    // Only the gear types 1..5 are valid; any other value leaves the gear unrestricted.
    const u32 gear_type = static_cast<u32>(*mSelectNextGearType_s);
    uking::act::setAnimalGear(rideable, gear_type >= 1 && gear_type <= 5 ? gear_type : 0, gear);

    as_list->setObjectValue(1, 0, 0.0f);
    as_list->setObjectValue(2, 0, 0.0f);
}

void ForkAnimalASPlay::updateChangeableTimer() {
    mChangeableTimer.update();
    if (mChangeableTimer.hasEnded(0.0f))
        mFlags.set(Flag::Changeable);
}

}  // namespace uking::action

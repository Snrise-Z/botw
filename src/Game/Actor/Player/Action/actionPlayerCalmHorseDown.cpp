#include "Game/Actor/Player/Action/actionPlayerCalmHorseDown.h"
#include "Game/Actor/Horse/actHorseReins.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"

namespace uking::action {

PlayerCalmHorseDown::PlayerCalmHorseDown(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PlayerCalmHorseDown::~PlayerCalmHorseDown() = default;

bool PlayerCalmHorseDown::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PlayerCalmHorseDown::enter_(ksys::act::ai::InlineParamPack* params) {
    mCalmDownAnimFramesRemaining = 0.0f;
    mCalcCount = 0;
    mFlags.reset(Flag::Changeable);
}

void PlayerCalmHorseDown::leave_() {
    auto* mount = act::getRideActor(mActor);
    if (!mount)
        return;

    auto* rideable = mount->getRideable();
    if (!rideable)
        return;

    if (auto* mane = rideable->getManeGrabbedActor()) {
        mane->mAttachedActorLink.acquire(nullptr, false);
        mane->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
}

void PlayerCalmHorseDown::loadParams_() {
    getStaticParam(&mPlayCalmDownAnimFrames_s, "PlayCalmDownAnimFrames");
    getStaticParam(&mEnergyDecreasePerSec_s, "EnergyDecreasePerSec");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
}

void PlayerCalmHorseDown::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionFishOnGround.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

FishOnGround::FishOnGround(const InitArg& arg) : StopBase(arg) {}

FishOnGround::~FishOnGround() = default;

bool FishOnGround::init_(sead::Heap* heap) {
    return StopBase::init_(heap);
}

void FishOnGround::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    if (auto* cc = mActor->getCharacterController()) {
        mPrevState = cc->getState();
        cc->setMotionType(ksys::act::MotionType::InAir);
    }
    mFlags.reset(Flag::Changeable);
    if (!mASKey_s.isEmpty())
        playAS(mASKey_s.cstr(), true, 0, 0, -1.0f);
}

void FishOnGround::leave_() {
    StopBase::leave_();
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(static_cast<ksys::act::MotionType>(mPrevState));
}

void FishOnGround::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASKey_s, "ASKey");
}

void FishOnGround::calc_() {
    StopBase::calc_();
}

}  // namespace uking::action

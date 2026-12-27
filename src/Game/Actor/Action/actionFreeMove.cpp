#include "Game/Actor/Action/actionFreeMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

// NON_MATCHING: the compiler schedules the independent stores that zero the member fields in a
// different order; the same stores are emitted and the code is otherwise identical. Codegen only.
FreeMove::FreeMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FreeMove::~FreeMove() = default;

bool FreeMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool FreeMove::isChangeable() const {
    return *mIsChangeable_s;
}

// NON_MATCHING: the original spills both character state results to the stack before saving
// the first and checking the second. Here the compiler uses the return values directly.
void FreeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mSavedMotionType = u32(cc->getState());
    if (cc->getState() != s32(ksys::act::MotionType::Hover))
        cc->setMotionType(ksys::act::MotionType::Hover);

    mActor->getMtx().getTranslation(mStartPosition);
    mDirection.set(0.0f, 0.0f, 1.0f);
    if (initMove(cc))
        playAS(mASKeyName_s.cstr(), *mIsIgnoreSameAS_s, 0, 0, -1.0f);
    else
        setFailed();
    mMoveFrame = 0;
}

void FreeMove::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(static_cast<ksys::act::MotionType>(mSavedMotionType));
}

void FreeMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mSpeedAddRate_s, "SpeedAddRate");
    getStaticParam(&mAngleSpeed_s, "AngleSpeed");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mAllowPitchRotation_s, "AllowPitchRotation");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void FreeMove::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }
    if (isMoveFinished()) {
        setFinished();
        return;
    }
    if (isMoveFailed()) {
        setFailed();
        return;
    }
    ++mMoveFrame;
    calcMove(cc);
}

bool FreeMove::initMove(ksys::phys::CharacterController* cc) {
    if (!cc)
        return false;

    mDirection = cc->mVelocity;
    setMoveSpeedMaybe(cc->getSpeed());
    return true;
}

void FreeMove::setMoveSpeedMaybe(f32 speed) {
    mSpeed.value = speed;
    mSpeed.prev_value = speed;
}

bool FreeMove::isMoveFinished() {
    return true;
}

bool FreeMove::isMoveFailed() {
    return false;
}

f32 FreeMove::getMoveSpeed() {
    return *mSpeed_s;
}

void FreeMove::updateMoveSpeed(f32 move_speed, ksys::phys::CharacterController* cc) {
    const f32 speed = move_speed * 30.0f;
    mSpeed.lerp(speed, *mSpeedAddRate_s, speed, 0.005f);
    cc->setSpeed(mSpeed.value);
}

}  // namespace uking::action

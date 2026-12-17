#include "Game/Actor/Action/actionOnCliffTurn.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

OnCliffTurn::OnCliffTurn(const InitArg& arg) : TurnBase(arg) {}

OnCliffTurn::~OnCliffTurn() = default;

bool OnCliffTurn::init_(sead::Heap* heap) {
    return TurnBase::init_(heap);
}

void OnCliffTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnBase::enter_(params);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    if (auto* cc = mActor->getCharacterController()) {
        mPrevState = cc->getState();
        cc->setMotionType(ksys::act::MotionType::Hover);
    }

    mFlags.set(Flag::Changeable);
}

void OnCliffTurn::leave_() {
    TurnBase::leave_();

    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(static_cast<ksys::act::MotionType>(mPrevState));
}

void OnCliffTurn::loadParams_() {
    TurnBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void OnCliffTurn::calc_() {
    TurnBase::calc_();
}

void OnCliffTurn::applyPosReduceRatio(f32 ratio) {
    if (auto* cc = mActor->getCharacterController())
        uking::act::dampCharacterControllerLinearVelocity(cc, ratio);
}

void OnCliffTurn::getUpDir(sead::Vector3f* out) {
    const sead::Matrix34f& mtx = mActor->getMtx();
    out->x = mtx.m[0][1];
    out->y = mtx.m[1][1];
    out->z = mtx.m[2][1];
}

void OnCliffTurn::getFrontDir(sead::Vector3f* out) {
    const sead::Matrix34f& mtx = mActor->getMtx();
    out->x = mtx.m[0][2];
    out->y = mtx.m[1][2];
    out->z = mtx.m[2][2];
}

void OnCliffTurn::adjustTargetDir(sead::Vector3f* target) {
    target->normalize();
}

}  // namespace uking::action

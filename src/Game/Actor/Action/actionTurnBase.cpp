#include "Game/Actor/Action/actionTurnBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

TurnBase::TurnBase(const InitArg& arg) : ActionEx(arg) {}

void TurnBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void TurnBase::leave_() {
    ActionEx::leave_();
}

void TurnBase::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mIsFollowGround_s, "IsFollowGround");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRotMinSpeedRatio_s, "RotMinSpeedRatio");
}

void TurnBase::calc_() {
    ActionEx::calc_();
}

void TurnBase::applyPosReduceRatio(f32 ratio) {
    if (auto* cc = mActor->getCharacterController())
        act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravity, ratio);
}

void TurnBase::getUpDir(sead::Vector3f* out) {
    if (auto* cc = mActor->getCharacterController()) {
        auto up = -cc->mGravity;
        if (up.normalize() < sead::Mathf::epsilon())
            up.set(sead::Vector3f::ey);
        out->set(up);
    } else {
        out->set(sead::Vector3f::ey);
    }
}

void TurnBase::getFrontDir(sead::Vector3f* out) {
    mActor->getMtx().getBase(*out, 2);
    out->y = 0.0f;
    out->normalize();
}

void TurnBase::adjustTargetDir(sead::Vector3f* target) {
    target->y = 0.0f;
    target->normalize();
}

}  // namespace uking::action

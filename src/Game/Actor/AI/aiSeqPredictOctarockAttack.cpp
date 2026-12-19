#include "Game/Actor/AI/aiSeqPredictOctarockAttack.h"

#include <math/seadBoundBox.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SeqPredictOctarockAttack::SeqPredictOctarockAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqPredictOctarockAttack::~SeqPredictOctarockAttack() = default;

bool SeqPredictOctarockAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqPredictOctarockAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mPredictedTargetPos = *mTargetPos_d;
    mPredictedTargetVel = *mTargetVel_d;
    mIsTrackingTarget = true;
    changeToPreActionChild();
}

void SeqPredictOctarockAttack::leave_() {
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().reset(1);
}

void SeqPredictOctarockAttack::calc_() {
    updatePredictedAttackPos();
    clearBoneControlLookAt(mActor);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("先行動")) {
            changeToMiddleActionChild();
            return;
        }

        if (isCurrentChild("中行動")) {
            changeToLateActionChild();
            return;
        }

        setFinished();
    } else {
        child->isChangeable();
    }

    child->setDynamicParam(mPredictedTargetPos, "TargetPos");
    child->setDynamicParam(mPredictedTargetVel, "TargetVel");
}

void SeqPredictOctarockAttack::changeToPreActionChild() {
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().set(1);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mPredictedTargetPos, "TargetPos", -1);
    params.addVec3(mPredictedTargetVel, "TargetVel", -1);
    changeChild("先行動", &params);
}

void SeqPredictOctarockAttack::changeToMiddleActionChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(mPredictedTargetPos, "TargetPos", -1);
    params.addVec3(mPredictedTargetVel, "TargetVel", -1);
    changeChild("中行動", &params);
}

void SeqPredictOctarockAttack::changeToLateActionChild() {
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().reset(1);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mPredictedTargetPos, "TargetPos", -1);
    params.addVec3(mPredictedTargetVel, "TargetVel", -1);
    changeChild("後行動", &params);
}

// NON_MATCHING: codegen only. clang keeps the predicted position in a different set of vector
// registers and needs one extra callee-saved register, so the stack frame is slightly larger; the
// computed values and the control flow are identical.
void SeqPredictOctarockAttack::updatePredictedAttackPos() {
    auto* as_list = mActor->getASList();
    if (!as_list) {
        mPredictedTargetPos = *mTargetPos_d;
        mPredictedTargetVel = *mTargetVel_d;
        return;
    }

    if (as_list->invokeSequenceCallback(0x22, nullptr, 0, 0, &ksys::as::getASEventForSecondSlot, 0,
                                        true))
        mIsTrackingTarget = false;

    if (!as_list->invokeSequenceCallback(0x22, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                         true) &&
        mIsTrackingTarget) {
        mPredictedTargetPos = *mTargetPos_d;
        mPredictedTargetVel = *mTargetVel_d;
    } else if (mPredictedTargetVel.x != 0.0f || mPredictedTargetVel.y != 0.0f ||
               mPredictedTargetVel.z != 0.0f) {
        const f32 delta = ksys::VFR::instance()->getDeltaFrame();
        sead::Vector3f predicted = mPredictedTargetPos + mPredictedTargetVel * delta;

        sead::BoundBox3f aabb;
        if (auto* body = uking::act::getPhysicsMainBodyNullSafe(mActor)) {
            body->getAabbInWorld(&aabb);
            if (aabb.isInside(predicted))
                mPredictedTargetVel = sead::Vector3f::zero;
            else
                mPredictedTargetPos = predicted;
        } else {
            mPredictedTargetPos = predicted;
        }
    }

    if (as_list->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                        true))
        mIsTrackingTarget = true;
}

void SeqPredictOctarockAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

}  // namespace uking::ai

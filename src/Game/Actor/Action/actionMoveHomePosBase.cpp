#include "Game/Actor/Action/actionMoveHomePosBase.h"

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

MoveHomePosBase::MoveHomePosBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveHomePosBase::~MoveHomePosBase() = default;

bool MoveHomePosBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: pure codegen; the zero vector is materialised with word-sized stores and the
// just-zeroed components are kept in registers instead of being reloaded from the object. All
// stored values are identical.
void MoveHomePosBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsReturn_s) {
        mTargetPos = sead::Vector3f::zero;
        mCurrentPos = mTargetPos + sead::Vector3f::ey * *mDynMoveDis_d;
    } else {
        mCurrentPos = sead::Vector3f::zero;
        mTargetPos = mCurrentPos + sead::Vector3f::ey * *mDynMoveDis_d;
    }
}

void MoveHomePosBase::leave_() {
    if (auto* body = getRigidBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }
}

void MoveHomePosBase::loadParams_() {
    getStaticParam(&mIsReturn_s, "IsReturn");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getDynamicParam(&mDynMoveSpeed_d, "DynMoveSpeed");
}

// NON_MATCHING: pure codegen; the stack frame layout, the register allocation and the store form
// used for mCurrentPos = mTargetPos differ. The matrix product and every stored value are the
// same.
void MoveHomePosBase::calc_() {
    const f32 delta = *mDynMoveSpeed_d * ksys::VFR::instance()->getDeltaFrame();
    const sead::Vector3f diff = mTargetPos - mCurrentPos;
    const f32 dist = diff.length();
    if (dist <= delta) {
        mCurrentPos = mTargetPos;
        setFinished();
    } else {
        const f32 inv = 1.0f / dist;
        mCurrentPos.x += delta * (diff.x * inv);
        mCurrentPos.y += delta * (diff.y * inv);
        mCurrentPos.z += delta * (diff.z * inv);
    }

    sead::Matrix34f mtx;
    mActor->getHomeMtx(&mtx);

    sead::Matrix34f trans;
    trans.makeT(mCurrentPos);
    mtx.setMul(mtx, trans);

    if (auto* body = getRigidBody())
        body->changePositionAndRotation(mtx);
}

ksys::phys::RigidBody* MoveHomePosBase::getRigidBody() const {
    return mActor->getMainBody();
}

}  // namespace uking::action

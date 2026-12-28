#include "Game/Actor/Action/actionShutterOpen.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ShutterOpen::ShutterOpen(const InitArg& arg) : ActionEx(arg) {}

ShutterOpen::~ShutterOpen() = default;

bool ShutterOpen::init_(sead::Heap* heap) {
    return ActionEx::init_(heap);
}

inline sead::Matrix34f ShutterOpen::calcShutterMtx() const {
    sead::Matrix34f home_mtx;
    mActor->getHomeMtx(&home_mtx);
    sead::Matrix34f offset_mtx;
    offset_mtx.makeT(mCurOffset);
    return home_mtx * offset_mtx;
}

void ShutterOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    switch (*mMoveAxis_m) {
    case 0:
        mMoveDir.set(sead::Vector3f::ex);
        break;
    case 1:
        mMoveDir.set(sead::Vector3f::ey);
        break;
    case 2:
        mMoveDir.set(sead::Vector3f::ez);
        break;
    }

    mTargetOffset.set(mMoveDir * *mMoveDis_m + sead::Vector3f::zero);
    if (*mIsPreOpen_s) {
        mCurOffset.set(mTargetOffset);
        if (auto* body = actor->getMainBody()) {
            const auto mtx = calcShutterMtx();
            if (body->isAddedToWorld()) {
                actor->setMtx(mtx, false, true);
            } else {
                actor->setMtx(mtx, true, true);
                actor->onMtxUpdated();
            }
        }
    } else {
        mCurOffset.set(sead::Vector3f::zero);
    }

    if (*mOnLink_s) {
        actor->emitBasicSigOn();
        actor->setRevivalFlagForUsed(true);
    }
}

void ShutterOpen::leave_() {
    ActionEx::leave_();
}

void ShutterOpen::loadParams_() {
    getStaticParam(&mOnLink_s, "OnLink");
    getStaticParam(&mIsPreOpen_s, "IsPreOpen");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

// NON_MATCHING: Clang schedules the zero vector earlier in the inlined matrix product.
void ShutterOpen::calc_() {
    auto* actor = mActor;
    if (ksys::VFR::chaseVec(&mCurOffset, mTargetOffset, *mMoveSpeed_m))
        setFinished();

    const auto mtx = calcShutterMtx();
    if (auto* body = actor->getMainBody())
        body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

}  // namespace uking::action

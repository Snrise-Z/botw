#include "Game/Actor/Action/actionShutterClose.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ShutterClose::ShutterClose(const InitArg& arg) : ActionEx(arg) {}

ShutterClose::~ShutterClose() = default;

bool ShutterClose::init_(sead::Heap* heap) {
    return ActionEx::init_(heap);
}

void ShutterClose::enter_(ksys::act::ai::InlineParamPack* params) {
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

    // The shutter starts at the far end of the move axis and moves back to the home position.
    mTargetOffset.set(sead::Vector3f::zero);
    mCurOffset = mMoveDir * *mMoveDis_m + mTargetOffset;
}

void ShutterClose::leave_() {
    ActionEx::leave_();
}

void ShutterClose::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

// NON_MATCHING: codegen only. In the inlined sead::Matrix34f multiply, the vector register
// allocation and the scheduling of the zero-vector and lane-broadcast copies differ; the matrix
// that is built, the chase and the body update are identical.
void ShutterClose::calc_() {
    auto* actor = mActor;

    if (ksys::VFR::chaseVec(&mCurOffset, mTargetOffset, *mMoveSpeed_m))
        setFinished();

    sead::Matrix34f mtx;
    actor->getHomeMtx(&mtx);

    sead::Matrix34f offset_mtx;
    offset_mtx.makeT(mCurOffset);
    mtx = mtx * offset_mtx;

    if (auto* body = actor->getMainBody())
        body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

}  // namespace uking::action

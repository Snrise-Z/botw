#include "Game/Actor/Action/actionMoveToTargetCurve.h"

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MoveToTargetCurve::MoveToTargetCurve(const InitArg& arg) : CurveMoveToTargetBase(arg) {}

MoveToTargetCurve::~MoveToTargetCurve() = default;

bool MoveToTargetCurve::init_(sead::Heap* heap) {
    return CurveMoveToTargetBase::init_(heap);
}

void MoveToTargetCurve::enter_(ksys::act::ai::InlineParamPack* params) {
    CurveMoveToTargetBase::enter_(params);
}

void MoveToTargetCurve::leave_() {
    CurveMoveToTargetBase::leave_();
}

void MoveToTargetCurve::loadParams_() {
    CurveMoveToTargetBase::loadParams_();
    getMapUnitParam(&mTargetPosition_m, "TargetPosition");
}

void MoveToTargetCurve::calc_() {
    CurveMoveToTargetBase::calc_();
}

void MoveToTargetCurve::onStartMove() {
    if (auto* body = mActor->getMainBody())
        body->setContactAll();
}

void MoveToTargetCurve::updateMovePos(sead::Vector3f& pos, f32 dist) {
    if (auto* body = mActor->getMainBody()) {
        sead::Matrix34f mtx = mActor->getMtx();
        mtx.setTranslation(pos);
        body->changePositionAndRotation(mtx);
    }

    if (mElapsedTime > dist / mMoveSpeed)
        setFinished();
}

void MoveToTargetCurve::getTargetPos(sead::Vector3f* pos) const {
    pos->set(*mTargetPosition_m);
}

f32 MoveToTargetCurve::getJumpHeight(const sead::Vector3f& from, const sead::Vector3f& to) const {
    const f32 diff = to.y - from.y;
    return *mMaxHeight_s > diff ? *mMaxHeight_s : diff + 5.0f;
}

}  // namespace uking::action
